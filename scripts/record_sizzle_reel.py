#!/usr/bin/env python3
"""Reusable Pentax K10D PentH4X UI & Film Lab Sizzle Reel Recorder.

Drives real PentH4X firmware inside qemu-system-frn via USB CDC-ACM REPL +
real K10D silicon 12-bit Bayer RAW (FRN_SRAW -> simulated CCD -> Milbeaut M-4
Hardware B2Y) and captures pixel-exact dual-layer hardware-composited 640x480
LCD frames via QMP screendump.

Example:
  python3 scripts/record_sizzle_reel.py --dng /tmp/IMGP1072.DNG
  python3 scripts/record_sizzle_reel.py --dng /path/to/photo.DNG --out-dir /tmp/my_reel
"""
import argparse
import json
import os
import shutil
import socket
import struct
import subprocess
import sys
import tempfile
import time
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "custom"))
from test_usb_e2e import UsbHost  # noqa: E402

DEFAULT_QEMU = "/home/memorai/qemu-frn/build/qemu-system-frn"
DEFAULT_FW = os.path.join(ROOT, "custom-out", "k10d_custom_lvgl_lua.BIN")
DEFAULT_SD = "/tmp/k10d_cal_known_oaalyhny/sd.img"
DEFAULT_DNG = "/tmp/IMGP1072.DNG"
DEFAULT_OUT = "/home/memorai/k10d-writeup/sizzle"

LCD_W, LCD_H = 640, 480
RAW_W, RAW_H = 3936, 2624
RAW_SZ = RAW_W * RAW_H * 3 // 2  # 15,492,096 B packed 12-bit BE Bayer


def extract_packed12_raw(dng_path: str, out_sraw_path: str) -> None:
    """Extract exact 15,492,096 B 12-bit BE Bayer strip from any Pentax K10D DNG/PEF."""
    data = open(dng_path, "rb").read()
    if len(data) == RAW_SZ:
        open(out_sraw_path, "wb").write(data)
        return
    if len(data) >= 8 and data[:2] in (b"II", b"MM"):
        le = (data[:2] == b"II")
        u16 = lambda o: struct.unpack_from("<H" if le else ">H", data, o)[0]
        u32 = lambda o: struct.unpack_from("<I" if le else ">I", data, o)[0]

        def walk_ifd(off):
            if off == 0 or off + 2 > len(data):
                return None
            n = u16(off)
            st_off = st_len = None
            subs = []
            for i in range(n):
                e = off + 2 + i * 12
                if e + 12 > len(data):
                    break
                tag, _typ, cnt = u16(e), u16(e + 2), u32(e + 4)
                val = u32(e + 8)
                if tag == 273:
                    st_off = val
                elif tag == 279:
                    st_len = val
                elif tag == 330:
                    if cnt == 1:
                        subs.append(val)
                    else:
                        for k in range(cnt):
                            subs.append(u32(val + k * 4))
            if st_off is not None and st_len == RAW_SZ and st_off + st_len <= len(data):
                return st_off, st_len
            for s in subs:
                r = walk_ifd(s)
                if r:
                    return r
            return None

        hit = walk_ifd(u32(4))
        if hit:
            off, ln = hit
            open(out_sraw_path, "wb").write(data[off:off + ln])
            print(f"Extracted 12-bit RAW strip from {os.path.basename(dng_path)} @ offset {off} ({ln:,} B)", flush=True)
            return

    if len(data) > RAW_SZ:
        open(out_sraw_path, "wb").write(data[-RAW_SZ:])
        print(f"Extracted trailing 12-bit RAW from {os.path.basename(dng_path)} ({RAW_SZ:,} B)", flush=True)
        return
    raise RuntimeError(f"Unsupported RAW/DNG file size: {dng_path} ({len(data)} B)")


def load_font(size: int, bold: bool = True):
    paths = [
        "/usr/share/fonts/OpenImageIO/DroidSans-Bold.ttf" if bold else "/usr/share/fonts/OpenImageIO/DroidSans.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf" if bold else "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf",
        "/usr/share/fonts/X11/TTF/luxisb.ttf" if bold else "/usr/share/fonts/X11/TTF/luxisr.ttf",
        "/usr/share/fonts/truetype/liberation/LiberationSans-Bold.ttf",
        "/usr/share/fonts/OpenImageIO/DroidSansMono.ttf",
    ]
    for p in paths:
        if os.path.exists(p):
            try:
                return ImageFont.truetype(p, size)
            except OSError:
                pass
    try:
        return ImageFont.load_default(size=size)
    except TypeError:
        return ImageFont.load_default()


F_TITLE = load_font(36, True)
F_SUB = load_font(22, False)
F_KEY = load_font(24, True)
F_SMALL = load_font(16, True)
F_CARD_EYE = load_font(26, True)
F_CARD_TITLE = load_font(62, True)
F_CARD_SUB = load_font(28, False)


def render_interstitial_card(eyebrow: str, title: str, subtitle: str,
                             progress: float, size=(1280, 1080)) -> Image.Image:
    """Render a clean, high-contrast full-screen studio chapter card with viewfinder accents."""
    w, h = size
    canvas = Image.new("RGB", (w, h), (10, 13, 19))
    d = ImageDraw.Draw(canvas)

    # Subtle dark vignette frame + gold optical viewfinder corner brackets
    m, blen = 72, 46
    col_b = (245, 183, 49)
    # Top-left
    d.rectangle([m, m, m + blen, m + 4], fill=col_b)
    d.rectangle([m, m, m + 4, m + blen], fill=col_b)
    # Top-right
    d.rectangle([w - m - blen, m, w - m, m + 4], fill=col_b)
    d.rectangle([w - m - 4, m, w - m, m + blen], fill=col_b)
    # Bottom-left
    d.rectangle([m, h - m - 4, m + blen, h - m], fill=col_b)
    d.rectangle([m, h - m - blen, m + 4, h - m], fill=col_b)
    # Bottom-right
    d.rectangle([w - m - blen, h - m - 4, w - m, h - m], fill=col_b)
    d.rectangle([w - m - 4, h - m - blen, w - m, h - m], fill=col_b)

    def draw_centered(text, y, font, fill):
        bb = d.textbbox((0, 0), text, font=font)
        tw = bb[2] - bb[0]
        d.text(((w - tw) // 2, y), text, font=font, fill=fill)

    cy = h // 2
    draw_centered(eyebrow, cy - 110, F_CARD_EYE, (245, 183, 49))
    d.rectangle([w // 2 - 90, cy - 64, w // 2 + 90, cy - 60], fill=(70, 84, 112))
    draw_centered(title, cy - 38, F_CARD_TITLE, (255, 255, 255))
    draw_centered(subtitle, cy + 56, F_CARD_SUB, (130, 212, 255))

    # Full-width 6px progress bar along bottom edge
    d.rectangle([0, h - 6, w - 1, h - 1], fill=(28, 34, 48))
    prog_w = max(8, int(w * max(0.0, min(1.0, progress))))
    d.rectangle([0, h - 6, prog_w, h - 1], fill=(245, 183, 49))
    return canvas


def render_annotated_frame(lcd_img: Image.Image, chapter: str, subtitle: str,
                           bullets: list, key_pill: str, progress: float,
                           brand_title: str = "PENTAX K10D  PentH4X") -> Image.Image:
    """Compose a razor-sharp 1280x1080 frame: exact 2x K10D LCD (1280x960) + bold 120px lower bar."""
    canvas = Image.new("RGB", (1280, 1080), (11, 14, 20))
    d = ImageDraw.Draw(canvas)

    # Full-width pixel-exact 2x K10D LCD (zero Lanczos blur!)
    canvas.paste(lcd_img.resize((1280, 960), Image.Resampling.NEAREST), (0, 0))

    # Crisp 3px gold accent divider
    bar_y = 960
    d.rectangle([0, bar_y, 1279, bar_y + 3], fill=(245, 183, 49))

    # Left: giant single-line headline + clean subtitle (readable at a glance!)
    headline = " ".join(chapter.split())
    sub_line = " ".join(subtitle.split())
    d.text((28, bar_y + 18), headline, font=F_TITLE, fill=(255, 255, 255))
    d.text((30, bar_y + 66), sub_line, font=F_SUB, fill=(108, 208, 255))

    # Right: high-contrast gold action pill
    if key_pill:
        bbox = d.textbbox((0, 0), key_pill, font=F_KEY)
        tw = bbox[2] - bbox[0]
        pw = max(240, min(460, tw + 48))
        px1 = 1280 - 28
        px0 = px1 - pw
        py0, py1 = bar_y + 24, bar_y + 84
        d.rounded_rectangle([px0, py0, px1, py1], radius=10,
                            fill=(245, 183, 49), outline=(255, 240, 200), width=2)
        d.text((px0 + (pw - tw) // 2, py0 + 16), key_pill, font=F_KEY, fill=(12, 15, 22))

    # Full-width 6px progress bar along bottom edge
    d.rectangle([0, 1074, 1279, 1079], fill=(28, 34, 48))
    prog_w = max(8, int(1280 * max(0.0, min(1.0, progress))))
    d.rectangle([0, 1074, prog_w, 1079], fill=(245, 183, 49))
    return canvas


def create_clean_sd(sd_path: str, size_mb: int = 96) -> None:
    """Create a fresh FAT16 SD image if no base image is provided."""
    subprocess.run(["truncate", "-s", f"{size_mb}M", sd_path], check=True)
    subprocess.run(["mkfs.vfat", "-F", "16", "-n", "K10D_DEMO", sd_path],
                   check=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def main():
    ap = argparse.ArgumentParser(description="Record PentH4X UI & Film Lab Sizzle Reel in QEMU-FRN")
    ap.add_argument("--dng", default=DEFAULT_DNG, help="Hero K10D .DNG/.PEF capture for live CCD + Film Lab")
    ap.add_argument("--fw", default=DEFAULT_FW, help="PentH4X firmware .BIN path")
    ap.add_argument("--qemu", default=DEFAULT_QEMU, help="qemu-system-frn binary path")
    ap.add_argument("--out-dir", default=DEFAULT_OUT, help="Output directory for MP4s, GIF, HTML & keyframes")
    ap.add_argument("--fps", type=int, default=30, help="Output MP4 framerate (default: 30)")
    ap.add_argument("--no-gif", action="store_true", help="Skip animated GIF generation")
    ap.add_argument("--brand", default="PENTAX K10D  PentH4X", help="Header brand string")
    ap.add_argument("--cache-dir", default="", help="Optional directory to persist raw snaps + storyboard.json for instant re-encode")
    ap.add_argument("--reencode", default="", help="Skip QEMU and re-encode directly from a saved --cache-dir")
    ap.add_argument("--hold-scale", type=float, default=1.25, help="Scale factor for non-wipe shot holds (default: 1.25)")
    args = ap.parse_args()

    os.makedirs(args.out_dir, exist_ok=True)
    tmp = tempfile.mkdtemp(prefix="penth4x_sizzle_")
    raw_dir = os.path.join(tmp, "raw_snaps")
    os.makedirs(raw_dir, exist_ok=True)

    timeline = []
    if args.reencode:
        meta = json.load(open(os.path.join(args.reencode, "storyboard.json")))
        for item in meta:
            timeline.append((os.path.join(args.reencode, item["file"]), item["dur"],
                             item["ch"], item["sub"], item.get("bul", []), item["pill"]))
        print(f"Loaded {len(timeline)} cached storyboard shots from {args.reencode}", flush=True)
    else:
        sraw_path = os.path.join(tmp, "hero_sraw.bin")
        extract_packed12_raw(args.dng, sraw_path)

        sd_path = os.path.join(tmp, "sd.img")
        create_clean_sd(sd_path, size_mb=96)
        usb_sock = os.path.join(tmp, "usb.sock")
        qmp_sock = os.path.join(tmp, "qmp.sock")

        env = dict(
            os.environ,
            FRN_USB_SOCK=usb_sock,
            FRN_SD=sd_path,
            FRN_COMPANION="1",
            FRN_CAP_MODEL="1",
            FRN_SRAW=sraw_path,
            FRN_GPIO107="0x20",
        )

        qemu = subprocess.Popen(
            [args.qemu, "-M", "k10d", "-display", "none", "-serial", "null", "-monitor", "none",
             "-qmp", f"unix:{qmp_sock},server,nowait", "-bios", args.fw],
            env=env, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE
        )

        snap_idx = [0]
        uniq_boot = []

        try:
            # 1) Connect QMP immediately to capture live cold-boot splash frames
            qs = None
            for _ in range(150):
                try:
                    qs = socket.socket(socket.AF_UNIX)
                    qs.connect(qmp_sock)
                    break
                except OSError:
                    qs = None
                    time.sleep(0.03)
            if qs is None:
                raise RuntimeError("Could not connect to QEMU QMP socket")
            qf = qs.makefile("rw")

            def qmp(cmd):
                qf.write(json.dumps(cmd) + "\n")
                qf.flush()
                while True:
                    line = qf.readline()
                    if not line:
                        raise RuntimeError("QMP EOF")
                    m = json.loads(line)
                    if "return" in m or "error" in m:
                        return m

            qf.readline()
            qmp({"execute": "qmp_capabilities"})

            def snap_raw():
                p = os.path.join(raw_dir, f"snap_{snap_idx[0]:04d}.png")
                snap_idx[0] += 1
                qmp({"execute": "screendump", "arguments": {"filename": p, "format": "png"}})
                return p

            # 1) Connect QMP + USB concurrently: poll QMP during cold boot until Splash finishes & UI starts
            boot_snaps = []
            t_boot = time.monotonic()
            saw_splash = False
            while time.monotonic() - t_boot < 12.0:
                p = snap_raw()
                im = Image.open(p).crop((0, 0, LCD_W, LCD_H))
                center = im.crop((120, 140, 520, 380))
                cmax = max(ch[1] for ch in center.getextrema())
                top_left = im.crop((20, 16, 130, 52))
                # Home screen has gold K10D mode pill at (142, 15..57) (bright yellow R>220,G>160,B<80)
                pill = im.crop((150, 20, 240, 50)).resize((1, 1)).getpixel((0, 0))
                is_home = (pill[0] > 200 and pill[1] > 140 and pill[2] < 90)
                if is_home:
                    break
                if cmax > 100:
                    saw_splash = True
                    boot_snaps.append(p)
                time.sleep(0.10 if saw_splash else 0.12)

            last_b = None
            for p in boot_snaps:
                b = Image.open(p).crop((0, 0, LCD_W, LCD_H)).tobytes()
                if b != last_b:
                    uniq_boot.append(p)
                    last_b = b
            print(f"Captured {len(uniq_boot)} unique cold-boot splash frames", flush=True)
            for bi, bp in enumerate(uniq_boot[:8]):
                dur = 0.85 if bi == len(uniq_boot[:8]) - 1 else 0.30
                timeline.append((
                    bp, dur,
                    "Cold Boot\nSplash",
                    "LVGL 9 + Lua 5.4 on FR60",
                    ["Runs natively on 126 MHz\nMilbeaut M-4 RISC core",
                     "Dual-layer hardware LCD\n(Layer A YCbCr + Layer B)",
                     "Custom C:\\SPLASH.BMP\nsupport on SD card"],
                    "POWER ON"
                ))

            # 2) Connect USB CDC-ACM host and wait for UI ready
            host = UsbHost(usb_sock)
            host.s.settimeout(120.0)
            host.recv_msg()
            host.bus_reset()
            host.ctrl_in(0x80, 0x06, 0x0100, 0, 18)
            host.ctrl_out(0x00, 0x05, 7, 0)
            host.ctrl_out(0x00, 0x09, 1, 0)
            host.ctrl_out(0x21, 0x22, 0x0003, 0)

            for _ in range(120):
                host.bulk_out(b"!info\n")
                resp = host.bulk_in_pkt().decode("utf-8", "replace")
                if "ui_stage=running" in resp:
                    print("USB READY:", resp.strip(), flush=True)
                    break
                time.sleep(0.2)

            def run_lua(code, wait_s=0.12):
                host.bulk_out((code + "\n").encode())
                out = host.bulk_in_pkt().decode("utf-8", "replace").strip()
                if wait_s > 0:
                    time.sleep(wait_s)
                return out

            def shot(dur, chapter, subtitle, bullets, key_pill="", wait_s=0.05):
                if wait_s > 0:
                    time.sleep(wait_s)
                p = snap_raw()
                timeline.append((p, dur, chapter, subtitle, bullets, key_pill))
                return p

            # --- SCENE 2: Main Shooting HUD + Live M42 Aperture & Matte-Screen EV Comp ---
            shot(1.3, "Shooting\nStatus HUD", "High-Contrast 2.5\" TFT UI",
                 ["Live Tv / Av / ISO / EV",
                  "Real-time M42 aperture &\nmatte-screen EV comp",
                  "Bump-proof D-pad; tools\nchained off Fn compass"],
                 "HOME SCREEN")

            for label in ("REAR DIAL  F2.0", "REAR DIAL  F2.8", "REAR DIAL  F4.0", "REAR DIAL  F1.4"):
                if "F1.4" in label:
                    run_lua("on_input({rear_dial=-1}); on_input({rear_dial=-1}); on_input({rear_dial=-1})")
                else:
                    run_lua("on_input({rear_dial=1})")
                shot(0.5, "Live M42\nAperture Dial", "Matte-Screen Exposure Fix",
                     ["Rear E-Dial tracks vintage\nM42 aperture clicks",
                      "Auto-injects calibrated\n1/8-EV matte offset",
                      "Full lens & aperture\nwritten to EXIF / DNG"],
                     label)

            # Toggle File Format to RAW+JPEG so our live capture saves BOTH 12-bit DNG + JPEG!
            run_lua("on_input({raw=true}); on_input({raw=true})")
            shot(0.8, "Instant Format\nToggle", "Dedicated Physical RAW Key",
                 ["Cycles JPEG / RAW / RAW+J",
                  "12-bit uncompressed DNG\nwith full lens EXIF",
                  "6-shot warm RAM ring"],
                 "RAW BUTTON  -> RAW+J")

            # --- SCENE 3: 7-Card Fn Quick Menu Compass ---
            run_lua("on_input({fn=true})")
            shot(1.1, "7-Card Fn\nQuick Compass", "Classic K10D + 3 Corner Tools",
                 ["4-Way: Drive / WB / ISO / Flash",
                  "U+L: M42 Lens Picker",
                  "U+R: 3-Col Film Picker\nD+L: Crop & Desqueeze"],
                 "Fn BUTTON")

            for ev_lua, pill in [
                ("on_input({up=true})", "D-PAD  UP (Drive)"),
                ("on_input({left=true})", "U+L  M42 Lens"),
                ("on_input({right=true}); on_input({right=true})", "U+R  Film Stocks"),
                ("on_input({down=true}); on_input({down=true}); on_input({left=true})", "D+L  Crop / Desq"),
            ]:
                run_lua(ev_lua)
                shot(0.6, "7-Card Fn\nQuick Compass", "Chords or 2-Step D-Pad",
                     ["Simultaneous diagonal chord\nOR intuitive 2-step D-Pad",
                      "Dial steps active card live",
                      "OK opens full picker screen"],
                     pill)

            # --- SCENE 4: M42 Lens Picker (Fn -> U+L) ---
            run_lua("on_input({up=true, left=true})")
            shot(1.0, "M42 Vintage\nLens Picker", "Fn -> U+L Instant Access",
                 ["Per-lens focal length,\nmin aperture & EV bias",
                  "Auto-sets Shake Reduction\nfocal length & EXIF",
                  "Anamorphic adapter support"],
                 "Fn + U+L  (Lens)")
            for _ in range(3):
                run_lua("on_input({down=true})")
                shot(0.42, "M42 Vintage\nLens Picker", "Browse Vintage Glass",
                     ["Super-Takumar 50/1.4",
                      "Flektogon 35/2.4",
                      "Helios 40 85/1.5 & more"],
                     "D-PAD  DOWN")
            for _ in range(3):
                run_lua("on_input({up=true})")
            run_lua("on_input({menu=true})")  # back to Fn

            # --- SCENE 5: Crop & Anamorphic Desqueeze Picker (Fn -> D+L) ---
            run_lua("on_input({down=true, left=true})")
            shot(0.9, "Crop & Anamorphic\nDesqueeze", "Fn -> D+L Framing Picker",
                 ["6 Aspect Crops: 3:2, 4:3,\n4:5, 1:1, 16:9, 65:24 XPan",
                  "4 Anamorphic Desqueeze:\n1.33x, 1.50x, 1.80x, 2.00x",
                  "Live aspect wireframe"],
                 "Fn + D+L  (Crop)")
            for ev_lua, pill in [
                ("on_input({down=true}); on_input({down=true}); on_input({down=true})", "1:1 Square"),
                ("on_input({down=true}); on_input({down=true})", "65:24 XPan"),
                ("on_input({right=true})", "2.00x Anamorphic"),
                ("on_input({green=true})", "GREEN -> 3:2 Full"),
            ]:
                run_lua(ev_lua)
                shot(0.6, "Crop & Anamorphic\nDesqueeze", "Zero-Scroll 1-Screen Picker",
                     ["L/R switches Crop <-> Desq",
                      "Exact output dimensions",
                      "GREEN resets to 3:2 Full"],
                     pill)
            run_lua("on_input({menu=true})")  # back to Fn

            # --- SCENE 6: 3-Column Hierarchical Film Stock Picker (Fn -> U+R) ---
            run_lua("on_input({up=true, right=true})")
            shot(0.9, "3-Column Film\nStock Picker", "Type -> Family -> Stock/ISO",
                 ["58 built-in & ROM KAN\nfilm stocks + SD .K10",
                  "Zero lag / zero scrolling:\nmax 5 families, 8 stocks",
                  "Front Dial switches Type"],
                 "Fn + U+R  (Film)")
            # Showcase Color Neg -> Portra -> 400, Slide -> Velvia -> 50, then pick Core -> Velvia 50 (fast B2Y capture!)
            picker_steps = [
                ("on_input({down=true}); on_input({down=true})", "TYPE: Color Neg", 0.55),
                ("on_input({right=true})", "FAMILY: Portra (8)", 0.6),
                ("on_input({right=true}); on_input({down=true}); on_input({down=true}); on_input({down=true})", "STOCK: Portra 400", 0.7),
                ("on_input({front_dial=1})", "FRONT DIAL -> Slide", 0.6),
                ("on_input({down=true})", "STOCK: Velvia 50 (KAN)", 0.65),
                ("on_input({front_dial=1}); on_input({front_dial=1}); on_input({right=true}); on_input({down=true}); on_input({down=true}); on_input({down=true}); on_input({down=true}); on_input({down=true})", "Core: Velvia 50", 0.55),
                ("on_input({ok=true})", "OK -> Apply Velvia 50", 0.85),
            ]
            for ev_lua, pill, dur in picker_steps:
                run_lua(ev_lua)
                shot(dur, "3-Column Film\nStock Picker", "Type -> Family -> Stock/ISO",
                     ["Color Neg / Slide / B&W /\nCore / Custom SD .K10",
                      "Dual-RESCON Width-16 KAN\ncolor science in ROM",
                      "Applies straight to B2Y"],
                     pill)

            # --- SCENE 7: Live Hardware Shutter Capture & Instant Review ---
            print(f"Firing live 10.2 MP shutter capture ({os.path.basename(args.dng)})...", flush=True)
            # Switch JPEG output to 2M for fast QEMU encode while keeping full 10.2 MP 12-bit DNG!
            run_lua("cam.setting_set(0x52, 2)")
            t_cap = time.monotonic()
            cap_out = run_lua("on_input({shutter_full=true}); print('CAP_DONE', ui_screen_state())", wait_s=0.35)
            print(f"Capture done in {time.monotonic() - t_cap:.1f}s -> {cap_out}", flush=True)
            shot(2.0, "Live 10.2 MP\nHardware Capture", f"Real Silicon RAW ({os.path.basename(args.dng)})",
                 ["Milbeaut M-4 Hardware B2Y\n+ Velvia 50 pipeline",
                  "Saves 12-bit DNG + JPEG\nstraight to SD card",
                  "Instant Review + EXIF"],
                 "SHUTTER RELEASE")

            # --- SCENE 8: Instant Review / Playback -> Enter Film Lab (Fn key in Playback!) ---
            st_cap = run_lua("print(ui_screen_state())")
            if not st_cap.startswith("photo"):
                run_lua("on_input({disp=true})", wait_s=0.25)
            shot(0.9, "Playback &\nPhoto Review", "Full-Frame Layer A Viewer",
                 ["Supports up to 2,048\nDCIM captures on SD",
                  "EXIF, RGB histogram,\nfocus peaking & zebras",
                  "Press Fn -> Film Lab"],
                 "PLAYBACK  (Fn: Lab)")

            run_lua("on_input({fn=true})", wait_s=0.18)
            shot(0.75, "Playback\nAction Palette", "Fn -> Film Lab / Filter / Grid",
                 ["1-tap RAW Develop (Film Lab)",
                  "Compare 2-Up, Slideshow,\nThumb Grid & Protect"],
                 "Fn -> PLAYBACK PALETTE")

            lab_st = run_lua("on_input({ok=true}); print('LAB_ENTER', ui_screen_state())", wait_s=0.35)
            print("Film Lab enter:", lab_st, flush=True)
            assert "raw_dev" in lab_st, f"Expected raw_dev, got: {lab_st}"
            shot(1.2, "On-Camera\nFilm Lab", "Hardware-Accelerated Darktable",
                 ["Real Milbeaut M-4 B2Y\n640x480 live preview",
                  "Exposure, Shadows, Hi,\nContrast, Grain, DCT NR",
                  "Frosted translucent deck"],
                 "FILM LAB (RAW)")

            # --- SCENE 9: Film Lab Row 1 -> 3-Column Film Picker + Saturated Velvia 50! ---
            pk_st = run_lua("on_input({ok=true}); print('PK1', ui_screen_state())")
            assert "lut" in pk_st, f"Expected lut from Row 1 OK, got: {pk_st}"
            shot(0.85, "Film Lab\nRecipe Picker", "Same 3-Col Picker In-Lab",
                 ["Press OK on Row 1 to\npick any of 58+ stocks",
                  "Instant off-screen B2Y\nupdate on selection",
                  "Zero UI lag"],
                 "ROW 1 OK -> Picker")

            # Pick Slide -> Velvia -> 50 (starts in Core(4) -> Front Dial -2 = Slide(2) -> Velvia -> 50)
            run_lua("on_input({front_dial=-1}); on_input({front_dial=-1}); on_input({right=true}); on_input({right=true}); on_input({down=true})")
            shot(0.75, "Film Lab\nRecipe Picker", "Slide -> Velvia -> 50",
                 ["Pick Type -> Family -> ISO\nin 3 quick clicks",
                  "Dual-RESCON Width-16 KAN\nFuji Velvia 50 in ROM"],
                 "OK -> Fuji Velvia 50")
            v_st = run_lua("on_input({ok=true}); print('VELVIA', ui_screen_state())", wait_s=0.25)
            print("Velvia state:", v_st, flush=True)
            assert "raw_dev" in v_st and "Fuji Velvia 50" in v_st, f"Expected Fuji Velvia 50, got: {v_st}"
            # Boost Contrast (+4) & Vibrance (+6) for rich saturated Velvia 50!
            run_lua("on_input({down=true}); on_input({down=true}); on_input({down=true}); for i=1,4 do on_input({right=true}) end; on_tick(); on_tick()", wait_s=0.18)  # Row 4 Contrast +4
            run_lua("for i=1,4 do on_input({down=true}) end; for i=1,6 do on_input({right=true}) end; on_tick(); on_tick()", wait_s=0.18)  # Row 8 Vibrance +6
            shot(1.4, "Saturated\nFuji Velvia 50", "Vivid Slide + Tone Sliders",
                 ["Fuji Velvia 50 ROM KAN",
                  "Contrast +4, Vibrance +6",
                  "Lush greens & vivid petals"],
                 "VELVIA 50 + VIB +6")

            # --- SCENE 10: Pixel-Perfect Split View + Smooth Front-Dial Wipe on Saturated Velvia 50! ---
            run_lua("on_input({info=true})")
            run_lua("on_input({raw=true})", wait_s=0.25)
            shot(1.1, "Hardware B2Y\nBefore | After", "Natural RAW vs. Velvia 50",
                 ["Left: Neutral Stock RAW\nRight: Saturated Velvia 50",
                  "0.00 px hardware B2Y align",
                  "Front Dial glides split!"],
                 "RAW -> SPLIT VIEW")

            for _ in range(6):
                run_lua("on_input({front_dial=-1})", wait_s=0.04)
                shot(0.13, "Hardware B2Y\nSplit Wipe", "Velvia 50 Front-Dial Glide",
                     ["~1.5 ms cached SDRAM wipe",
                      "Bit-exact 0.00 px align",
                      "Zero full-frame flicker"],
                     "FRONT DIAL  <<<", wait_s=0.02)
            for _ in range(12):
                run_lua("on_input({front_dial=1})", wait_s=0.04)
                shot(0.13, "Hardware B2Y\nSplit Wipe", "Velvia 50 Front-Dial Glide",
                     ["~1.5 ms cached SDRAM wipe",
                      "Bit-exact 0.00 px align",
                      "Zero full-frame flicker"],
                     "FRONT DIAL  >>>", wait_s=0.02)
            for _ in range(6):
                run_lua("on_input({front_dial=-1})", wait_s=0.04)
                shot(0.12, "Hardware B2Y\nSplit Wipe", "Center Split Line",
                     ["~1.5 ms cached SDRAM wipe",
                      "Bit-exact 0.00 px align",
                      "Zero full-frame flicker"],
                     "FRONT DIAL  <<<", wait_s=0.02)

            # --- SCENE 10b: Crunchy B&W (Kodak Tri-X 400 + High Contrast + Film Grain + r^2 Vignette!) ---
            run_lua("on_input({info=true})")  # Show deck again while Split View stays ON (zero-flash sim change!)
            run_lua("on_input({ael=true})", wait_s=0.22)  # Reset sliders cleanly (keeps rec_i on Velvia 50 in Slide(2); row stays 8)
            run_lua("for i=1,7 do on_input({up=true}) end")
            run_lua("on_input({ok=true})")  # Row 1 OK -> 3-Col Picker (starts in Slide(2))
            run_lua("on_input({front_dial=1}); on_input({right=true}); on_input({right=true}); on_input({down=true})")
            shot(0.75, "Film Lab\nRecipe Picker", "B&W -> Kodak -> Tri-X 400",
                 ["12 classic B&W emulsions:\nTri-X, HP5, Delta, Acros",
                  "Zero-flash update even\nwith Split View active!"],
                 "OK -> Tri-X 400")
            bw_st = run_lua("on_input({ok=true}); print('TRIX', ui_screen_state())", wait_s=0.25)
            print("Tri-X state:", bw_st, flush=True)
            assert "raw_dev" in bw_st and "Tri-X 400" in bw_st, f"Expected Tri-X 400, got: {bw_st}"
            # Dial in crunchy B&W: Contrast +8 (Row 4), Shadows -5 (Row 5), Black Point +4 (Row 7), Film Grain Heavy (Row 11), Vignette Medium (Row 12)!
            run_lua("on_input({down=true}); on_input({down=true}); on_input({down=true}); for i=1,8 do on_input({right=true}) end; on_tick(); on_tick()", wait_s=0.16)  # Row 4 Contrast +8
            run_lua("on_input({down=true}); for i=1,5 do on_input({left=true}) end; on_tick(); on_tick()", wait_s=0.16)  # Row 5 Shadows -5
            run_lua("on_input({down=true}); on_input({down=true}); for i=1,4 do on_input({right=true}) end; on_tick(); on_tick()", wait_s=0.16)  # Row 7 Black Pt +4
            run_lua("for i=1,4 do on_input({down=true}) end; on_input({right=true}); on_input({right=true}); on_input({right=true}); on_tick(); on_tick()", wait_s=0.18)  # Row 11 Film Grain Heavy
            run_lua("on_input({down=true}); on_input({right=true}); on_input({right=true}); on_tick(); on_tick()", wait_s=0.18)  # Row 12 Optical r^2 Vignette Medium (128)
            shot(1.4, "Crunchy Tri-X 400\n+ Film Grain", "High-Contrast B&W + FX",
                 ["Kodak Tri-X 400 ROM B&W",
                  "Contrast +8, Shadows -5,\nBlack Pt +4",
                  "Heavy Film Grain + Vignette"],
                 "TRI-X + GRAIN")

            # Hide deck to admire full Split View: Color RAW vs. Crunchy Grainy Tri-X 400!
            run_lua("on_input({info=true})", wait_s=0.12)
            shot(1.1, "Color RAW vs.\nCrunchy Tri-X", "Zero-Flash Split Compare",
                 ["Left: Color Natural RAW\nRight: Grainy Tri-X 400",
                  "Wipe live with Front Dial",
                  "Zoom in to inspect grain!"],
                 "COLOR | CRUNCHY B&W")
            for _ in range(5):
                run_lua("on_input({front_dial=1})", wait_s=0.04)
                shot(0.13, "Color RAW vs.\nCrunchy Tri-X", "Front-Dial Split Wipe",
                     ["Instant ~1.5 ms wipe\nbetween Color & B&W",
                      "Zero full-frame flicker"],
                     "FRONT DIAL  >>>", wait_s=0.02)
            for _ in range(5):
                run_lua("on_input({front_dial=-1})", wait_s=0.04)
                shot(0.13, "Color RAW vs.\nCrunchy Tri-X", "Front-Dial Split Wipe",
                     ["Instant ~1.5 ms wipe\nbetween Color & B&W",
                      "Zero full-frame flicker"],
                     "FRONT DIAL  <<<", wait_s=0.02)

            # --- SCENE 11: 4-Step Rear-Dial HW Zoom (1x -> 2x -> 3x -> 1:1) WITH Split Retained! ---
            for z_lbl in ("REAR DIAL  2x ZOOM", "REAR DIAL  3x ZOOM", "REAR DIAL  1:1 PIXELS"):
                run_lua("on_input({rear_dial=1})", wait_s=0.22)
                shot(0.95, "4-Step HW B2Y\nZoom + Split", "Inspect Grain & Stamens 1:1",
                     ["1x -> 2x -> 3x -> 1:1\nnative sensor pixels",
                      "Color | B&W split stays\nlocked at 0.00 px",
                      "D-Pad pans live window"],
                     z_lbl)

            run_lua("on_input({right=true}); on_input({down=true})", wait_s=0.18)
            shot(0.75, "1:1 Native\nSensor Pan", "Crisp Grain & Petal Detail",
                 ["D-Pad pans true 1:1\n12-bit Bayer crop",
                  "Front Dial wipes split\neven while zoomed in!"],
                 "D-PAD PAN (1:1)")
            for _ in range(4):
                run_lua("on_input({front_dial=-1})", wait_s=0.04)
                shot(0.16, "1:1 Native\nSplit Wipe", "Zoomed Before | After",
                     ["Front Dial wipes live\n1:1 sensor pixels",
                      "OK exits zoom cleanly"],
                     "FRONT DIAL (1:1)", wait_s=0.02)

            run_lua("on_input({ok=true})", wait_s=0.18)
            run_lua("on_input({raw=true})", wait_s=0.15)
            run_lua("on_input({info=true})", wait_s=0.12)

            # --- SCENE 12: Interactive Move / Resize Crop Frame Editor (Row 15) ---
            # Currently on Row 12 (Vignette) -> step down 3 times to Row 15 (Crop & Aspect)
            run_lua("for i=1,3 do on_input({down=true}) end", wait_s=0.1)
            shot(0.7, "Interactive\nCrop Editor", "Row 15: Crop & Aspect",
                 ["0-ms pure LVGL frame\noverlay (zero B2Y lag!)",
                  "D-Pad: Move crop box\nFront Dial: Resize 30-100%",
                  "Rear Dial: Aspect ratio"],
                 "ROW 15  OK -> CROP")
            run_lua("on_input({ok=true})", wait_s=0.12)
            shot(0.65, "Interactive\nCrop Editor", "Move & Resize Crop Frame",
                 ["D-Pad: Move box freely",
                  "Front Dial: Shrink/Grow",
                  "Rear Dial: Cycle Aspect"],
                 "CROP FRAME EDITOR")

            for ev_lua, pill, dur in [
                ("on_input({front_dial=-1}); on_input({front_dial=-1})", "FRONT: Resize 90%", 0.35),
                ("on_input({front_dial=-1}); on_input({front_dial=-1})", "FRONT: Resize 80%", 0.35),
                ("on_input({front_dial=-1}); on_input({front_dial=-1})", "FRONT: Resize 70%", 0.45),
                ("on_input({rear_dial=1}); on_input({rear_dial=1}); on_input({rear_dial=1}); on_input({rear_dial=1})", "REAR: 16:9 Cinema", 0.55),
                ("on_input({right=true}); on_input({right=true})", "D-PAD: Move Right", 0.38),
                ("on_input({up=true}); on_input({up=true})", "D-PAD: Move Up", 0.38),
                ("on_input({left=true}); on_input({down=true})", "D-PAD: Frame Subject", 0.45),
                ("on_input({rear_dial=1})", "REAR: 65:24 XPan", 0.65),
                ("on_input({ok=true})", "OK -> Commit Crop", 0.9),
            ]:
                run_lua(ev_lua, wait_s=0.05)
                shot(dur, "Interactive\nCrop Editor", "0-ms Live Framing Guide",
                     ["Even-aligned 4:2:2 HW\ncrop on full-res export",
                      "Supports 3:2, 4:3, 4:5,\n1:1, 16:9 & 65:24 XPan",
                      "GREEN resets to Full"],
                     pill, wait_s=0.02)

            # Clean fullscreen finale showing finished photo + crop frame!
            run_lua("on_input({info=true})", wait_s=0.12)
            shot(1.8, "Pentax K10D\nPentH4X v1.90", "2006 Hardware, Reborn",
                 ["100% Open-Source FR60 C\n+ LVGL 9 + Lua 5.4",
                  "58+ HW Film Stocks,\nSplit View & Crop Lab",
                  "Running on real silicon!"],
                 "PENTAX K10D PentH4X")

            host.close()
            qs.close()
        finally:
            qemu.terminate()
            try:
                qemu.communicate(timeout=10)
            except Exception:
                qemu.kill()
                qemu.communicate()

    if args.cache_dir and not args.reencode:
        os.makedirs(args.cache_dir, exist_ok=True)
        meta = []
        for idx, (sp, dur, ch, sub, bul, pill) in enumerate(timeline):
            fn = f"shot_{idx:04d}.png"
            shutil.copyfile(sp, os.path.join(args.cache_dir, fn))
            meta.append({"file": fn, "dur": dur, "ch": ch, "sub": sub, "bul": bul, "pill": pill})
        with open(os.path.join(args.cache_dir, "storyboard.json"), "w") as jf:
            json.dump(meta, jf, indent=2)
        print(f"Saved storyboard cache to {args.cache_dir}", flush=True)

    if args.hold_scale != 1.0:
        timeline = [
            (sp, dur * args.hold_scale if dur >= 0.45 else dur, ch, sub, bul, pill)
            for sp, dur, ch, sub, bul, pill in timeline
        ]

    total_dur = sum(t[1] for t in timeline)
    print(f"Captured {len(timeline)} storyboard shots ({total_dur:.1f}s @ {args.fps} fps)! Encoding...", flush=True)

    # Save representative keyframes
    kf_dir = os.path.join(args.out_dir, "keyframes")
    os.makedirs(kf_dir, exist_ok=True)
    for old in os.listdir(kf_dir):
        if old.endswith(".png"):
            os.remove(os.path.join(kf_dir, old))

    want = [
        ("Cold Boot Splash", None, "01_boot_splash.png", "Boot Splash"),
        ("Shooting Status HUD", None, "02_home_hud.png", "Shooting HUD"),
        ("7-Card Fn Quick Compass", "Fn BUTTON", "03_fn_compass.png", "7-Card Fn Compass"),
        ("M42 Vintage Lens Picker", "Fn + U+L", "04_m42_lens_picker.png", "M42 Lens Picker"),
        ("Crop & Anamorphic Desqueeze", "2.00x", "05_crop_desq_picker.png", "Crop & Desqueeze"),
        ("3-Column Film Stock Picker", "Portra 400", "06_film_picker_3col.png", "3-Col Film Picker"),
        ("Live 10.2 MP Hardware Capture", None, "07_live_capture.png", "Live 10.2 MP Capture"),
        ("On-Camera Film Lab", None, "08_film_lab.png", "Film Lab"),
        ("Saturated Fuji Velvia 50", None, "09_velvia50.png", "Saturated Velvia 50"),
        ("Hardware B2Y Before | After", None, "10_split_velvia.png", "Velvia Split View"),
        ("Crunchy Tri-X 400 + Film Grain", None, "11_trix_grain.png", "Crunchy Tri-X + Grain"),
        ("Color RAW vs. Crunchy Tri-X", None, "12_split_trix.png", "Color | Tri-X Split"),
        ("4-Step HW B2Y Zoom + Split", "1:1", "13_zoom_1to1_split.png", "1:1 Zoom + Split"),
        ("Interactive Crop Editor", "16:9", "14_crop_editor.png", "Move/Resize Crop"),
        ("Pentax K10D PentH4X v1.90", None, "15_finale.png", "Final Result"),
    ]
    all_kfs = []
    for ch_want, pill_sub, fname, title in want:
        for p, _dur, ch, _sub, _bul, pill in timeline:
            if ch.replace("\n", " ") == ch_want and (pill_sub is None or pill_sub in pill):
                Image.open(p).crop((0, 0, LCD_W, LCD_H)).save(os.path.join(kf_dir, fname))
                all_kfs.append((fname, title))
                break

    hd_dir = os.path.join(tmp, "hd_frames")
    lcd_dir = os.path.join(tmp, "lcd_frames")
    os.makedirs(hd_dir, exist_ok=True)
    os.makedirs(lcd_dir, exist_ok=True)

    hd_list = os.path.join(tmp, "hd_concat.txt")
    lcd_list = os.path.join(tmp, "lcd_concat.txt")

    # Insert clean full-screen studio interstitial chapter cards between major acts
    act_cards = [
        ("Cold Boot Splash", None, 2.0,
         "PENTAX K10D  ·  PentH4X v1.90",
         "2006 Hardware, Reborn",
         "Open-Source FR60 Firmware  ·  LVGL 9 + Lua 5.4"),
        ("7-Card Fn Quick Compass", "Fn BUTTON", 1.7,
         "FAST ERGONOMICS",
         "Fn Compass & Vintage Glass",
         "M42 Lens Picker  ·  Crop & Desqueeze  ·  3-Col Film Picker"),
        ("Live 10.2 MP Hardware Capture", None, 1.6,
         "MILBEAUT M-4 SILICON",
         "Live 10.2 MP Capture",
         "Hardware B2Y  ·  12-Bit DNG + Full Vintage Lens EXIF"),
        ("On-Camera Film Lab", None, 1.7,
         "MOBILE DARKROOM",
         "On-Camera Film Lab",
         "58+ Hardware Film Stocks  ·  Saturated Velvia 50  ·  0.00 px Split"),
        ("Film Lab Recipe Picker", "OK -> Tri-X 400", 1.7,
         "MONOCHROME & TEXTURE",
         "Crunchy Tri-X 400",
         "Organic Film Grain  ·  Optical r² Vignette  ·  Zero-Flash Split"),
        ("4-Step HW B2Y Zoom + Split", "2x ZOOM", 1.6,
         "PIXEL-EXACT LOUPE",
         "4-Step Hardware Zoom",
         "1x → 2x → 3x → 1:1 Native Sensor Pixels  ·  Split Retained"),
        ("Interactive Crop Editor", "ROW 15", 1.6,
         "LIVE FRAMING",
         "Move & Resize Crop",
         "0-ms LVGL Overlay  ·  3:2, 4:5, 1:1, 16:9 & 65:24 XPan"),
    ]
    closing_card = (
        2.4,
        "PENTAX K10D  ·  PentH4X v1.90",
        "2006 Silicon. Modern Darkroom.",
        "100% Open-Source  ·  Running on Physical K10D Hardware",
    )

    used_cards = set()
    entries = []  # ("card", dur, eye, title, sub) | ("shot", png_path, dur, ch, sub, bul, pill)
    for png_path, dur, ch, sub, bul, pill in timeline:
        ch_flat = " ".join(ch.split())
        for ci, (m_ch, m_pill, cdur, eye, ctitle, csub) in enumerate(act_cards):
            if ci not in used_cards and ch_flat == m_ch and (m_pill is None or m_pill in pill):
                used_cards.add(ci)
                entries.append(("card", cdur, eye, ctitle, csub))
        entries.append(("shot", png_path, dur, ch, sub, bul, pill))
    entries.append(("card", *closing_card))

    total_hd_dur = sum(e[1] if e[0] == "card" else e[2] for e in entries)
    elapsed = 0.0
    hd_p = lcd_p = ""
    card_idx = 0
    shot_idx = 0
    with open(hd_list, "w") as fh, open(lcd_list, "w") as fl:
        for ent in entries:
            if ent[0] == "card":
                _, cdur, eye, ctitle, csub = ent
                prog = (elapsed + cdur * 0.5) / total_hd_dur
                hd_im = render_interstitial_card(eye, ctitle, csub, prog, (1280, 1080))
                hd_p = os.path.join(hd_dir, f"c_{card_idx:04d}.png")
                hd_im.save(hd_p)
                fh.write(f"file '{hd_p}'\nduration {cdur:.4f}\n")
                # Also include clean 1280x960 title cards in the pure LCD version for pacing? Keep lcd_raw pure LCD!
                card_idx += 1
                elapsed += cdur
            else:
                _, png_path, dur, ch, sub, bul, pill = ent
                lcd_im = Image.open(png_path).convert("RGB").crop((0, 0, LCD_W, LCD_H))
                hd_im = render_annotated_frame(lcd_im, ch, sub, bul, pill, (elapsed + dur * 0.5) / total_hd_dur, args.brand)
                hd_p = os.path.join(hd_dir, f"f_{shot_idx:04d}.png")
                lcd_p = os.path.join(lcd_dir, f"l_{shot_idx:04d}.png")
                hd_im.save(hd_p)
                lcd_im.resize((1280, 960), Image.Resampling.NEAREST).save(lcd_p)
                fh.write(f"file '{hd_p}'\nduration {dur:.4f}\n")
                fl.write(f"file '{lcd_p}'\nduration {dur:.4f}\n")
                shot_idx += 1
                elapsed += dur
        fh.write(f"file '{hd_p}'\n")
        fl.write(f"file '{lcd_p}'\n")
    total_dur = total_hd_dur

    mp4_hd = os.path.join(args.out_dir, "penth4x_sizzle_reel.mp4")
    mp4_lcd = os.path.join(args.out_dir, "penth4x_sizzle_lcd_raw.mp4")
    gif_out = os.path.join(args.out_dir, "penth4x_sizzle_preview.gif")

    subprocess.run([
        "ffmpeg", "-y", "-f", "concat", "-safe", "0", "-i", hd_list,
        "-vf", f"fps={args.fps},format=yuv420p",
        "-c:v", "libx264", "-preset", "medium", "-crf", "18", "-movflags", "+faststart",
        mp4_hd
    ], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)

    subprocess.run([
        "ffmpeg", "-y", "-f", "concat", "-safe", "0", "-i", lcd_list,
        "-vf", f"fps={args.fps},format=yuv420p",
        "-c:v", "libx264", "-preset", "medium", "-crf", "18", "-movflags", "+faststart",
        mp4_lcd
    ], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)

    if not args.no_gif:
        subprocess.run([
            "ffmpeg", "-y", "-i", mp4_hd,
            "-vf", "fps=10,scale=640:-1:flags=lanczos,split[s0][s1];[s0]palettegen=max_colors=128[p];[s1][p]paletteuse=dither=bayer",
            gif_out
        ], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)

    # Contact sheet
    cols = 4
    rows = max(1, (len(all_kfs) + cols - 1) // cols)
    cs = Image.new("RGB", (cols * 330 + 10, rows * 270 + 10), (14, 16, 22))
    cd = ImageDraw.Draw(cs)
    for idx, (fname, title) in enumerate(all_kfs):
        im = Image.open(os.path.join(kf_dir, fname)).resize((320, 240), Image.Resampling.LANCZOS)
        gx, gy = (idx % cols) * 330 + 10, (idx // cols) * 270 + 24
        cs.paste(im, (gx, gy))
        cd.text((gx + 4, gy - 18), title, font=F_SMALL, fill=(245, 183, 49))
    cs_path = os.path.join(args.out_dir, "penth4x_sizzle_contact_sheet.png")
    cs.save(cs_path)

    kf_html = "\n".join(
        f'    <figure><img src="keyframes/{fn}" alt="{t}"><figcaption>{t}</figcaption></figure>'
        for fn, t in all_kfs
    )
    gif_link = '<a href="penth4x_sizzle_preview.gif" download>Download Animated GIF</a>' if not args.no_gif else ''
    html = f"""<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<title>Pentax K10D PentH4X — UI & Film Lab Sizzle Reel</title>
<style>
  body {{ background:#0b0e14; color:#e5eaf2; font-family:system-ui,-apple-system,sans-serif; max-width:1280px; margin:24px auto; padding:0 20px; }}
  h1 {{ color:#f5b731; margin-bottom:4px; }}
  .sub {{ color:#94a3b8; margin-bottom:20px; }}
  video {{ width:100%; border-radius:10px; border:2px solid #2b354b; background:#000; }}
  .links {{ margin:14px 0 28px; display:flex; gap:14px; flex-wrap:wrap; }}
  .links a {{ background:#182032; color:#f5b731; padding:8px 14px; border-radius:6px; text-decoration:none; border:1px solid #334155; font-weight:600; }}
  .grid {{ display:grid; grid-template-columns:repeat(auto-fill, minmax(280px, 1fr)); gap:14px; }}
  figure {{ margin:0; background:#141925; border:1px solid #283248; border-radius:8px; overflow:hidden; }}
  figure img {{ width:100%; display:block; }}
  figcaption {{ padding:8px 10px; font-size:13px; color:#cbd5e1; }}
</style>
</head>
<body>
  <h1>Pentax K10D — PentH4X v1.90 Sizzle Reel</h1>
  <div class="sub">100% live-captured from QEMU-FRN running {os.path.basename(args.fw)} + {os.path.basename(args.dng)} ({total_dur:.1f}s @ {args.fps}fps)</div>
  <video controls autoplay loop muted playsinline src="penth4x_sizzle_reel.mp4"></video>
  <div class="links">
    <a href="penth4x_sizzle_reel.mp4" download>Download Annotated 2x LCD MP4 (1280x1080)</a>
    <a href="penth4x_sizzle_lcd_raw.mp4" download>Download Pure 2x LCD MP4 (1280x960)</a>
    {gif_link}
  </div>
  <h2>Keyframes ({len(all_kfs)})</h2>
  <div class="grid">
{kf_html}
  </div>
</body>
</html>
"""
    with open(os.path.join(args.out_dir, "index.html"), "w") as f:
        f.write(html)

    shutil.rmtree(tmp, ignore_errors=True)
    print("SIZZLE REEL COMPLETE!", flush=True)
    for p in (mp4_hd, mp4_lcd, gif_out, cs_path):
        if os.path.exists(p):
            print(f"  {os.path.basename(p)}: {os.path.getsize(p):,} B", flush=True)


if __name__ == "__main__":
    main()
