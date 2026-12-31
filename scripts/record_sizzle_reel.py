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
import math
import os
import random
import shutil
import socket
import struct
import subprocess
import sys
import tempfile
import time
import wave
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
F_DIAG_TITLE = load_font(44, True)
F_DIAG_H2 = load_font(24, True)
F_DIAG_BODY = load_font(20, False)
F_DIAG_MONO = load_font(18, True)
F_DIAG_SMALL = load_font(16, False)
F_LCD_TITLE = load_font(20, True)
F_LCD_BODY = load_font(16, True)
F_LCD_SMALL = load_font(14, False)


def _draw_card_chrome(canvas: Image.Image, eyebrow: str, title: str, progress: float) -> ImageDraw.ImageDraw:
    w, h = canvas.size
    d = ImageDraw.Draw(canvas)
    # Corner optical brackets
    m, blen = 44, 34
    col_b = (245, 183, 49)
    for (x0, y0, x1, y1) in [
        (m, m, m + blen, m + 4), (m, m, m + 4, m + blen),
        (w - m - blen, m, w - m, m + 4), (w - m - 4, m, w - m, m + blen),
        (m, h - m - 4, m + blen, h - m), (m, h - m - blen, m + 4, h - m),
        (w - m - blen, h - m - 4, w - m, h - m), (w - m - 4, h - m - blen, w - m, h - m),
    ]:
        d.rectangle([x0, y0, x1, y1], fill=col_b)

    def centered(text, y, font, fill):
        bb = d.textbbox((0, 0), text, font=font)
        d.text(((w - (bb[2] - bb[0])) // 2, y), text, font=font, fill=fill)

    centered(eyebrow, 72, F_CARD_EYE, (245, 183, 49))
    centered(title, 114, F_DIAG_TITLE, (255, 255, 255))
    d.rectangle([w // 2 - 140, 178, w // 2 + 140, 181], fill=(70, 92, 126))

    # Bottom progress bar
    d.rectangle([0, h - 6, w - 1, h - 1], fill=(28, 34, 48))
    d.rectangle([0, h - 6, max(8, int(w * max(0.0, min(1.0, progress)))), h - 1], fill=col_b)
    return d


def _render_prebuilt_slide(img_path: str, progress: float, size=(1280, 1080)) -> Image.Image:
    """Load an exact QA-verified 1280x1080 slide card and paint the live timeline progress bar."""
    canvas = Image.open(img_path).convert("RGB")
    if canvas.size != size:
        canvas = canvas.resize(size, Image.Resampling.LANCZOS)
    w, h = canvas.size
    d = ImageDraw.Draw(canvas)
    d.rectangle([0, h - 6, w - 1, h - 1], fill=(28, 34, 48))
    d.rectangle([0, h - 6, max(8, int(w * max(0.0, min(1.0, progress)))), h - 1], fill=(245, 183, 49))
    return canvas


def render_m42_metering_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Billboard-clean visual: Spot-On Exposure on Fast Vintage M42 Glass."""
    canvas = Image.new("RGB", size, (10, 13, 19))
    d = _draw_card_chrome(canvas, "FAST VINTAGE GLASS  ·  ACCURATE METERING",
                          "Spot-On Exposure on Manual M42 Lenses", progress)

    # Left hero panel: Big, instantly readable Stock vs PentH4X exposure curve
    px0, py0, px1, py1 = 76, 224, 796, 864
    d.rounded_rectangle([px0, py0, px1, py1], radius=14, fill=(16, 22, 33), outline=(54, 72, 102), width=2)
    d.text((px0 + 28, py0 + 22), "Real Camera Test  (f/1.4 to f/8.0)", font=F_DIAG_H2, fill=(255, 255, 255))
    d.text((px0 + 28, py0 + 56), "Takumar 50/1.4  ·  Flektogon 35/2.4  ·  Helios-40 85/1.5", font=F_DIAG_SMALL, fill=(130, 212, 255))

    gx0, gy0, gx1, gy1 = px0 + 86, py0 + 118, px1 - 38, py1 - 110
    def ev_to_y(ev):
        return int(gy0 + ((0.5 - ev) / 2.2) * (gy1 - gy0))

    for ev in (0.5, 0.0, -0.5, -1.0, -1.5):
        yy = ev_to_y(ev)
        col = (95, 118, 150) if ev == 0.0 else (34, 44, 62)
        d.line([(gx0, yy), (gx1, yy)], fill=col, width=2 if ev == 0.0 else 1)
        d.text((gx0 - 72, yy - 10), f"{ev:+.1f}EV", font=F_DIAG_SMALL,
               fill=(220, 232, 248) if ev == 0.0 else (120, 140, 170))

    stops = ["f/1.4", "f/2.0", "f/2.8", "f/4.0", "f/5.6", "f/8.0"]
    stock_ev = [-1.42, -1.30, -1.08, -0.55, -0.18, 0.00]
    fixed_ev = [-0.14, +0.08, +0.12, -0.04, -0.02, 0.00]
    xs = [int(gx0 + i * (gx1 - gx0) / (len(stops) - 1)) for i in range(len(stops))]
    for x, lbl in zip(xs, stops):
        d.line([(x, gy0), (x, gy1)], fill=(26, 34, 50), width=1)
        d.text((x - 18, gy1 + 14), lbl, font=F_DIAG_BODY, fill=(195, 212, 236))

    pts_stock = [(x, ev_to_y(v)) for x, v in zip(xs, stock_ev)]
    pts_fixed = [(x, ev_to_y(v)) for x, v in zip(xs, fixed_ev)]
    d.line(pts_stock, fill=(242, 86, 86), width=6)
    d.line(pts_fixed, fill=(76, 228, 138), width=6)
    for x, y in pts_stock:
        d.ellipse([x - 8, y - 8, x + 8, y + 8], fill=(242, 86, 86), outline=(255, 220, 220), width=2)
    for x, y in pts_fixed:
        d.ellipse([x - 8, y - 8, x + 8, y + 8], fill=(76, 228, 138), outline=(225, 255, 236), width=2)

    # Direct on-chart callout badges (readable in 1 second!)
    d.text((xs[0] + 16, ev_to_y(+0.34)), "PentH4X: Spot-On (0.0 EV)", font=F_DIAG_H2, fill=(96, 240, 152))
    d.text((xs[1] + 24, ev_to_y(-1.38)), "Stock K10D: -1.4 EV Too Dark", font=F_DIAG_H2, fill=(255, 118, 118))

    # Right panel: 3 ultra-clean billboard pills (big headline + 1 short line each)
    rx0, rx1 = 824, 1204
    pills = [
        ("AUTO METERING", (76, 228, 138), "Fixes -1.4 EV Error", "Accurate wide-open shots"),
        ("REAR E-DIAL", (245, 183, 49), "Dial F1.4 - F22", "Live metering every click"),
        ("EXIF + SHAKE RED.", (108, 208, 255), "Real Lens Data", "Auto SR + DNG/JPEG EXIF"),
    ]
    cy = 224
    for tag, col, big, sub in pills:
        d.rounded_rectangle([rx0, cy, rx1, cy + 196], radius=14, fill=(16, 22, 33), outline=col, width=2)
        d.rounded_rectangle([rx0 + 22, cy + 22, rx0 + 242, cy + 54], radius=6, fill=col)
        d.text((rx0 + 32, cy + 26), tag, font=F_DIAG_MONO, fill=(12, 15, 22))
        d.text((rx0 + 22, cy + 78), big, font=F_TITLE, fill=(255, 255, 255))
        d.text((rx0 + 22, cy + 134), sub, font=F_DIAG_BODY, fill=(196, 212, 236))
        cy += 222

    d.rounded_rectangle([76, 892, 1204, 978], radius=12, fill=(20, 28, 42), outline=(245, 183, 49), width=2)
    foot = "Measured live on K10D silicon  ·  Next: Live SAFOX VIII Phase Scope"
    bb = d.textbbox((0, 0), foot, font=F_DIAG_H2)
    d.text(((size[0] - (bb[2] - bb[0])) // 2, 920), foot, font=F_DIAG_H2, fill=(245, 183, 49))
    return canvas


def render_stock_1d_luts_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Dedicated Pentax 2006 Stock 1D LUTs comparison slide (Bright, Color Filter, Aerochrome wall)."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_stock_1d_luts.png", progress, size)


def render_kan_how_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """6-panel visual explainer: Pre-Rotation -> Rotate -> 2x 1D Stripes -> Sum -> Cut Wings -> Result + MCAS."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_kan_how_4step.png", progress, size)


def _render_kan_triptych_card(eyebrow: str, title: str, punchline: str,
                              mesh_im_src, photo_im_src, cols,
                              progress: float, size=(1280, 1080)) -> Image.Image:
    """Shared 3-column 1D LUT vs Hardware KAN vs True 3D LUT visual proof card."""
    canvas = Image.new("RGB", size, (10, 13, 19))
    d = _draw_card_chrome(canvas, eyebrow, title, progress)

    cw, gap = 366, 24
    sx = (size[0] - (3 * cw + 2 * gap)) // 2
    cy0, cy1 = 208, 864
    mesh_sz = 312
    photo_w, photo_h = 336, 224

    for idx, (hdr, sub, col, mesh_box, photo_box) in enumerate(cols):
        x0 = sx + idx * (cw + gap)
        x1 = x0 + cw
        border_w = 4 if idx == 1 else 2
        d.rounded_rectangle([x0, cy0, x1, cy1], radius=14, fill=(16, 22, 34), outline=col, width=border_w)

        bb_h = d.textbbox((0, 0), hdr, font=F_TITLE)
        d.text((x0 + (cw - (bb_h[2] - bb_h[0])) // 2, cy0 + 14), hdr, font=F_TITLE, fill=col)

        mx0 = x0 + (cw - mesh_sz) // 2
        my0 = cy0 + 60
        if mesh_im_src is not None:
            mesh_im = mesh_im_src.crop(mesh_box).resize((mesh_sz, mesh_sz), Image.Resampling.LANCZOS)
            canvas.paste(mesh_im, (mx0, my0))
            d.rectangle([mx0 - 1, my0 - 1, mx0 + mesh_sz, my0 + mesh_sz], outline=col, width=2)

        px0 = x0 + (cw - photo_w) // 2
        py0 = my0 + mesh_sz + 14
        if photo_im_src is not None:
            photo_im = photo_im_src.crop(photo_box).resize((photo_w, photo_h), Image.Resampling.LANCZOS)
            canvas.paste(photo_im, (px0, py0))
            d.rectangle([px0 - 1, py0 - 1, px0 + photo_w, py0 + photo_h],
                        outline=col if idx == 1 else (72, 88, 118), width=2 if idx == 1 else 1)

        bb_s = d.textbbox((0, 0), sub, font=F_DIAG_H2)
        d.text((x0 + (cw - (bb_s[2] - bb_s[0])) // 2, cy1 - 36), sub, font=F_DIAG_H2, fill=(236, 242, 252))

    d.rounded_rectangle([76, 890, 1204, 972], radius=12, fill=(20, 28, 42), outline=(245, 183, 49), width=2)
    bb = d.textbbox((0, 0), punchline, font=F_DIAG_H2)
    d.text(((size[0] - (bb[2] - bb[0])) // 2, 917), punchline, font=F_DIAG_H2, fill=(245, 183, 49))
    return canvas


def render_kan_architecture_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Realistic film example first: Fuji Fortia SP 50 on IMGP1098.DNG sky + 3D warp surfaces."""
    fig12_path = "/home/memorai/k10d-writeup/images/fig12_primer_color_warp_velvia.png"
    fig12 = Image.open(fig12_path).convert("RGB") if os.path.exists(fig12_path) else None
    sky_path = "/home/memorai/k10d-writeup/images/fig12_fortia_sky_triptych.png"
    sky_trip = Image.open(sky_path).convert("RGB") if os.path.exists(sky_path) else None
    cols = [
        ("1D LUT ONLY", "Flat sky — can't warp 3D", (242, 86, 86),
         (627, 158, 1046, 576), (0, 0, 968, 648)),
        ("HARDWARE KAN", "Fortia sky on 1D LUT hardware", (245, 183, 49),
         (1151, 158, 1569, 576), (968, 0, 1936, 648)),
        ("TRUE 3D LUT", "Reference 3D film look", (76, 228, 138),
         (1674, 158, 2092, 576), (1936, 0, 2904, 648)),
    ]
    return _render_kan_triptych_card(
        "HARDWARE ACCELERATED FILM SIMULATION · FUJI FORTIA SP 50",
        "3D Film LUTs via KANs on 2006 1D-LUT Hardware",
        "58+ true 3D film looks — running on 2006 1D-LUT hardware",
        fig12, sky_trip, cols, progress, size,
    )


def render_kan_extreme_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Extreme 3D fold proof: Kodak Aerochrome infrared red foliage on IMGP1072.DNG."""
    mesh_path = "/home/memorai/k10d-writeup/images/fig12_aerochrome_meshes.png"
    mesh_trip = Image.open(mesh_path).convert("RGB") if os.path.exists(mesh_path) else None
    photo_path = "/home/memorai/k10d-writeup/images/fig12_aerochrome_daylily_triptych.png"
    photo_trip = Image.open(photo_path).convert("RGB") if os.path.exists(photo_path) else None
    cols = [
        ("1D LUT ONLY", "Tints whole frame — can't split", (242, 86, 86),
         (0, 0, 480, 480), (0, 0, 968, 648)),
        ("HARDWARE KAN", "Maps foliage to infrared red", (245, 183, 49),
         (480, 0, 960, 480), (968, 0, 1936, 648)),
        ("TRUE 3D LUT", "Reference 3D film look", (76, 228, 138),
         (960, 0, 1440, 480), (1936, 0, 2904, 648)),
    ]
    return _render_kan_triptych_card(
        "EXTREME 3D COLOR FOLD · KODAK AEROCHROME",
        "How Far 2006 1D-LUT Hardware Can Bend 3D Color",
        "Even extreme infrared false-color folds run in 2006 1D-LUT silicon",
        mesh_trip, photo_trip, cols, progress, size,
    )


def render_dct_how_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Plain-English Fast Hardware Denoising explainer (replaces old 16x Astro DCT slide)."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_fast_dct_explainer.png", progress, size)


def render_pedestal_chart_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """4-panel dark-theme chart explaining why shadows go purple & the 0 ms Hardware Neutral Pedestal."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_pedestal_chart.png", progress, size)


def render_pedestal_3col_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """3-column live Body #1 ISO 12,800 progression: Stock Zero-Clip -> +0ms HW Pedestal -> +Fast HW (<1.5s)."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_pedestal_3col.png", progress, size)


def render_iso12800_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Giant live Body #1 ISO 12,800 split + 1:1 native pixel woodwork/blinds match: Stock vs Fast HW (<1.5s)."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_iso12800_split.png", progress, size)


def render_dct_nr_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Giant 0-px aligned ISO 1600 split + 5x fender/shadow matches: K10D Stock JPG vs PentH4X Fast HW (<1.5s)."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_iso1600_stock_vs_fast_hw.png", progress, size)


def render_jpeg_q98_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Unlocked Mastering-Grade Hardware JPEG (q~98, 4:2:2, up to 15.5 MB) vs Stock q~90 with 28x error maps."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_jpeg_q98.png", progress, size)


def render_astro_cal_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Per-Body Silent Sensor Calibration (0 shutter clicks): Body #1 vs Body #2 2D skew maps & 0/461 shared hot px."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_astro_per_body_cal.png", progress, size)


def render_astro_kdc2_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Astrophoto Mode: 16x12 2D Amp-Glow Calibration + Pre-Demosaic Raw NR on unseen Body #2 ISO 12,800 dark."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_astro_kdc2_proof.png", progress, size)


def render_lua_hotpatch_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Live Lua 5.4 UI & Hot-Patching proof (3 real QEMU-FRN captures on one boot)."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_lua_hotpatch_demo.png", progress, size)


def render_roadmap_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """PentH4X Roadmap: Stock v1.31 -> v1.90 Alpha -> v1.95 Beta (Pentax-free + AF) -> v2.0 Release."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_roadmap.png", progress, size)


def render_bootloader_safety_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Reversible Bootloader Unlock & 2 GB SD Recovery Net + 8 MB NOR Flash Layout."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_bootloader_safety.png", progress, size)


def render_wasm_filmlab_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Browser WASM Film Lab: same QEMU HW + firmware SW C kernels, custom presets, .K10 SD export."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_wasm_filmlab.png", progress, size)


def render_usb_improvements_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """USB 2.0 Overhaul: live CDC-ACM serial console, runtime Mass Storage switch, sync & tethering."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_usb_improvements.png", progress, size)


def render_film_stocks_grid_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """3x3 gallery of 9 distinct K10D hardware film stocks rendered from the same Daylily RAW."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_film_stocks_grid.png", progress, size)


def render_highlight_recovery_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """0 ms Hardware B2Y Scalar Highlight Recovery on Daylily +1 EV and Clouds +1 EV."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_highlight_recovery.png", progress, size)


def render_hw_accelerators_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """All 7 real-silicon Milbeaut M-4 hardware imaging engines unlocked on Body #2."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/images/slide_hw_accelerators.png", progress, size)


def render_anamorphic_kowa_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Real Body #2 Kowa Prominar 8Z 2.00x CinemaScope (Subaru XT + Kubota, 20.1 MP + Dehaze)."""
    return _render_prebuilt_slide("/home/memorai/k10d-writeup/sizzle/anamorphic_kowa_preview.png", progress, size)


def render_hw_tricks_card(progress: float, size=(1280, 1080)) -> Image.Image:
    """Billboard-clean 5-tile reveal: What Your Pentax K10D Can Do Now."""
    canvas = Image.new("RGB", size, (10, 13, 19))
    d = _draw_card_chrome(canvas, "2006 CAMERA  ·  2026 CAPABILITIES",
                          "What Your Pentax K10D Can Do Now", progress)

    top_tiles = [
        ("HARDWARE KANs", "58+ Film Looks", (245, 183, 49), [
            "3D Velvia, Portra & Tri-X",
            "on 2006 1D-LUT hardware",
        ]),
        ("ISO 50 - 12,800", "+3 Stops Unlocked", (196, 138, 255), [
            "Hardware Black-Level Offset +",
            "~2.7s shifted DCT & chroma NR",
        ]),
        ("VINTAGE GLASS", "Spot-On M42", (108, 208, 255), [
            "Accurate fast-glass metering,",
            "auto Shake Reduction & EXIF",
        ]),
    ]
    tw, th, tgap = 356, 272, 28
    tx = (size[0] - (3 * tw + 2 * tgap)) // 2
    ty0 = 236
    for idx, (tag, title, col, lines) in enumerate(top_tiles):
        x0 = tx + idx * (tw + tgap)
        d.rounded_rectangle([x0, ty0, x0 + tw, ty0 + th], radius=14, fill=(16, 22, 34), outline=col, width=2)
        d.rounded_rectangle([x0 + 20, ty0 + 20, x0 + 236, ty0 + 52], radius=6, fill=col)
        d.text((x0 + 30, ty0 + 24), tag, font=F_DIAG_MONO, fill=(12, 15, 22))
        d.text((x0 + 20, ty0 + 78), title, font=F_TITLE, fill=(255, 255, 255))
        for li, ln in enumerate(lines):
            d.text((x0 + 20, ty0 + 144 + li * 42), ln, font=F_DIAG_BODY, fill=(214, 228, 246))

    bot_tiles = [
        ("20.1 MP ANAMORPHIC", "Full-Res Desqueeze", (76, 228, 138), [
            "7744x2592 widescreen JPEGs (1.33x - 2.00x)",
            "via seamless hardware JPEG row stitching",
        ]),
        ("ON-CAMERA DARKROOM", "Film Lab + q~98 JPEG", (255, 138, 118), [
            "Haze · Filmic · Color Balance · Grain · 1:1 Split",
            "Mastering q~98 4:2:2 JPEGs (up to 15.5 MB)",
        ]),
    ]
    bw, bh, bgap = 548, 244, 28
    bx = (size[0] - (2 * bw + bgap)) // 2
    by0 = 548
    for idx, (tag, title, col, lines) in enumerate(bot_tiles):
        x0 = bx + idx * (bw + bgap)
        d.rounded_rectangle([x0, by0, x0 + bw, by0 + bh], radius=14, fill=(16, 22, 34), outline=col, width=2)
        d.rounded_rectangle([x0 + 22, by0 + 20, x0 + 266, by0 + 52], radius=6, fill=col)
        d.text((x0 + 32, by0 + 24), tag, font=F_DIAG_MONO, fill=(12, 15, 22))
        d.text((x0 + 22, by0 + 74), title, font=F_TITLE, fill=(255, 255, 255))
        for li, ln in enumerate(lines):
            d.text((x0 + 22, by0 + 136 + li * 40), ln, font=F_DIAG_BODY, fill=(214, 228, 246))

    d.rounded_rectangle([76, 852, 1204, 948], radius=12, fill=(20, 28, 42), outline=(245, 183, 49), width=2)
    foot = "PentH4X v1.90 Alpha — running today on real Pentax K10D hardware."
    bb = d.textbbox((0, 0), foot, font=F_DIAG_H2)
    d.text(((size[0] - (bb[2] - bb[0])) // 2, 886), foot, font=F_DIAG_H2, fill=(245, 183, 49))
    return canvas


def synthesize_slr_shutter_wav(wav_path: str, total_dur_s: float, trigger_time_s: float,
                               sr: int = 48000) -> None:
    """Synthesize a realistic Pentax K10D mechanical pentaprism SLR shutter sound at trigger_time_s.

    Models the 4 physical stages of a K10D 1/125s exposure:
      0.000s: Mirror-up damped thump + aperture stop-down click
      0.028s: 1st focal-plane curtain release (crisp metallic transient)
      0.044s: 2nd focal-plane curtain close (1/125s + curtain travel)
      0.082s: Mirror-down return slap + pentaprism chassis damp
    """
    n_total = max(1, int(math.ceil(total_dur_s * sr)))
    clip_len = int(0.24 * sr)
    rng = random.Random(1072)

    # Pre-generate white noise + simple 1-pole lowpass / highpass filtered noise
    raw_n = [rng.uniform(-1.0, 1.0) for _ in range(clip_len)]
    lp_n = [0.0] * clip_len
    hp_n = [0.0] * clip_len
    acc = 0.0
    prev = 0.0
    for i, x in enumerate(raw_n):
        acc = acc * 0.86 + x * 0.14
        lp_n[i] = acc
        hp_n[i] = x - prev * 0.78
        prev = x

    shutter = [0.0] * clip_len
    for i in range(clip_len):
        t = i / float(sr)
        s = 0.0
        # 1) Mirror-up damped thump (0..40ms)
        if t < 0.045:
            env = math.exp(-t / 0.0095) * (1.0 - math.exp(-t / 0.0008))
            f = 155.0 * math.exp(-t / 0.018) + 52.0
            s += env * (0.58 * math.sin(2.0 * math.pi * f * t) + 0.42 * lp_n[i])
        # 2) First curtain metallic click (28..42ms)
        t1 = t - 0.028
        if 0.0 <= t1 < 0.016:
            env = math.exp(-t1 / 0.0028)
            s += 0.65 * env * (0.50 * hp_n[i] + 0.35 * math.sin(2.0 * math.pi * 2650.0 * t1)
                               + 0.20 * math.sin(2.0 * math.pi * 4300.0 * t1))
        # 3) Second curtain close (44..60ms)
        t2 = t - 0.044
        if 0.0 <= t2 < 0.018:
            env = math.exp(-t2 / 0.0032)
            s += 0.60 * env * (0.48 * hp_n[i] + 0.35 * math.sin(2.0 * math.pi * 2150.0 * t2)
                               + 0.20 * math.sin(2.0 * math.pi * 3750.0 * t2))
        # 4) Mirror-down return slap + chassis resonance (82..170ms)
        t3 = t - 0.082
        if 0.0 <= t3 < 0.090:
            env = math.exp(-t3 / 0.015) * (1.0 - math.exp(-t3 / 0.0010))
            f = 190.0 * math.exp(-t3 / 0.022) + 68.0
            s += 0.72 * env * (0.52 * math.sin(2.0 * math.pi * f * t3)
                               + 0.38 * lp_n[i] + 0.14 * hp_n[i] * math.exp(-t3 / 0.004))
        shutter[i] = s

    peak = max(1e-6, max(abs(x) for x in shutter))
    gain = 0.72 / peak  # punchy -2.8 dBFS
    pcm_shutter = bytearray()
    for x in shutter:
        v = max(-32767, min(32767, int(x * gain * 32767.0)))
        pcm_shutter += struct.pack("<hh", v, v)

    start_idx = max(0, min(n_total - clip_len, int(round(trigger_time_s * sr))))
    with wave.open(wav_path, "wb") as wf:
        wf.setnchannels(2)
        wf.setsampwidth(2)
        wf.setframerate(sr)
        zero_chunk = b"\x00\x00\x00\x00" * 4096
        rem = start_idx
        while rem > 0:
            take = min(rem, 4096)
            wf.writeframes(zero_chunk[:take * 4])
            rem -= take
        wf.writeframes(bytes(pcm_shutter))
        rem = n_total - (start_idx + clip_len)
        while rem > 0:
            take = min(rem, 4096)
            wf.writeframes(zero_chunk[:take * 4])
            rem -= take


def _decode_audio_stereo_f32(path: str, sr: int = 48000):
    """Decode any ffmpeg-supported audio file (.wav/.m4a/.mp3/.ogg/.flac) to stereo float32 ndarray (N, 2)."""
    import numpy as np
    raw = subprocess.check_output([
        "ffmpeg", "-v", "error", "-i", path,
        "-ac", "2", "-ar", str(sr), "-f", "f32le", "pipe:1"
    ])
    arr = np.frombuffer(raw, dtype="<f4")
    if len(arr) < 2:
        return np.zeros((0, 2), dtype=np.float32)
    return arr[: (len(arr) // 2) * 2].reshape(-1, 2).copy()


def build_sizzle_audio_wav(wav_path: str, total_dur_s: float, trigger_time_s,
                           shutter_src: str = "", music_src: str = "",
                           music_db: float = -14.0, sr: int = 48000) -> None:
    """Build stereo 48 kHz WAV mixing optional background soundtrack + real (or synth) K10D shutter."""
    import numpy as np
    n_total = max(1, int(math.ceil(total_dur_s * sr)))
    mix = np.zeros((n_total, 2), dtype=np.float32)

    # 1) Background music bed (looped with crossfade if needed, smooth fade-in/out, ducked around shutter)
    if music_src and os.path.exists(music_src):
        mus = _decode_audio_stereo_f32(music_src, sr=sr)
        if len(mus) > 0:
            rms = float(np.sqrt(np.mean(mus ** 2))) + 1e-6
            target_rms = 10.0 ** ((music_db - 4.0) / 20.0)
            mus = np.clip(mus * (target_rms / rms), -0.85, 0.85)
            # Loop seamlessly with 1.5s crossfade if shorter than reel
            xf = min(int(1.5 * sr), len(mus) // 4)
            bed = np.zeros((n_total, 2), dtype=np.float32)
            pos = 0
            first = True
            while pos < n_total:
                rem = n_total - pos
                chunk = mus[: min(len(mus), rem)].copy()
                if not first and xf > 0 and len(chunk) >= xf:
                    ramp = np.linspace(0.0, 1.0, xf, dtype=np.float32)[:, None]
                    bed[pos : pos + xf] = bed[pos : pos + xf] * (1.0 - ramp) + chunk[:xf] * ramp
                    if len(chunk) > xf:
                        bed[pos + xf : pos + len(chunk)] = chunk[xf:]
                else:
                    bed[pos : pos + len(chunk)] = chunk
                first = False
                step = max(1, len(mus) - xf)
                pos += step
            # Smooth 2.0s fade-in and 3.5s fade-out
            fi = min(int(2.0 * sr), n_total // 4)
            fo = min(int(3.5 * sr), n_total // 4)
            if fi > 1:
                bed[:fi] *= np.linspace(0.0, 1.0, fi, dtype=np.float32)[:, None]
            if fo > 1:
                bed[-fo:] *= np.linspace(1.0, 0.0, fo, dtype=np.float32)[:, None]
            # Duck -10 dB smoothly around the mechanical K10D shutter click so ka-CHUNK punches through
            if trigger_time_s is not None:
                t_arr = np.arange(n_total, dtype=np.float32) / float(sr)
                duck_gain = 10.0 ** (-10.0 / 20.0)
                env = np.ones(n_total, dtype=np.float32)
                t0, t1, t2, t3 = trigger_time_s - 0.14, trigger_time_s - 0.03, trigger_time_s + 0.38, trigger_time_s + 0.72
                m_down = (t_arr >= t0) & (t_arr < t1)
                m_hold = (t_arr >= t1) & (t_arr <= t2)
                m_up   = (t_arr > t2) & (t_arr <= t3)
                env[m_down] = 1.0 - (1.0 - duck_gain) * ((t_arr[m_down] - t0) / max(1e-4, t1 - t0))
                env[m_hold] = duck_gain
                env[m_up]   = duck_gain + (1.0 - duck_gain) * ((t_arr[m_up] - t2) / max(1e-4, t3 - t2))
                bed *= env[:, None]
            mix += bed

    # 2) Real recorded K10D shutter (auto-aligned to onset transient) or fallback synth shutter
    if trigger_time_s is not None:
        trig_i = max(0, min(n_total - 1, int(round(trigger_time_s * sr))))
        if shutter_src and os.path.exists(shutter_src):
            sh = _decode_audio_stereo_f32(shutter_src, sr=sr)
            if len(sh) > 0:
                env_sh = np.max(np.abs(sh), axis=1)
                peak = float(np.max(env_sh)) + 1e-6
                hits = np.where(env_sh >= 0.08 * peak)[0]
                onset = int(hits[0]) if len(hits) > 0 else 0
                pre = min(onset, int(0.006 * sr))  # 6 ms crisp pre-roll
                clip = sh[onset - pre : min(len(sh), onset + int(0.68 * sr))].copy()
                # Normalize to -1.5 dBFS (0.84) with gentle 25 ms tail fade
                clip *= 0.84 / (float(np.max(np.abs(clip))) + 1e-6)
                tf = min(int(0.025 * sr), len(clip) // 4)
                if tf > 1:
                    clip[-tf:] *= np.linspace(1.0, 0.0, tf, dtype=np.float32)[:, None]
                end_i = min(n_total, trig_i + len(clip))
                mix[trig_i:end_i] += clip[: end_i - trig_i]
        else:
            # Synthesize mono K10D shutter into temp wav & overlay cleanly
            syn_p = wav_path + ".syn.wav"
            synthesize_slr_shutter_wav(syn_p, total_dur_s, trigger_time_s, sr=sr)
            syn = _decode_audio_stereo_f32(syn_p, sr=sr)
            n_c = min(n_total, len(syn))
            mix[:n_c] += syn[:n_c]
            try:
                os.remove(syn_p)
            except OSError:
                pass

    # Soft limiter & write 16-bit stereo WAV
    mix = np.tanh(mix * 1.05) / 1.05
    pcm = np.clip(np.rint(mix * 32767.0), -32768, 32767).astype("<i2").tobytes()
    with wave.open(wav_path, "wb") as wf:
        wf.setnchannels(2)
        wf.setsampwidth(2)
        wf.setframerate(sr)
        wf.writeframes(pcm)


def render_capture_lcd_frame(base_home_lcd: Image.Image, stage: int) -> Image.Image:
    """Render an authentic PentH4X 640x480 LCD shutter-blackout / hardware-develop progress frame.

    stage 0: Mirror-up shutter blackout flash (crisp dark viewfinder blackout)
    stage 1: Applying Film Recipe: Velvia 50 (Milbeaut M-4 HW B2Y + CCM) — 55%
    stage 2: Encoding 10.2 MP JPEG + Writing 12-bit DNG -> SD Card — 100%
    """
    if stage == 0:
        # Crisp SLR mirror-up blackout with subtle optical frame
        im = Image.blend(base_home_lcd.convert("RGB"), Image.new("RGB", (LCD_W, LCD_H), (4, 6, 10)), 0.88)
        d = ImageDraw.Draw(im)
        d.rectangle([18, 18, LCD_W - 19, LCD_H - 19], outline=(245, 183, 49), width=2)
        d.rounded_rectangle([196, 206, 444, 274], radius=8, fill=(10, 14, 22), outline=(245, 183, 49), width=2)
        d.text((228, 228), "SHUTTER  1/125s", font=F_LCD_TITLE, fill=(245, 183, 49))
        return im

    im = Image.blend(base_home_lcd.convert("RGB"), Image.new("RGB", (LCD_W, LCD_H), (8, 11, 17)), 0.72)
    d = ImageDraw.Draw(im)
    bx0, by0, bx1, by1 = 64, 152, 576, 332
    d.rounded_rectangle([bx0, by0, bx1, by1], radius=10, fill=(13, 18, 28), outline=(245, 183, 49), width=2)
    # Glowing red SD card activity LED top-right of modal
    d.ellipse([bx1 - 34, by0 + 18, bx1 - 18, by0 + 34], fill=(235, 58, 58), outline=(255, 170, 170), width=1)
    d.text((bx1 - 92, by0 + 18), "SD BUSY", font=F_LCD_SMALL, fill=(255, 120, 120))

    if stage == 1:
        d.text((bx0 + 22, by0 + 18), "CAPTURING 10.2 MP (3872x2592)", font=F_LCD_TITLE, fill=(255, 255, 255))
        d.text((bx0 + 22, by0 + 54), "Applying Film Recipe:  Velvia 50", font=F_LCD_BODY, fill=(196, 138, 255))
        d.text((bx0 + 22, by0 + 80), "Milbeaut M-4 HW B2Y  ->  3x3 CCM + Tone LUT", font=F_LCD_SMALL, fill=(116, 212, 255))
        pct = 0.56
        foot = "12-bit Bayer RAW captured  ·  Developing Velvia 50..."
    else:
        d.text((bx0 + 22, by0 + 18), "SAVING RAW+JPEG (3872x2592)", font=F_LCD_TITLE, fill=(255, 255, 255))
        d.text((bx0 + 22, by0 + 54), "Film Recipe Applied:   Velvia 50", font=F_LCD_BODY, fill=(96, 232, 146))
        d.text((bx0 + 22, by0 + 80), "HW JPEG Encode  ->  C:\\DCIM\\100PENTX\\IMGP0001", font=F_LCD_SMALL, fill=(116, 212, 255))
        pct = 0.96
        foot = "Writing 12-bit .DNG + EXIF 2.21 .JPG -> Instant Review"

    # Progress bar
    px0, py0, px1, py1 = bx0 + 22, by0 + 114, bx1 - 22, by0 + 134
    d.rounded_rectangle([px0, py0, px1, py1], radius=5, fill=(24, 32, 46), outline=(66, 82, 110), width=1)
    fill_w = max(12, int((px1 - px0 - 4) * pct))
    d.rounded_rectangle([px0 + 2, py0 + 2, px0 + 2 + fill_w, py1 - 2], radius=4, fill=(245, 183, 49))
    d.text((bx0 + 22, by0 + 148), foot, font=F_LCD_SMALL, fill=(195, 210, 232))
    return im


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
    ap.add_argument("--pace-scale", type=float, default=1.35, help="Scale factor for input/menu/hold pacing (default: 1.35 = ~35%% slower)")
    ap.add_argument("--hold-scale", type=float, default=1.15, help="Extra hang-time scale for hero holds >= 0.65s (default: 1.15)")
    ap.add_argument("--shutter-wav", default="", help="Optional real recorded K10D shutter audio (.wav/.m4a/.mp3) to replace synth shutter")
    ap.add_argument("--music", default="", help="Optional soundtrack audio (.wav/.mp3/.m4a/.ogg/.flac); loops, fades, and ducks for shutter")
    ap.add_argument("--music-db", type=float, default=-14.0, help="Soundtrack bed level in dBFS relative to full scale (default: -14.0)")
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
            FRN_LENS="none",
            FRN_JIT="1",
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
                time.sleep(0.05 if saw_splash else 0.06)

            last_b = None
            for p in boot_snaps:
                b = Image.open(p).crop((0, 0, LCD_W, LCD_H)).tobytes()
                if b != last_b:
                    uniq_boot.append(p)
                    last_b = b
            print(f"Captured {len(uniq_boot)} unique cold-boot splash frames", flush=True)
            if uniq_boot:
                # Keep the final fully drawn splash frame (zero torn partial-render frames)
                timeline.append((
                    uniq_boot[-1], 1.65,
                    "Cold Boot\nSplash",
                    "LVGL 9 + Lua 5.4 on FR60",
                    [],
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

            def step_many(ev_code, n, step_dur, chapter, subtitle, key_pill,
                          hold_last=None, wait_s=0.04):
                """Fire ev_code 1 press at a time, snapping EVERY intermediate menu/dial state."""
                for k in range(n):
                    run_lua(ev_code, wait_s=wait_s)
                    d = hold_last if (hold_last is not None and k == n - 1) else step_dur
                    shot(d, chapter, subtitle, [], key_pill, wait_s=0.02)

            # --- SCENE 2: Main Shooting HUD + Live M42 Aperture & Matte-Screen EV Comp ---
            shot(1.5, "Shooting\nStatus HUD", "High-Contrast 2.5\" TFT UI", [], "HOME SCREEN")

            for ev_code, label, d in [
                ("on_input({rear_dial=1})",  "REAR DIAL  F2.0", 0.35),
                ("on_input({rear_dial=1})",  "REAR DIAL  F2.8", 0.35),
                ("on_input({rear_dial=1})",  "REAR DIAL  F4.0", 0.45),
                ("on_input({rear_dial=-1})", "REAR DIAL  F2.8", 0.25),
                ("on_input({rear_dial=-1})", "REAR DIAL  F2.0", 0.25),
                ("on_input({rear_dial=-1})", "REAR DIAL  F1.4", 0.45),
            ]:
                run_lua(ev_code, wait_s=0.06)
                shot(d, "Live M42\nAperture Dial", "Matte-Screen Exposure Fix", [], label, wait_s=0.02)

            # Toggle File Format 1 press at a time: JPEG -> RAW -> RAW+JPEG!
            run_lua("on_input({raw=true})", wait_s=0.06)
            shot(0.32, "Instant Format\nToggle", "Dedicated Physical RAW Key", [], "RAW -> DNG", wait_s=0.02)
            run_lua("on_input({raw=true})", wait_s=0.06)
            shot(0.65, "Instant Format\nToggle", "Dedicated Physical RAW Key", [], "RAW -> RAW+JPEG", wait_s=0.02)

            # --- SCENE 3: 8-Card Fn Quick Menu Compass (1 card at a time!) ---
            run_lua("on_input({fn=true})", wait_s=0.08)
            shot(1.25, "8-Card Fn\nQuick Compass", "Classic K10D + 4 Corner Tools", [], "Fn BUTTON", wait_s=0.02)

            for ev_lua, pill, d in [
                ("on_input({up=true})",    "UP  Drive Mode",   0.26),
                ("on_input({right=true})", "U+R  Film Stocks", 0.45),
                ("on_input({down=true})",  "RIGHT  ISO Speed", 0.22),
                ("on_input({down=true})",  "DOWN  Flash Mode", 0.22),
                ("on_input({right=true})", "D+R  Phase AF",    0.55),
                ("on_input({left=true})",  "DOWN  Flash Mode", 0.16),
                ("on_input({left=true})",  "D+L  Crop / Desq", 0.55),
            ]:
                run_lua(ev_lua, wait_s=0.05)
                shot(d, "8-Card Fn\nQuick Compass", "Chords or 2-Step D-Pad", [], pill, wait_s=0.02)

            # --- SCENE 4: Crop & Anamorphic Desqueeze Picker (OK directly from highlighted D+L card!) ---
            run_lua("on_input({ok=true})", wait_s=0.08)
            shot(0.80, "Crop & Anamorphic\nDesqueeze", "Fn -> D+L Framing Picker", [], "OK -> Crop / Desq", wait_s=0.02)
            for ev_lua, pill, d in [
                ("on_input({down=true})",  "4:3 Classic",       0.22),
                ("on_input({down=true})",  "4:5 Portrait",      0.22),
                ("on_input({down=true})",  "1:1 Square",        0.48),
                ("on_input({down=true})",  "16:9 Cinema",       0.24),
                ("on_input({down=true})",  "65:24 XPan",        0.52),
                ("on_input({right=true})", "2.00x Anamorphic",  1.05),
                ("on_input({green=true})", "GREEN -> 3:2 Full", 0.55),
            ]:
                run_lua(ev_lua, wait_s=0.05)
                shot(d, "Crop & Anamorphic\nDesqueeze", "Zero-Scroll 1-Screen Picker", [], pill, wait_s=0.02)
            run_lua("on_input({menu=true})", wait_s=0.06)  # back to Fn

            # --- SCENE 5: M42 Lens Picker (highlight U+L card first, then open!) ---
            run_lua("on_input({up=true})", wait_s=0.06)
            shot(0.28, "8-Card Fn\nQuick Compass", "Navigate to U+L Lens Card", [], "UP -> Left/Lens", wait_s=0.02)
            run_lua("on_input({up=true, left=true})", wait_s=0.08)
            shot(0.85, "M42 Vintage\nLens Picker", "Fn -> U+L Instant Access", [], "Fn + U+L  (Lens)", wait_s=0.02)
            step_many("on_input({down=true})", 3, 0.26, "M42 Vintage\nLens Picker", "Browse Vintage Glass", "D-PAD  DOWN", hold_last=0.45)
            step_many("on_input({up=true})", 3, 0.18, "M42 Vintage\nLens Picker", "Browse Vintage Glass", "D-PAD  UP", hold_last=0.30)
            run_lua("on_input({menu=true})", wait_s=0.06)  # back to Fn

            # --- SCENE 5b: Unlocked Extended ISO 50 - 12,800 Picker (Fn -> RIGHT -> OK) ---
            # Returning from M42 leaves fn_sel='ul'; down->left, right->right (ISO Speed)!
            run_lua("on_input({down=true}); on_input({right=true})", wait_s=0.06)
            shot(0.32, "8-Card Fn\nQuick Compass", "Navigate to RIGHT: ISO Speed", [], "RIGHT -> ISO Speed", wait_s=0.02)
            run_lua("on_input({ok=true})", wait_s=0.08)
            shot(0.70, "Unlocked Extended\nISO 50 - 12,800", "5x2 ISO Grid + Auto Range up to 100-6400", [], "OK -> EXT ISO PICKER", wait_s=0.02)
            run_lua("on_input({down=true}); on_input({down=true}); on_input({down=true})", wait_s=0.06)
            shot(0.75, "Unlocked Extended\nISO 50 - 12,800", "Auto ISO Expanded to 100-6400", [], "AUTO ISO: 100-6400", wait_s=0.02)
            run_lua("on_input({right=true})", wait_s=0.06)
            shot(0.75, "Unlocked Extended\nISO 50 - 12,800", "Unlocked ISO 50 Pull (-1 EV Daylight)", [], "EXT ISO 50", wait_s=0.02)
            run_lua("for i=1,5 do on_input({right=true}) end", wait_s=0.06)
            shot(0.45, "Unlocked Extended\nISO 50 - 12,800", "Stock 2006 K10D Ceiling (ISO 1600)", [], "STOCK MAX: 1600", wait_s=0.02)
            for pill, d in [("EXT ISO 3200 + HW NR", 0.70), ("EXT ISO 6400 + HW NR", 0.75), ("EXT ISO 12800 + HW NR", 1.15)]:
                run_lua("on_input({right=true})", wait_s=0.06)
                shot(d, "Unlocked Extended\nISO 50 - 12,800", "Shoot 3 stops past stock ISO 1600 with hardware DCT denoising", [], pill, wait_s=0.02)
            run_lua("on_input({menu=true})", wait_s=0.06)  # back to Fn

            # --- SCENE 6: 3-Column Hierarchical Film Stock Picker (every single step visible!) ---
            run_lua("on_input({up=true, right=true})", wait_s=0.08)
            shot(0.75, "3-Column Film\nStock Picker", "Type -> Family -> Stock/ISO", [], "Fn + U+R  (Film)", wait_s=0.02)
            picker_steps = [
                ("on_input({down=true})",       "TYPE: SD .K10",       0.20),
                ("on_input({down=true})",       "TYPE: Color Neg",     0.38),
                ("on_input({right=true})",      "FAMILY: Portra (8)",  0.42),
                ("on_input({right=true})",      "STOCK: Portra 160",   0.22),
                ("on_input({down=true})",       "STOCK: Portra 160NC", 0.20),
                ("on_input({down=true})",       "STOCK: Portra 160VC", 0.20),
                ("on_input({down=true})",       "STOCK: Portra 400",   0.90),
                ("on_input({front_dial=1})",    "FRONT DIAL -> Slide", 0.48),
                ("on_input({down=true})",       "STOCK: Velvia 50",    0.90),
                ("on_input({front_dial=1})",    "FRONT DIAL -> B&W",   0.30),
                ("on_input({front_dial=1})",    "FRONT DIAL -> Core",  0.30),
                ("on_input({right=true})",      "Core: Built-In",      0.20),
                ("on_input({down=true})",       "Core: Portrait",      0.16),
                ("on_input({down=true})",       "Core: Landscape",     0.16),
                ("on_input({down=true})",       "Core: Reversal",      0.16),
                ("on_input({down=true})",       "Core: Monochrome",    0.16),
                ("on_input({down=true})",       "Core: Velvia 50",     0.42),
                ("on_input({ok=true})",         "OK -> Apply Velvia",  0.65),
            ]
            for ev_lua, pill, dur in picker_steps:
                run_lua(ev_lua, wait_s=0.05)
                shot(dur, "3-Column Film\nStock Picker", "Type -> Family -> Stock/ISO", [], pill, wait_s=0.02)

            # --- SCENE 7: Live Hardware Shutter Capture & Instant Review (full 10M 3872x2592!) ---
            print(f"Firing live 10.2 MP shutter capture ({os.path.basename(args.dng)})...", flush=True)
            run_lua("cam.setting_set(0x52, 0)")
            t_cap = time.monotonic()
            cap_out = run_lua("on_input({shutter_full=true}); print('CAP_DONE', ui_screen_state())", wait_s=0.35)
            print(f"Capture done in {time.monotonic() - t_cap:.1f}s -> {cap_out}", flush=True)
            shot(2.0, "Live 10.2 MP\nHardware Capture", f"Real Silicon RAW ({os.path.basename(args.dng)})", [], "SHUTTER RELEASE")

            # --- SCENE 8: Instant Review / Playback -> Enter Film Lab ---
            st_cap = run_lua("print(ui_screen_state())")
            if not st_cap.startswith("photo"):
                run_lua("on_input({disp=true})", wait_s=0.25)
            shot(0.75, "Playback &\nPhoto Review", "Full-Frame Layer A Viewer", [], "PLAYBACK  (Fn: Lab)")

            run_lua("on_input({fn=true})", wait_s=0.14)
            shot(0.70, "Playback\nAction Palette", "Fn -> Film Lab / Filter / Grid", [], "Fn -> PLAYBACK PALETTE")

            lab_st = run_lua("on_input({ok=true}); print('LAB_ENTER', ui_screen_state())", wait_s=0.35)
            print("Film Lab enter:", lab_st, flush=True)
            assert "raw_dev" in lab_st, f"Expected raw_dev, got: {lab_st}"
            shot(1.4, "On-Camera\nFilm Lab", "Hardware-Accelerated Darktable", [], "FILM LAB (RAW)")

            # --- SCENE 9: Darktable 10-Module Rack -> Fuji Velvia 50 + Haze + Filmic + Color Balance RGB ---
            pk_st = run_lua("on_input({ok=true}); print('PK1', ui_screen_state())", wait_s=0.08)
            assert "lut" in pk_st, f"Expected lut from Row 1 OK, got: {pk_st}"
            shot(0.65, "Film Lab\nRecipe Picker", "Same 3-Col Picker In-Lab", [], "MOD 1 OK -> Picker", wait_s=0.02)

            for ev_lua, pill, d in [
                ("on_input({front_dial=-1})", "FRONT DIAL -> B&W",    0.26),
                ("on_input({front_dial=-1})", "FRONT DIAL -> Slide",  0.32),
                ("on_input({right=true})",    "FAMILY: Fuji Velvia",  0.30),
                ("on_input({right=true})",    "STOCK: Velvia 100",    0.26),
                ("on_input({down=true})",     "OK -> Fuji Velvia 50", 0.58),
            ]:
                run_lua(ev_lua, wait_s=0.05)
                shot(d, "Film Lab\nRecipe Picker", "Slide -> Velvia -> 50", [], pill, wait_s=0.02)
            v_st = run_lua("on_input({ok=true}); print('VELVIA', ui_screen_state())", wait_s=0.25)
            print("Velvia state:", v_st, flush=True)
            assert "raw_dev" in v_st and "Fuji Velvia 50" in v_st, f"Expected Fuji Velvia 50, got: {v_st}"
            shot(0.70, "Saturated\nFuji Velvia 50", "10-Module Rack + Velvia 50 KAN", [], "VELVIA 50 APPLIED", wait_s=0.02)

            # Walk Rack Row 1 -> Row 3 (Haze Removal), open focused Split View module card!
            step_many("on_input({down=true})", 2, 0.22, "Darktable\nModule Rack", "Mod 3: Haze Removal", "D-PAD  DOWN", hold_last=0.35)
            run_lua("on_input({ok=true}); on_tick(); on_tick()", wait_s=0.20)
            shot(1.20, "Haze Removal\nSplit Focus", "OK Auto-Enables + Opens Split View", [], "OK -> HAZE SPLIT", wait_s=0.02)
            run_lua("on_input({menu=true})", wait_s=0.10)  # Back to Module Rack (Mod 3)
            shot(0.35, "Darktable\nModule Rack", "Haze Removal Active", [], "MENU -> RACK", wait_s=0.02)

            # Walk Rack Mod 3 -> Mod 5 (Filmic Tone), open card -> Contrast +4 -> close!
            step_many("on_input({down=true})", 2, 0.22, "Darktable\nModule Rack", "Mod 5: Filmic Tone", "D-PAD  DOWN", hold_last=0.35)
            run_lua("on_input({ok=true}); on_tick(); on_tick()", wait_s=0.18)
            shot(0.55, "Filmic Tone\nModule", "Focused Split View Controls", [], "OK -> FILMIC TONE", wait_s=0.02)
            run_lua("on_input({right=true}); on_input({right=true}); on_tick(); on_tick()", wait_s=0.16)
            shot(0.45, "Filmic Tone\nModule", "Filmic Contrast +4", [], "CONTRAST  +4", wait_s=0.02)
            run_lua("on_input({menu=true})", wait_s=0.10)

            # Walk Rack Mod 5 -> Mod 6 (Color Balance RGB), open card -> Basic Colorful (+15/+15/+8)!
            run_lua("on_input({down=true})", wait_s=0.06)
            shot(0.35, "Darktable\nModule Rack", "Mod 6: Color Balance RGB", [], "D-PAD  DOWN", wait_s=0.02)
            run_lua("on_input({ok=true}); on_tick(); on_tick()", wait_s=0.20)
            shot(1.35, "Color Balance RGB\nBasic Colorful", "Auto +15% Vib/Sat, +8% Bril", [], "OK -> COLOR BALANCE", wait_s=0.02)
            run_lua("on_input({menu=true})", wait_s=0.10)
            shot(1.20, "Saturated\nFuji Velvia 50", "Velvia 50 + Haze + Filmic + CBRGB", [], "MODULES ACTIVE", wait_s=0.02)

            # --- SCENE 10: Pixel-Perfect Split View + Smooth Front-Dial Wipe on Saturated Velvia 50! ---
            run_lua("on_input({info=true})", wait_s=0.08)
            run_lua("on_input({raw=true})", wait_s=0.22)
            shot(1.45, "Hardware B2Y\nBefore | After", "Natural RAW vs. Velvia 50", [], "RAW -> SPLIT VIEW", wait_s=0.02)

            for _ in range(6):
                run_lua("on_input({front_dial=-1})", wait_s=0.03)
                shot(0.08, "Hardware B2Y\nSplit Wipe", "Velvia 50 Front-Dial Glide", [], "FRONT DIAL  <<<", wait_s=0.02)
            for _ in range(12):
                run_lua("on_input({front_dial=1})", wait_s=0.03)
                shot(0.08, "Hardware B2Y\nSplit Wipe", "Velvia 50 Front-Dial Glide", [], "FRONT DIAL  >>>", wait_s=0.02)
            for _ in range(6):
                run_lua("on_input({front_dial=-1})", wait_s=0.03)
                shot(0.08, "Hardware B2Y\nSplit Wipe", "Center Split Line", [], "FRONT DIAL  <<<", wait_s=0.02)
            shot(1.10, "Hardware B2Y\nBefore | After", "Natural RAW vs. Velvia 50", [], "0.00 px SPLIT", wait_s=0.02)

            # --- SCENE 10b: Crunchy B&W (Kodak Tri-X 400 + Grain + Optical r^2 Vignette via Module Rack!) ---
            run_lua("on_input({info=true})", wait_s=0.08)
            run_lua("on_input({ael=true})", wait_s=0.22)  # Reset modules cleanly (rack stays at Mod 6)
            step_many("on_input({up=true})", 5, 0.16, "On-Camera\nFilm Lab", "Return to Mod 1: Film Recipe", "D-PAD  UP", hold_last=0.30)
            run_lua("on_input({ok=true})", wait_s=0.08)  # Mod 1 OK -> 3-Col Picker
            for ev_lua, pill, d in [
                ("on_input({front_dial=1})", "FRONT DIAL -> B&W", 0.30),
                ("on_input({right=true})",   "FAMILY: Kodak B&W", 0.30),
                ("on_input({right=true})",   "STOCK: Double-X",   0.26),
                ("on_input({down=true})",    "OK -> Tri-X 400",   0.58),
            ]:
                run_lua(ev_lua, wait_s=0.05)
                shot(d, "Film Lab\nRecipe Picker", "B&W -> Kodak -> Tri-X 400", [], pill, wait_s=0.02)
            bw_st = run_lua("on_input({ok=true}); print('TRIX', ui_screen_state())", wait_s=0.25)
            print("Tri-X state:", bw_st, flush=True)
            assert "raw_dev" in bw_st and "Tri-X 400" in bw_st, f"Expected Tri-X 400, got: {bw_st}"
            shot(0.65, "Crunchy Tri-X 400\n+ Film Grain", "Kodak Tri-X 400 (Zero-Flash Split!)", [], "TRI-X 400", wait_s=0.02)

            # Walk Mod 1 -> Mod 5 (Filmic Tone): open card, Contrast +8, Shadows -5, Black Pt +4!
            step_many("on_input({down=true})", 4, 0.18, "Crunchy Tri-X 400\n+ Film Grain", "Mod 5: Filmic Tone", "D-PAD  DOWN", hold_last=0.30)
            run_lua("on_input({ok=true}); on_tick(); on_tick()", wait_s=0.18)
            shot(0.45, "Crunchy Tri-X 400\n+ Film Grain", "Filmic Tone Split Card", [], "OK -> FILMIC", wait_s=0.02)
            run_lua("for i=1,6 do on_input({right=true}) end; on_tick(); on_tick()", wait_s=0.16)
            shot(0.42, "Crunchy Tri-X 400\n+ Film Grain", "Filmic Contrast +8", [], "CONTRAST  +8", wait_s=0.02)
            run_lua("on_input({down=true})", wait_s=0.06)
            run_lua("for i=1,5 do on_input({left=true}) end; on_tick(); on_tick()", wait_s=0.16)
            shot(0.42, "Crunchy Tri-X 400\n+ Film Grain", "Deep Shadows -5", [], "SHADOWS  -5", wait_s=0.02)
            run_lua("on_input({down=true}); on_input({down=true})", wait_s=0.06)
            run_lua("for i=1,4 do on_input({right=true}) end; on_tick(); on_tick()", wait_s=0.16)
            shot(0.45, "Crunchy Tri-X 400\n+ Film Grain", "Punchy Black Point +4", [], "BLACK PT  +4", wait_s=0.02)
            run_lua("on_input({menu=true})", wait_s=0.10)  # Back to Rack (Mod 5)

            # Walk Mod 5 -> Mod 8 (Grain, Vig & Date): open card -> Grain Heavy + Optical r^2 Vignette Medium!
            step_many("on_input({down=true})", 3, 0.18, "Crunchy Tri-X 400\n+ Film Grain", "Mod 8: Grain, Vig & Date", "D-PAD  DOWN", hold_last=0.30)
            run_lua("on_input({ok=true}); on_tick(); on_tick()", wait_s=0.20)
            shot(0.50, "Crunchy Tri-X 400\n+ Film Grain", "Grain: Fine + Vig: Subtle", [], "OK -> GRAIN & VIG", wait_s=0.02)
            for pill in ("GRAIN: Medium", "GRAIN: Heavy"):
                run_lua("on_input({right=true}); on_tick(); on_tick()", wait_s=0.16)
                shot(0.42, "Crunchy Tri-X 400\n+ Film Grain", "Organic Midtone Film Grain", [], pill, wait_s=0.02)
            run_lua("on_input({down=true})", wait_s=0.06)
            run_lua("on_input({right=true}); on_tick(); on_tick()", wait_s=0.16)
            shot(1.30, "Crunchy Tri-X 400\n+ Film Grain", "High-Contrast B&W + Grain + r² Vignette", [], "VIGNETTE: Medium", wait_s=0.02)
            run_lua("on_input({menu=true})", wait_s=0.10)  # Back to Rack (Mod 8)

            # Hide deck to admire full Split View: Color RAW vs. Crunchy Grainy Tri-X 400!
            run_lua("on_input({info=true})", wait_s=0.10)
            shot(1.45, "Color RAW vs.\nCrunchy Tri-X", "Zero-Flash Split Compare", [], "COLOR | CRUNCHY B&W", wait_s=0.02)
            for _ in range(5):
                run_lua("on_input({front_dial=1})", wait_s=0.03)
                shot(0.08, "Color RAW vs.\nCrunchy Tri-X", "Front-Dial Split Wipe", [], "FRONT DIAL  >>>", wait_s=0.02)
            for _ in range(5):
                run_lua("on_input({front_dial=-1})", wait_s=0.03)
                shot(0.08, "Color RAW vs.\nCrunchy Tri-X", "Front-Dial Split Wipe", [], "FRONT DIAL  <<<", wait_s=0.02)
            shot(1.05, "Color RAW vs.\nCrunchy Tri-X", "Zero-Flash Split Compare", [], "TRI-X + GRAIN", wait_s=0.02)

            # --- SCENE 11: 4-Step Rear-Dial HW Zoom (1x -> 2x -> 3x -> 1:1) WITH Split Retained! ---
            for z_lbl, zd in [("REAR DIAL  2x ZOOM", 0.95), ("REAR DIAL  3x ZOOM", 0.95), ("REAR DIAL  1:1 PIXELS", 1.35)]:
                run_lua("on_input({rear_dial=1})", wait_s=0.22)
                shot(zd, "4-Step HW B2Y\nZoom + Split", "Inspect Grain & Stamens 1:1", [], z_lbl, wait_s=0.02)

            run_lua("on_input({right=true})", wait_s=0.16)
            shot(0.40, "1:1 Native\nSensor Pan", "Crisp Grain & Petal Detail", [], "D-PAD  RIGHT", wait_s=0.02)
            run_lua("on_input({down=true})", wait_s=0.16)
            shot(1.05, "1:1 Native\nSensor Pan", "Crisp Grain & Petal Detail", [], "D-PAD PAN (1:1)", wait_s=0.02)
            for _ in range(4):
                run_lua("on_input({front_dial=-1})", wait_s=0.03)
                shot(0.10, "1:1 Native\nSplit Wipe", "Zoomed Before | After", [], "FRONT DIAL (1:1)", wait_s=0.02)

            run_lua("on_input({ok=true})", wait_s=0.18)
            run_lua("on_input({raw=true})", wait_s=0.15)
            run_lua("on_input({info=true})", wait_s=0.10)

            # --- SCENE 12: Mod 9 Crop & Desqueeze -> Move/Resize Frame -> Live Cropped Preview! ---
            run_lua("on_input({down=true})", wait_s=0.06)  # Mod 8 -> Mod 9 (Crop & Desqueeze)
            shot(0.45, "Interactive\nCrop Editor", "Mod 9: Crop & Desqueeze", [], "MOD 9  OK -> CROP", wait_s=0.02)
            run_lua("on_input({ok=true})", wait_s=0.10)  # Open Crop & Desqueeze card (sub_row=2: desq)
            shot(0.40, "Interactive\nCrop Editor", "Crop & Desqueeze Card", [], "DESQUEEZE / CROP", wait_s=0.02)
            run_lua("on_input({down=true})", wait_s=0.06)  # sub_row=3: Crop & Aspect
            shot(0.35, "Interactive\nCrop Editor", "Row 3: Crop & Aspect", [], "OK -> MOVE/RESIZE", wait_s=0.02)
            run_lua("on_input({ok=true})", wait_s=0.10)  # Enter Crop Frame Editor!
            shot(0.55, "Interactive\nCrop Editor", "Move & Resize Crop Frame", [], "CROP FRAME EDITOR", wait_s=0.02)

            for ev_lua, pill, dur in [
                ("on_input({front_dial=-1})", "FRONT: Resize 95%", 0.14),
                ("on_input({front_dial=-1})", "FRONT: Resize 90%", 0.14),
                ("on_input({front_dial=-1})", "FRONT: Resize 85%", 0.14),
                ("on_input({front_dial=-1})", "FRONT: Resize 80%", 0.14),
                ("on_input({front_dial=-1})", "FRONT: Resize 75%", 0.14),
                ("on_input({front_dial=-1})", "FRONT: Resize 70%", 0.35),
                ("on_input({rear_dial=1})",   "REAR: 4:3 Classic", 0.22),
                ("on_input({rear_dial=1})",   "REAR: 4:5 Portrait", 0.22),
                ("on_input({rear_dial=1})",   "REAR: 1:1 Square",  0.30),
                ("on_input({rear_dial=1})",   "REAR: 16:9 Cinema", 0.45),
                ("on_input({right=true})",    "D-PAD: Move Right", 0.18),
                ("on_input({right=true})",    "D-PAD: Move Right", 0.22),
                ("on_input({up=true})",       "D-PAD: Move Up",    0.18),
                ("on_input({up=true})",       "D-PAD: Move Up",    0.22),
                ("on_input({left=true})",     "D-PAD: Move Left",  0.18),
                ("on_input({down=true})",     "D-PAD: Frame Subject", 0.38),
                ("on_input({rear_dial=1})",   "REAR: 65:24 XPan",  0.65),
                ("on_input({ok=true})",       "OK -> Commit Crop", 0.65),
            ]:
                run_lua(ev_lua, wait_s=0.04)
                shot(dur, "Interactive\nCrop Editor", "0-ms Live Framing Guide", [], pill, wait_s=0.02)

            # Exit Crop card -> Showcase Slice #80 Live Cropped Preview (no crop box!) + Clean Fullscreen Finale!
            run_lua("on_input({menu=true})", wait_s=0.22)
            shot(1.45, "Live Cropped\nPreview", "Off Crop Settings -> True Cropped Frame!", [], "MENU -> CROPPED VIEW", wait_s=0.02)
            run_lua("on_input({info=true})", wait_s=0.12)
            shot(2.2, "Pentax K10D\nPentH4X v1.90", "2006 Hardware, Reborn",
                 ["Custom FR60 C + LVGL 9\n+ Lua 5.4 UI",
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

        # --- PASS 2: KAF 50mm Lens + SAFOX VIII Live Phase Scope + Anamorphic Playback & Zoom ---
        print("Starting Pass 2: Live SAFOX VIII Phase Scope (FRN_LENS=50mm) + Anamorphic Playback/Zoom...", flush=True)
        sd2_path = os.path.join(tmp, "sd2.img")
        create_clean_sd(sd2_path, size_mb=64)
        ana_dng = "/home/memorai/k10d-silicon-captures/anamorphic_yashinon_kowa/IMGP8818.DNG"
        has_ana_dng = os.path.exists(ana_dng)
        if has_ana_dng:
            subprocess.run(["mmd", "-i", sd2_path, "::DCIM", "::DCIM/100PENTX"], check=True)
            subprocess.run(["mcopy", "-i", sd2_path, ana_dng, "::DCIM/100PENTX/IMGP8818.DNG"], check=True)
        usb_sock2 = os.path.join(tmp, "usb2.sock")
        qmp_sock2 = os.path.join(tmp, "qmp2.sock")
        env2 = dict(
            os.environ,
            FRN_USB_SOCK=usb_sock2,
            FRN_SD=sd2_path,
            FRN_COMPANION="1",
            FRN_CAP_MODEL="1",
            FRN_LENS="50mm",
            FRN_AF_DEFOCUS="900",
            FRN_JIT="1",
        )
        qemu2 = subprocess.Popen(
            [args.qemu, "-M", "k10d", "-display", "none", "-serial", "null", "-monitor", "none",
             "-qmp", f"unix:{qmp_sock2},server,nowait", "-bios", args.fw],
            env=env2, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE
        )
        try:
            qs2 = None
            for _ in range(150):
                try:
                    qs2 = socket.socket(socket.AF_UNIX)
                    qs2.connect(qmp_sock2)
                    break
                except OSError:
                    qs2 = None
                    time.sleep(0.03)
            if qs2 is None:
                raise RuntimeError("Could not connect to Pass 2 QMP socket")
            qf2 = qs2.makefile("rw")

            def qmp2(cmd):
                qf2.write(json.dumps(cmd) + "\n")
                qf2.flush()
                while True:
                    line = qf2.readline()
                    if not line:
                        raise RuntimeError("Pass 2 QMP EOF")
                    m = json.loads(line)
                    if "return" in m or "error" in m:
                        return m

            qf2.readline()
            qmp2({"execute": "qmp_capabilities"})

            def snap2():
                p = os.path.join(raw_dir, f"snap_{snap_idx[0]:04d}.png")
                snap_idx[0] += 1
                qmp2({"execute": "screendump", "arguments": {"filename": p, "format": "png"}})
                return p

            def key_s2(down):
                qmp2({"execute": "input-send-event", "arguments": {
                    "events": [{"type": "key", "data": {"down": down, "key": {"type": "qcode", "data": "s"}}}]
                }})

            host2 = UsbHost(usb_sock2)
            host2.s.settimeout(120.0)
            host2.recv_msg()
            host2.bus_reset()
            host2.ctrl_in(0x80, 0x06, 0x0100, 0, 18)
            host2.ctrl_out(0x00, 0x05, 7, 0)
            host2.ctrl_out(0x00, 0x09, 1, 0)
            host2.ctrl_out(0x21, 0x22, 0x0003, 0)

            for _ in range(120):
                host2.bulk_out(b"!info\n")
                resp2 = host2.bulk_in_pkt().decode("utf-8", "replace")
                if "ui_stage=running" in resp2:
                    print("Pass 2 USB READY:", resp2.strip(), flush=True)
                    break
                time.sleep(0.2)

            def run_lua2(code, wait_s=0.10):
                host2.bulk_out((code + "\n").encode())
                out = host2.bulk_in_pkt().decode("utf-8", "replace").strip()
                if wait_s > 0:
                    time.sleep(wait_s)
                return out

            def shot2(dur, chapter, subtitle, key_pill, wait_s=0.05):
                if wait_s > 0:
                    time.sleep(wait_s)
                p = snap2()
                timeline.append((p, dur, chapter, subtitle, [], key_pill))
                return p

            # 2A) Live SAFOX VIII Phase-Detection Scope (open Fn compass -> highlight D+R Phase AF -> OK!)
            run_lua2("on_input({fn=true})", wait_s=0.08)
            shot2(0.75, "SAFOX VIII\nPhase Scope", "Press Fn -> Open 8-Card Quick Compass", "Fn BUTTON", wait_s=0.02)
            run_lua2("on_input({down=true}); on_input({right=true})", wait_s=0.08)
            shot2(0.95, "SAFOX VIII\nPhase Scope", "Select D+R Corner: Phase AF Scope", "D+R  Phase AF", wait_s=0.02)
            run_lua2("on_input({ok=true})", wait_s=0.12)

            # Pulse half-press AF in stages so viewers watch real defocused A/B waves converge into green IN FOCUS!
            def pulse_af_and_sample(hold_s):
                key_s2(True)
                time.sleep(hold_s)
                key_s2(False)
                time.sleep(0.22)
                return run_lua2(
                    "on_input({ok=true}); local d=cam.safox_read(1); "
                    "print('PS', d and d.name, d and d.lag_x100, d and d.r_pct)",
                    wait_s=0.06,
                )

            st1 = pulse_af_and_sample(0.65)
            print(f"  Phase Scope (DEFOCUSED): {st1}", flush=True)
            shot2(1.85, "SAFOX VIII\nPhase Scope", "Back-Focus Defocus: Cyan/Amber A/B Phase Split", "HALF-PRESS: DEFOCUSED", wait_s=0.02)

            st2 = pulse_af_and_sample(0.45)
            print(f"  Phase Scope (CONVERGING): {st2}", flush=True)
            shot2(1.00, "SAFOX VIII\nPhase Scope", "Closed-Loop AF Motor Driving Toward Zero Lag", "AF CONVERGING", wait_s=0.02)

            st3 = ""
            for attempt in range(4):
                st3 = pulse_af_and_sample(1.40 if attempt == 0 else 0.85)
                print(f"  Phase Scope (LOCK try {attempt+1}): {st3}", flush=True)
                toks = st3.split()
                try:
                    lag_v = abs(int(toks[-2]))
                    if lag_v <= 15:
                        break
                except Exception:
                    pass
            shot2(2.25, "SAFOX VIII\nPhase Scope", "Phase-Locked Green IN FOCUS (0.00 px, r=100%)", "IN FOCUS LOCKED", wait_s=0.02)

            # Switch to orthogonal cross-type sensor pair P3 Center-V (88px)
            st_p3 = run_lua2("on_input({down=true}); local d=cam.safox_read(2); print('PS3', d and d.name, d and d.lag_x100, d and d.r_pct)", wait_s=0.08)
            print(f"  Phase Scope (P3 Center-V): {st_p3}", flush=True)
            shot2(1.55, "SAFOX VIII\nPhase Scope", "Cross-Type Orthogonal Pair: P3 Center-V (88px)", "PAIR: P3 CENTER-V", wait_s=0.02)

            # 2B) Live Anamorphic EXIF Playback + Full-Screen Zoomed RAW Develop (IMGP8818.DNG Subaru XT!)
            if has_ana_dng:
                run_lua2("on_input({menu=true}); on_input({menu=true})", wait_s=0.10)
                run_lua2("on_input({disp=true})", wait_s=0.40)
                shot2(1.90, "Anamorphic EXIF\nPlayback & Zoom", "Auto 2.00x CinemaScope Playback from Shot EXIF", "PLAYBACK: 2.00x AUTO", wait_s=0.04)
                run_lua2("on_input({fn=true})", wait_s=0.12)
                run_lua2("on_input({ok=true})", wait_s=0.55)
                shot2(1.40, "Anamorphic EXIF\nPlayback & Zoom", "Film Lab Auto-Detects 2.00x Anamorphic from EXIF", "FILM LAB: 2.00x EXIF", wait_s=0.04)
                for zpill, zdur in [
                    ("ZOOM 1.5x (HW DESQ)", 0.90),
                    ("ZOOM 3x (HW DESQ)",   0.90),
                    ("1:1 FULL-SCREEN DESQ", 1.85),
                ]:
                    run_lua2("on_input({rear_dial=1})", wait_s=0.35)
                    shot2(zdur, "Anamorphic EXIF\nPlayback & Zoom", "Full-Screen 640x480 HW B2Y+RESCON Desqueezed Zoom", zpill, wait_s=0.04)

            host2.close()
            qs2.close()
        finally:
            qemu2.terminate()
            try:
                qemu2.communicate(timeout=10)
            except Exception:
                qemu2.kill()
                qemu2.communicate()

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

    if args.pace_scale != 1.0:
        # Scale all interactive input/menu/hold steps (keep <= 0.10s split-wipe glides silky)
        timeline = [
            (sp, dur * args.pace_scale if dur > 0.10 else dur, ch, sub, bul, pill)
            for sp, dur, ch, sub, bul, pill in timeline
        ]
    if args.hold_scale != 1.0:
        timeline = [
            (sp, dur * args.hold_scale if dur >= 0.65 else dur, ch, sub, bul, pill)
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
        ("8-Card Fn Quick Compass", "Fn BUTTON", "03_fn_compass.png", "8-Card Fn Compass"),
        ("M42 Vintage Lens Picker", "Fn + U+L", "04_m42_lens_picker.png", "M42 Lens Picker"),
        ("SAFOX VIII Phase Scope", "DEFOCUSED", "04c_phase_scope_defoc.png", "SAFOX VIII Defocus"),
        ("SAFOX VIII Phase Scope", "IN FOCUS", "04d_phase_scope_lock.png", "SAFOX VIII Focus Lock"),
        ("Unlocked Extended ISO 50 - 12,800", "12800", "04b_ext_iso_12800.png", "ISO 50-12800 Unlocked"),
        ("Crop & Anamorphic Desqueeze", "2.00x", "05_crop_desq_picker.png", "Crop & Desqueeze"),
        ("Anamorphic EXIF Playback & Zoom", "PLAYBACK", "05b_anamorphic_play.png", "Anamorphic 2x Play"),
        ("Anamorphic EXIF Playback & Zoom", "1:1 FULL", "05c_anamorphic_zoom.png", "Anamorphic 1:1 Zoom"),
        ("3-Column Film Stock Picker", "Portra 400", "06_film_picker_3col.png", "3-Col Film Picker"),
        ("Live 10.2 MP Hardware Capture", None, "07_live_capture.png", "Live 10.2 MP Capture"),
        ("On-Camera Film Lab", None, "08_film_lab.png", "Film Lab"),
        ("Saturated Fuji Velvia 50", None, "09_velvia50.png", "Saturated Velvia 50"),
        ("Hardware B2Y Before | After", None, "10_split_velvia.png", "Velvia Split View"),
        ("Crunchy Tri-X 400 + Film Grain", None, "11_trix_grain.png", "Tri-X + Film Grain"),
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

    # Cohesive 5-Act narrative + word-count proportional reading-speed slide durations (~200 WPM + visual scan)
    opening_card = (
        4.8,
        "PENTAX K10D (2006)  ·  PentH4X v1.90 Alpha",
        "Modern Firmware for a 2006 K10D",
        "Custom Lua 5.4 + LVGL 9 UI Driving Milbeaut M-4 Hardware",
    )
    act2_card = (
        4.8,
        "ACT II  ·  FILM STOCKS & CAPTURE",
        "58+ Hardware KAN Film Stocks",
        "3D Film Color on 2006 Resizers · Live 10.2 MP Capture · q~98 JPEG",
    )
    act3_card = (
        4.8,
        "ACT III  ·  ON-CAMERA & BROWSER DARKROOM",
        "Hardware-Accelerated Film Lab",
        "7 Silicon Engines · Split Wipe · 1:1 Loupe · Desktop & Android USB PWA",
    )
    act4_card = (
        4.8,
        "ACT IV  ·  HIGH-ISO HARDWARE & ASTRO",
        "ISO 50 to 12,800 on 2006 CCD Silicon",
        "Hardware DCT NR · Raised Black-Level Offset · Per-Camera Dark Calibration",
    )
    act5_card = (
        4.8,
        "ACT V  ·  LUA, LIVE USB, SAFETY & ROADMAP",
        "Scriptable, Tethered & Reversible",
        "Live Lua 5.4 UI · PC & Android WebUSB · Reversible Bootloader · Path to v2.0",
    )
    closing_card = (
        5.5,
        "PENTAX K10D  ·  PentH4X v1.90 Alpha",
        "2006 Silicon. 2026 Camera.",
        "Running Today on Real K10D Hardware  ·  Live Phase Scope & Clean-Room Beta Next",
    )

    # Clear "What's NEW over stock 2006 K10D" viewer callouts for the lower bar
    new_copy = {
        "Cold Boot Splash": ("NEW: PentH4X Custom Firmware", "Modern Lua + LVGL darkroom UI running natively on 2006 K10D silicon"),
        "Shooting Status HUD": ("NEW: Modern High-Contrast HUD", "Replaces 2006 green-text LCD with live M42 lens, SR & film readout"),
        "Live M42 Aperture Dial": ("NEW: M42 Aperture Dial + EV Fix", "Auto-corrects Pentax matte-screen metering (M1.8 -> M0.0)"),
        "Instant Format Toggle": ("NEW: 1-Press DNG / RAW+JPEG", "Physical RAW key toggles 12-bit Adobe DNG + JPEG on the fly"),
        "8-Card Fn Quick Compass": ("NEW: 8-Card Fn Quick Compass", "Classic 4-way K10D Fn menu + 4 corner tools (Lens, Film, Crop, Phase AF)"),
        "7-Card Fn Quick Compass": ("NEW: 8-Card Fn Quick Compass", "Classic 4-way K10D Fn menu + 4 corner tools (Lens, Film, Crop, Phase AF)"),
        "SAFOX VIII Phase Scope": ("NEW: Live SAFOX VIII Phase Scope", "Real optical A/B line-sensor waveforms & split-prism focus gauge"),
        "Anamorphic EXIF Playback & Zoom": ("NEW: Anamorphic EXIF Playback & HW Zoom", "Auto 2.00x CinemaScope review + full-screen 640x480 zoomed focus check"),
        "Crop & Anamorphic Desqueeze": ("NEW: In-Camera Crop & 20.1 MP Desqueeze", "XPan, 1:1, 4:5, 16:9 + full-res 20.1 MP 2.00x anamorphic export"),
        "M42 Vintage Lens Picker": ("NEW: Vintage M42 Lens Profiles", "Per-lens focal length, SR, EV bias & real EXIF for 1960s glass"),
        "Unlocked Extended ISO 50 - 12,800": ("NEW: Unlocked ISO 50 - 12,800 + HW NR", "Shoot 3 stops past stock ISO 1600 with hardware DCT denoising"),
        "3-Column Film Stock Picker": ("NEW: 58+ Hardware KAN Film Recipes", "Real 3D film looks on 2006 1D-LUT hardware — Type -> Family -> ISO"),
        "Playback & Photo Review": ("NEW: Full-Frame Instant Review", "Hardware JPEG decode + live histogram; press Fn for Film Lab"),
        "Playback Action Palette": ("NEW: Playback -> Film Lab", "Jump straight from any RAW/RAM photo into the on-camera darkroom"),
        "On-Camera Film Lab": ("NEW: Darktable-Style 10-Module Rack", "Non-destructive 12-bit RAW editing on camera — zero computer"),
        "Film Lab Recipe Picker": ("NEW: Live KAN Film Stock Switching", "Same 3-column picker inside Film Lab — instant hardware preview"),
        "Saturated Fuji Velvia 50": ("NEW: Hardware Velvia 50 (KAN)", "Real 3D film color on 2006 1D-LUT silicon — full 640x480 live"),
        "Darktable Module Rack": ("NEW: Darktable-Style 10-Module Rack", "Toggle any module ON/OFF with L/R, or press OK for Split Focus"),
        "Haze Removal Split Focus": ("NEW: On-Camera Haze Removal", "Opening any module auto-enables it & enters live Before | After Split"),
        "Filmic Tone Module": ("NEW: Hardware Filmic Tone Mapping", "Smooth highlight rolloff, shadows & black-point curves in hardware"),
        "Color Balance RGB Basic Colorful": ("NEW: Hardware Color Balance RGB", "1-click Vivid Color Boost (+15% Vib/Sat, +8% Bril) in hardware"),
        "Hardware B2Y Before | After": ("NEW: Instant Hardware Split View", "Compare original RAW vs. KAN Velvia 50 side-by-side at full 640x480"),
        "Hardware B2Y Split Wipe": ("NEW: Front-Dial Split Wipe", "Glide the Before | After split line smoothly across the frame"),
        "Crunchy Tri-X 400 + Film Grain": ("NEW: B&W + Grain + Optical Vignette", "High-contrast Kodak Tri-X 400 + midtone film grain + optical vignette"),
        "Color RAW vs. Crunchy Tri-X": ("NEW: Live Color | B&W Split Compare", "Wipe natural color RAW directly against grainy Kodak Tri-X 400"),
        "4-Step HW B2Y Zoom + Split": ("NEW: 1:1 Native Sensor Zoom + Split", "Rear dial steps 1x -> 2x -> 3x -> 1:1 pixels with Split retained"),
        "1:1 Native Sensor Pan": ("NEW: 1:1 Sensor Pan + Grain Inspect", "Check sharpness, stamens & organic film grain at native 1:1"),
        "1:1 Native Split Wipe": ("NEW: 1:1 Zoomed Split Wipe", "Compare raw color vs. developed B&W grain at 1:1 magnification"),
        "Interactive Crop Editor": ("NEW: Move & Resize Crop Editor", "Instant live guide: Front Dial resizes, Rear Dial cycles 4:5/1:1/16:9/XPan"),
        "Live Cropped Preview": ("NEW: True Cropped Live Preview", "Exiting Crop settings renders the real cropped 65:24 XPan frame"),
        "Pentax K10D PentH4X v1.90": ("Pentax K10D  ·  PentH4X v1.90", "Finished 65:24 XPan Tri-X 400 — developed 100% on 2006 silicon"),
    }

    comparison_min_dur = {
        "D+L  Crop / Desq": 1.2,
        "OK -> Crop / Desq": 1.5,
        "1:1 Square": 0.8,
        "65:24 XPan": 1.0,
        "2.00x Anamorphic": 3.0,
        "HALF-PRESS: DEFOCUSED": 2.8,
        "IN FOCUS LOCKED": 3.2,
        "PAIR: P3 CENTER-V": 2.4,
        "PLAYBACK: 2.00x AUTO": 2.8,
        "1:1 FULL-SCREEN DESQ": 3.0,
        "RAW -> SPLIT VIEW": 4.0,
        "0.00 px SPLIT": 3.5,
        "COLOR | CRUNCHY B&W": 4.0,
        "TRI-X + GRAIN": 3.5,
        "REAR DIAL  1:1 PIXELS": 4.0,
        "D-PAD PAN (1:1)": 3.5,
        "OK -> HAZE SPLIT": 3.2,
        "OK -> COLOR BALANCE": 3.2,
        "EXT ISO 12800 + HW NR": 3.2,
        "MOD 9  OK -> CROP": 1.2,
        "DESQUEEZE / CROP": 1.2,
        "OK -> MOVE/RESIZE": 1.1,
        "CROP FRAME EDITOR": 1.3,
        "REAR: 65:24 XPan": 1.4,
        "OK -> Commit Crop": 1.1,
        "MENU -> CROPPED VIEW": 3.8,
    }

    # Partition cached UI shots into clean thematic buckets for our cohesive 5-Act flow
    ui_act1_main = []      # Cold Boot -> HUD -> Instant Format -> 8-Card Fn Compass -> Crop/Desqueeze
    ui_act1_anam = []      # Live Anamorphic EXIF Playback & Full-Screen Zoomed RAW Develop
    ui_act1_m42_pick = []  # M42 Vintage Lens Picker
    ui_act1_m42_dial = []  # Live M42 Aperture Dial (placed right after M42 Picker -> M42 Metering Curve slide!)
    ui_act1_phase = []     # Live SAFOX VIII Optical Phase-Detection Scope (Fn -> D+R)
    ui_act2_picker = []    # 3-Column Film Stock Picker
    ui_act2_capture = []   # Velvia 50 Armed -> Real K10D Shutter Release -> Instant Review
    ui_act3_filmlab = []   # On-Camera Film Lab -> Split Wipe -> Tri-X + Grain -> 1:1 Zoom -> Interactive Crop/XPan
    ui_act4_iso = []       # Unlocked Extended ISO 50 - 12,800 Picker

    last_shot_png = None
    seen_m42_picker = False
    boot_indices = [i for i, t in enumerate(timeline) if " ".join(t[2].split()) == "Cold Boot Splash"]
    last_boot_idx = boot_indices[-1] if boot_indices else -1
    for ti, (png_path, dur, ch, sub, bul, pill) in enumerate(timeline):
        ch_flat = " ".join(ch.split())
        # Keep only the final fully drawn cold-boot splash frame (zero torn partial-render frames)
        if ch_flat == "Cold Boot Splash" and ti != last_boot_idx:
            last_shot_png = png_path
            continue
        # Drop repetitive D-pad rack walks and stray pre-Act-III playback flash
        if ch_flat in ("Darktable Module Rack", "On-Camera Film Lab") and pill in ("D-PAD  DOWN", "D-PAD  UP", "MENU -> RACK"):
            last_shot_png = png_path
            continue
        if ch_flat in ("Playback & Photo Review", "Playback Action Palette"):
            last_shot_png = png_path
            continue

        # Capture sequence (mechanical K10D shutter release + Instant Review)
        if ch_flat == "Live 10.2 MP Hardware Capture" and "SHUTTER RELEASE" in pill and last_shot_png:
            ui_act2_capture.append(("shot", last_shot_png, 1.15, "NEW: Shoot with\nHardware Film Recipe",
                                    "Home HUD armed: RAW+J 10M + Velvia 50 ready to fire", [], "VELVIA 50 ARMED"))
            ui_act2_capture.append(("cap_anim", last_shot_png, 0, 0.24, "Live 10.2 MP\nShutter Release",
                                    "Real mechanical Pentax K10D mirror + 1/125s shutter", "SHUTTER 1/125s"))
            ui_act2_capture.append(("cap_anim", last_shot_png, 1, 0.95, "Applying Film\nRecipe: Velvia 50",
                                    "In-camera hardware developing 12-bit RAW with Velvia 50", "APPLYING VELVIA 50"))
            ui_act2_capture.append(("cap_anim", last_shot_png, 2, 0.85, "Saving 10.2 MP\nRAW + Velvia JPEG",
                                    "Writing 12-bit DNG + Velvia 50 EXIF JPEG to SD Card", "WRITING SD CARD"))
            ui_act2_capture.append(("shot", png_path, max(dur, 3.5), "NEW: Instant Review\n(Velvia 50 Applied)",
                                    "3872x2592 full-frame hardware Velvia 50 + live histogram", bul, "3872x2592 VELVIA 50"))
            last_shot_png = png_path
            continue

        shot_dur = max(dur, comparison_min_dur.get(pill, 0.0))
        if ch_flat == "1:1 Native Split Wipe" and (ti + 1 >= len(timeline) or " ".join(timeline[ti + 1][2].split()) != ch_flat):
            shot_dur = max(shot_dur, 2.5)
        disp_ch, disp_sub = new_copy.get(ch_flat, (ch, sub))
        disp_pill = pill
        if disp_pill == "0.00 px SPLIT":
            disp_pill = "CENTER SPLIT"
        elif disp_pill == "COLOR | CRUNCHY B&W":
            disp_pill = "COLOR | TRI-X B&W"
        shot_ent = ("shot", png_path, shot_dur, disp_ch, disp_sub, bul, disp_pill)
        last_shot_png = png_path

        if ch_flat == "Live M42 Aperture Dial":
            ui_act1_m42_dial.append(shot_ent)
        elif ch_flat == "SAFOX VIII Phase Scope":
            ui_act1_phase.append(shot_ent)
        elif ch_flat == "Anamorphic EXIF Playback & Zoom":
            ui_act1_anam.append(shot_ent)
        elif ch_flat == "M42 Vintage Lens Picker":
            seen_m42_picker = True
            ui_act1_m42_pick.append(shot_ent)
        elif ch_flat in ("Cold Boot Splash", "Shooting Status HUD", "Instant Format Toggle",
                         "Crop & Anamorphic Desqueeze"):
            ui_act1_main.append(shot_ent)
        elif ch_flat in ("7-Card Fn Quick Compass", "8-Card Fn Quick Compass"):
            # Keep Fn Compass before M42 Picker; skip the 0.4s trailing return-to-Fn frame that used to lead into ISO
            if not seen_m42_picker:
                if pill == "UP -> Left/Lens":
                    ui_act1_m42_pick.append(shot_ent)
                else:
                    ui_act1_main.append(shot_ent)
        elif ch_flat == "3-Column Film Stock Picker":
            ui_act2_picker.append(shot_ent)
        elif ch_flat == "Unlocked Extended ISO 50 - 12,800":
            ui_act4_iso.append(shot_ent)
        else:
            ui_act3_filmlab.append(shot_ent)

    # Assemble clean 5-Act storyboard
    entries = []
    # ACT I: Modern UI, Anamorphic CinemaScope, Vintage Glass & Live SAFOX VIII Phase Scope
    entries.append(("card", *opening_card))
    entries.extend(ui_act1_main)
    entries.extend(ui_act1_anam)
    if os.path.exists("/home/memorai/k10d-writeup/sizzle/anamorphic_kowa_preview.png"):
        entries.append(("tech", "anamorphic_kowa", 15.0))
    entries.extend(ui_act1_m42_pick)
    entries.extend(ui_act1_m42_dial)
    entries.append(("tech", "m42", 14.0))
    entries.extend(ui_act1_phase)

    # ACT II: 55+ Hardware KAN Film Stocks, Live 10.2 MP Capture & q~98 4:2:2 JPEG
    entries.append(("card", *act2_card))
    entries.extend(ui_act2_picker)
    entries.append(("tech", "film_grid", 16.0))
    entries.append(("tech", "stock_1d_luts", 12.0))
    entries.append(("tech", "kan_how", 16.0))
    entries.append(("tech", "kan", 11.0))
    kan_anim_mp4 = "/home/memorai/k10d-writeup/sizzle/kan_aerochrome_barrage.mp4"
    if os.path.exists(kan_anim_mp4):
        entries.append(("video", kan_anim_mp4, 27.8))
    else:
        entries.append(("tech", "kan_extreme", 11.0))
    entries.extend(ui_act2_capture)
    entries.append(("tech", "jpeg_q98", 15.0))

    # ACT III: On-Camera 10-Module Film Lab + Interactive Crop/XPan -> Highlight Recovery -> 7 HW Engines -> Browser/Android WASM Film Lab
    entries.append(("card", *act3_card))
    entries.extend(ui_act3_filmlab)
    entries.append(("tech", "highlight_rec", 16.0))
    entries.append(("tech", "hw_accel", 16.5))
    entries.append(("tech", "wasm_filmlab", 18.5))

    # ACT IV: Breaking ISO 1600 — High-ISO Hardware DCT NR, Neutral Pedestal & Silent Astro Cal
    entries.append(("card", *act4_card))
    entries.extend(ui_act4_iso)
    entries.append(("tech", "dct_how", 20.0))
    entries.append(("tech", "pedestal", 17.5))
    entries.append(("tech", "pedestal_chart", 20.0))
    entries.append(("tech", "iso12800", 12.0))
    entries.append(("tech", "astro_cal", 18.5))
    entries.append(("tech", "astro_kdc2", 16.5))

    # ACT V: Scriptable Lua 5.4 UI (+ live QEMU hot-patch demo), Live USB 2.0, Bootloader Safety & Roadmap
    entries.append(("card", *act5_card))
    entries.append(("tech", "lua_hotpatch", 19.5))
    hp_base = "/home/memorai/k10d-writeup/sizzle"
    hp_seq = [
        ("hotpatch_01_default.png", 2.0, "Live Lua Layout Switch",
         "Default PentH4X Home Screen (running live in QEMU-FRN)", "DEFAULT HUD"),
        ("hotpatch_02_astro_red.png", 3.0, "Live Layout: C:\\ASTRO.LUA",
         "cam.run_sd_script('C:\\ASTRO.LUA') — red night-vision layout", "C:\\ASTRO.LUA"),
        ("hotpatch_03_street_daylight.png", 3.0, "Live Layout: C:\\STREET.LUA",
         "cam.run_sd_script('C:\\STREET.LUA') — high-contrast daylight layout", "C:\\STREET.LUA"),
        ("hotpatch_04_restored.png", 1.8, "Instant Restore (No Reflash)",
         "ui.clear(); on_tick() — back to the default PentH4X Home Screen", "DEFAULT RESTORED"),
    ]
    for fn, hdur, hch, hsub, hpill in hp_seq:
        hp = os.path.join(hp_base, fn)
        if os.path.exists(hp):
            entries.append(("shot", hp, hdur, hch, hsub, [], hpill))
    entries.append(("tech", "usb", 17.5))
    entries.append(("tech", "bootloader", 17.5))
    entries.append(("tech", "roadmap", 21.0))
    entries.append(("card", *closing_card))

    def ent_dur(e):
        if e[0] == "card": return e[1]
        if e[0] == "tech": return e[2]
        if e[0] == "video": return e[2]
        if e[0] == "cap_anim": return e[3]
        return e[2]

    total_hd_dur = sum(ent_dur(e) for e in entries)
    elapsed = 0.0
    hd_elapsed = 0.0
    lcd_elapsed = 0.0
    shutter_hd_t = None
    shutter_lcd_t = None
    hd_p = lcd_p = ""
    card_idx = 0
    shot_idx = 0
    vid_idx = 0
    xfade_idx = 0
    prev_im = None
    prev_was_card = False
    FADE_BG = Image.new("RGB", (1280, 1080), (10, 13, 19))
    FADE_BLACK = Image.new("RGB", (1280, 1080), (0, 0, 0))
    FADE_OUT_STEPS = 14
    FADE_IN_STEPS = 16
    FADE_STEP_DUR = 1.0 / float(args.fps)

    def emit_fade(fh_out, im_from: Image.Image, im_to: Image.Image, steps: int):
        nonlocal xfade_idx, hd_elapsed
        for k in range(1, steps + 1):
            t = k / float(steps + 1)
            alpha = t * t * (3.0 - 2.0 * t)  # smooth cubic ease-in-out
            xp = os.path.join(hd_dir, f"x_{xfade_idx:04d}.png")
            Image.blend(im_from, im_to, alpha).save(xp)
            fh_out.write(f"file '{xp}'\nduration {FADE_STEP_DUR:.4f}\n")
            xfade_idx += 1
            hd_elapsed += FADE_STEP_DUR

    with open(hd_list, "w") as fh, open(lcd_list, "w") as fl:
        for ent in entries:
            if ent[0] == "card":
                _, cdur, eye, ctitle, csub = ent
                prog = (elapsed + cdur * 0.5) / total_hd_dur
                hd_im = render_interstitial_card(eye, ctitle, csub, prog, (1280, 1080))
                if prev_im is None:
                    # Opening title card: smooth fade IN from pure black
                    emit_fade(fh, FADE_BLACK, hd_im, 15)
                else:
                    # Dip smoothly out from previous shot to dark studio slate, then fade card IN
                    emit_fade(fh, prev_im, FADE_BG, FADE_OUT_STEPS)
                    emit_fade(fh, FADE_BG, hd_im, FADE_IN_STEPS)
                hd_p = os.path.join(hd_dir, f"c_{card_idx:04d}.png")
                hd_im.save(hd_p)
                fh.write(f"file '{hd_p}'\nduration {cdur:.4f}\n")
                prev_im = hd_im
                prev_was_card = True
                card_idx += 1
                elapsed += cdur
                hd_elapsed += cdur
            elif ent[0] == "tech":
                _, kind, cdur = ent
                prog = (elapsed + cdur * 0.5) / total_hd_dur
                if kind == "m42":
                    hd_im = render_m42_metering_card(prog, (1280, 1080))
                elif kind == "anamorphic_kowa":
                    hd_im = render_anamorphic_kowa_card(prog, (1280, 1080))
                elif kind == "dct_how":
                    hd_im = render_dct_how_card(prog, (1280, 1080))
                elif kind == "pedestal_chart":
                    hd_im = render_pedestal_chart_card(prog, (1280, 1080))
                elif kind == "pedestal":
                    hd_im = render_pedestal_3col_card(prog, (1280, 1080))
                elif kind == "iso12800":
                    hd_im = render_iso12800_card(prog, (1280, 1080))
                elif kind == "astro_cal":
                    hd_im = render_astro_cal_card(prog, (1280, 1080))
                elif kind == "astro_kdc2":
                    hd_im = render_astro_kdc2_card(prog, (1280, 1080))
                elif kind == "lua_hotpatch":
                    hd_im = render_lua_hotpatch_card(prog, (1280, 1080))
                elif kind == "roadmap":
                    hd_im = render_roadmap_card(prog, (1280, 1080))
                elif kind == "bootloader":
                    hd_im = render_bootloader_safety_card(prog, (1280, 1080))
                elif kind == "wasm_filmlab":
                    hd_im = render_wasm_filmlab_card(prog, (1280, 1080))
                elif kind == "usb":
                    hd_im = render_usb_improvements_card(prog, (1280, 1080))
                elif kind == "film_grid":
                    hd_im = render_film_stocks_grid_card(prog, (1280, 1080))
                elif kind == "highlight_rec":
                    hd_im = render_highlight_recovery_card(prog, (1280, 1080))
                elif kind == "hw_accel":
                    hd_im = render_hw_accelerators_card(prog, (1280, 1080))
                elif kind == "dct":
                    hd_im = render_dct_nr_card(prog, (1280, 1080))
                elif kind == "jpeg_q98":
                    hd_im = render_jpeg_q98_card(prog, (1280, 1080))
                elif kind == "stock_1d_luts":
                    hd_im = render_stock_1d_luts_card(prog, (1280, 1080))
                elif kind == "kan_how":
                    hd_im = render_kan_how_card(prog, (1280, 1080))
                elif kind == "kan":
                    hd_im = render_kan_architecture_card(prog, (1280, 1080))
                elif kind == "kan_extreme":
                    hd_im = render_kan_extreme_card(prog, (1280, 1080))
                else:
                    hd_im = render_hw_tricks_card(prog, (1280, 1080))
                if prev_im is not None:
                    emit_fade(fh, prev_im, FADE_BG, FADE_OUT_STEPS)
                    emit_fade(fh, FADE_BG, hd_im, FADE_IN_STEPS)
                hd_p = os.path.join(hd_dir, f"c_{card_idx:04d}.png")
                hd_im.save(hd_p)
                fh.write(f"file '{hd_p}'\nduration {cdur:.4f}\n")
                prev_im = hd_im
                prev_was_card = True
                card_idx += 1
                elapsed += cdur
                hd_elapsed += cdur
            elif ent[0] == "video":
                _, vpath, vdur_nom = ent
                vdir = os.path.join(hd_dir, f"vid_{vid_idx:02d}")
                os.makedirs(vdir, exist_ok=True)
                vpat = os.path.join(vdir, "f_%05d.png")
                subprocess.run([
                    "ffmpeg", "-v", "error", "-y", "-i", vpath,
                    "-vf", f"fps={args.fps},scale=1280:1080:flags=lanczos",
                    vpat
                ], check=True)
                vframes = sorted(
                    os.path.join(vdir, fn) for fn in os.listdir(vdir) if fn.endswith(".png")
                )
                if vframes:
                    first_im = Image.open(vframes[0]).convert("RGB")
                    last_im = Image.open(vframes[-1]).convert("RGB")
                    if prev_im is not None:
                        emit_fade(fh, prev_im, FADE_BG, FADE_OUT_STEPS)
                        emit_fade(fh, FADE_BG, first_im, FADE_IN_STEPS)
                    fstep = 1.0 / float(args.fps)
                    for vp in vframes:
                        fh.write(f"file '{vp}'\nduration {fstep:.6f}\n")
                    hd_p = vframes[-1]
                    prev_im = last_im
                    prev_was_card = True
                    actual_vdur = len(vframes) * fstep
                    elapsed += actual_vdur
                    hd_elapsed += actual_vdur
                    vid_idx += 1
            elif ent[0] == "cap_anim":
                _, base_png, stage, dur, ch, sub, pill = ent
                base_lcd = Image.open(base_png).convert("RGB").crop((0, 0, LCD_W, LCD_H))
                lcd_im = render_capture_lcd_frame(base_lcd, stage)
                hd_im = render_annotated_frame(lcd_im, ch, sub, [], pill, (elapsed + dur * 0.5) / total_hd_dur, args.brand)
                if prev_im is not None and prev_was_card:
                    emit_fade(fh, prev_im, FADE_BG, FADE_OUT_STEPS)
                    emit_fade(fh, FADE_BG, hd_im, FADE_IN_STEPS)
                if stage == 0:
                    shutter_hd_t = hd_elapsed
                    shutter_lcd_t = lcd_elapsed
                hd_p = os.path.join(hd_dir, f"f_{shot_idx:04d}.png")
                lcd_p = os.path.join(lcd_dir, f"l_{shot_idx:04d}.png")
                hd_im.save(hd_p)
                lcd_im.resize((1280, 960), Image.Resampling.NEAREST).save(lcd_p)
                fh.write(f"file '{hd_p}'\nduration {dur:.4f}\n")
                fl.write(f"file '{lcd_p}'\nduration {dur:.4f}\n")
                prev_im = hd_im
                prev_was_card = False
                shot_idx += 1
                elapsed += dur
                hd_elapsed += dur
                lcd_elapsed += dur
            else:
                _, png_path, dur, ch, sub, bul, pill = ent
                lcd_im = Image.open(png_path).convert("RGB").crop((0, 0, LCD_W, LCD_H))
                hd_im = render_annotated_frame(lcd_im, ch, sub, bul, pill, (elapsed + dur * 0.5) / total_hd_dur, args.brand)
                if prev_im is not None and prev_was_card:
                    # Fade interstitial card smoothly OUT to dark studio slate, then fade live scene IN
                    emit_fade(fh, prev_im, FADE_BG, FADE_OUT_STEPS)
                    emit_fade(fh, FADE_BG, hd_im, FADE_IN_STEPS)
                hd_p = os.path.join(hd_dir, f"f_{shot_idx:04d}.png")
                lcd_p = os.path.join(lcd_dir, f"l_{shot_idx:04d}.png")
                hd_im.save(hd_p)
                lcd_im.resize((1280, 960), Image.Resampling.NEAREST).save(lcd_p)
                fh.write(f"file '{hd_p}'\nduration {dur:.4f}\n")
                fl.write(f"file '{lcd_p}'\nduration {dur:.4f}\n")
                prev_im = hd_im
                prev_was_card = False
                shot_idx += 1
                elapsed += dur
                hd_elapsed += dur
                lcd_elapsed += dur
        if prev_im is not None and prev_was_card:
            # Closing title card: smooth fade OUT to pure black
            emit_fade(fh, prev_im, FADE_BLACK, 18)
            end_p = os.path.join(hd_dir, "end_black.png")
            FADE_BLACK.save(end_p)
            fh.write(f"file '{end_p}'\nduration 0.3000\n")
            hd_elapsed += 0.30
            hd_p = end_p
        fh.write(f"file '{hd_p}'\n")
        fl.write(f"file '{lcd_p}'\n")
    total_dur = hd_elapsed

    mp4_hd = os.path.join(args.out_dir, "penth4x_sizzle_reel.mp4")
    mp4_lcd = os.path.join(args.out_dir, "penth4x_sizzle_lcd_raw.mp4")
    gif_out = os.path.join(args.out_dir, "penth4x_sizzle_preview.gif")

    mp4_hd_tmp = mp4_hd + ".tmp.mp4"
    mp4_lcd_tmp = mp4_lcd + ".tmp.mp4"
    wav_hd = os.path.join(tmp, "shutter_hd.wav")
    wav_lcd = os.path.join(tmp, "shutter_lcd.wav")
    if shutter_hd_t is not None or args.music:
        build_sizzle_audio_wav(wav_hd, hd_elapsed + 0.25, shutter_hd_t,
                               shutter_src=args.shutter_wav, music_src=args.music, music_db=args.music_db)
        build_sizzle_audio_wav(wav_lcd, lcd_elapsed + 0.25, shutter_lcd_t,
                               shutter_src=args.shutter_wav, music_src=args.music, music_db=args.music_db)
        src_lbl = os.path.basename(args.shutter_wav) if args.shutter_wav else "synthesized K10D SLR"
        mus_lbl = f" + music {os.path.basename(args.music)}" if args.music else ""
        print(f"Mixed audio ({src_lbl}{mus_lbl}) @ shutter t={shutter_hd_t or 0.0:.2f}s (HD) / t={shutter_lcd_t or 0.0:.2f}s (LCD)", flush=True)
        subprocess.run([
            "ffmpeg", "-y", "-f", "concat", "-safe", "0", "-i", hd_list, "-i", wav_hd,
            "-vf", f"fps={args.fps},format=yuv420p",
            "-c:v", "libx264", "-preset", "medium", "-crf", "18",
            "-c:a", "aac", "-b:a", "192k", "-shortest", "-movflags", "+faststart",
            mp4_hd_tmp
        ], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)
        os.replace(mp4_hd_tmp, mp4_hd)
        subprocess.run([
            "ffmpeg", "-y", "-f", "concat", "-safe", "0", "-i", lcd_list, "-i", wav_lcd,
            "-vf", f"fps={args.fps},format=yuv420p",
            "-c:v", "libx264", "-preset", "medium", "-crf", "18",
            "-c:a", "aac", "-b:a", "192k", "-shortest", "-movflags", "+faststart",
            mp4_lcd_tmp
        ], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)
        os.replace(mp4_lcd_tmp, mp4_lcd)
    else:
        subprocess.run([
            "ffmpeg", "-y", "-f", "concat", "-safe", "0", "-i", hd_list,
            "-vf", f"fps={args.fps},format=yuv420p",
            "-c:v", "libx264", "-preset", "medium", "-crf", "18", "-movflags", "+faststart",
            mp4_hd_tmp
        ], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)
        os.replace(mp4_hd_tmp, mp4_hd)
        subprocess.run([
            "ffmpeg", "-y", "-f", "concat", "-safe", "0", "-i", lcd_list,
            "-vf", f"fps={args.fps},format=yuv420p",
            "-c:v", "libx264", "-preset", "medium", "-crf", "18", "-movflags", "+faststart",
            mp4_lcd_tmp
        ], check=True, stdout=subprocess.DEVNULL, stderr=subprocess.PIPE)
        os.replace(mp4_lcd_tmp, mp4_lcd)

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

    cb = int(time.time())
    kf_html = "\n".join(
        f'    <figure><img src="keyframes/{fn}?v={cb}" alt="{t}"><figcaption>{t}</figcaption></figure>'
        for fn, t in all_kfs
    )
    gif_link = f'<a href="penth4x_sizzle_preview.gif?v={cb}" download>Download Animated GIF</a>' if not args.no_gif else ''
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
  <div class="sub">100% live-captured from QEMU-FRN running {os.path.basename(args.fw)} + {os.path.basename(args.dng)} ({total_dur:.1f}s @ {args.fps}fps · Includes mechanical SLR shutter audio)</div>
  <video controls playsinline poster="keyframes/07_live_capture.png?v={cb}" src="penth4x_sizzle_reel.mp4?v={cb}"></video>
  <div class="links">
    <a href="penth4x_sizzle_reel.mp4?v={cb}" download>Download Annotated 2x LCD MP4 (1280x1080)</a>
    <a href="penth4x_sizzle_lcd_raw.mp4?v={cb}" download>Download Pure 2x LCD MP4 (1280x960)</a>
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
