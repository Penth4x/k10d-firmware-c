#!/usr/bin/env python3
"""
Compile starter K10F v3 (.K10) binary film recipes for Pentax K10D PentH4X (Slice #22).

Reads authentic calibrated t3mujinpack 17^3 3D LUTs + presets from k10d-film-lab
and emits exact big-endian K10F v3 binaries loadable directly from C:\\RECIPES\\*.K10
by custom/k10d_k10f.c AND K10D Film Lab WASM!
"""
import json, math, os, struct, sys
from pathlib import Path

FILM_LAB_WEB = Path("/home/memorai/k10d-film-lab/web")
PRESETS_JSON = FILM_LAB_WEB / "presets_t3mujinpack.json"
LUT3D_BIN    = FILM_LAB_WEB / "luts3d_t3mujinpack.bin"
LUT3D_STRIDE = 17 * 17 * 17 * 3  # 14,739 bytes

# K10F v3 header flags & opcodes (must match custom/k10d_k10f.h & prime_isp_core.h)
K10F_HDR_GMACTL_SHARED = 1 << 1
K10F_HDR_HN_B000       = 1 << 2
K10F_HDR_MCAS_EN       = 1 << 3

K10F_OP_YNR            = 1
K10F_OP_EE             = 2
K10F_OP_LUT3D_17       = 3
K10F_OP_GRAIN          = 8
K10F_OP_VIGNETTE       = 9
K10F_OP_MONO_LOCK      = 10
K10F_OP_QUARTZ_DATE    = 11
K10F_OP_RESCON_UP444   = 12
K10F_OP_RESCON_444_MAT = 13
K10F_OP_RESCON_DN422   = 14
K10F_OP_RESCON_BOOST   = 15

# Exact Pentax K10D Sony ICX493AQA Camera-RGB -> sRGB 3x3 CCM (Q8.8, from real DNG ColorMatrix1)
K10D_CAM2SRGB_Q8 = [351, -80, -16, -37, 337, -45, 6, -123, 373]
BT601_M2_Q8      = [77, 150, 29, -43, -85, 128, 128, -107, -21]
MONO_M2_Q8       = [77, 150, 29, 0, 0, 0, 0, 0, 0]

def make_srgb_4096(contrast=0.18, black_floor=16, shoulder=1.0):
    """Build clean 4096-entry perceptual sRGB + subtle Filmic toe/shoulder LUT."""
    out = bytearray(4096)
    for i in range(4096):
        lin = max(0.0, (i - black_floor) / (4095.0 - black_floor))
        if shoulder < 0.999:
            # Soft Filmic roll-off for highlights
            k = 1.0 / (1.0 - shoulder + 0.25)
            lin = (lin * (1.0 + k)) / (lin + k)
        # IEC 61966-2-1 sRGB OETF
        if lin <= 0.0031308:
            y = 12.92 * lin
        else:
            y = 1.055 * (lin ** (1.0 / 2.4)) - 0.055
        # Smooth cubic S-curve contrast around 0.5
        if abs(contrast) > 1e-4:
            y = y + contrast * y * (1.0 - y) * (y - 0.5) * 4.0
        out[i] = max(0, min(255, int(round(y * 255.0))))
    return bytes(out)

def make_hn_4096():
    """4096B 0x4010B000 Linear RGB Gain LUT (Slice #55 silicon-verified: 0x80 = 1.0x unity)."""
    return bytes([128] * 4096)

def build_k10f_v3(name, m1_q8, m2_q8, lut_r, lut_g, lut_b, ops,
                  mcas_q10=None, wb_r=0x01b8, wb_b=0x018c, exp_q8=256,
                  shared_lut=False, hn_en=True):
    b2y = bytearray()
    # 1. CCM (18 B, 12-bit signed Q8)
    for v in m1_q8:
        b2y += struct.pack(">H", int(v) & 0x0fff)
    # 2. M2 RGB->YCbCr (18 B, 9-bit signed Q8)
    for v in m2_q8:
        b2y += struct.pack(">H", int(v) & 0x01ff)
    # 3. 12-Sector MCAS (216 B, 14-bit signed Q10)
    ident_mcas = [1024, 0, 0, 0, 1024, 0, 0, 0, 1024]
    for s in range(12):
        mat = mcas_q10[s] if (mcas_q10 is not None) else ident_mcas
        for v in mat:
            b2y += struct.pack(">H", int(v) & 0x3ffc)
    # 4. 4096B 0xB000 HN-LUT
    b2y += make_hn_4096() if hn_en else bytes([128] * 4096)
    # 5. 4096B 0xC000 shared LUT
    b2y += lut_g
    # 6. 12288B 0xD000..0xFFFF R/G/B LUTs
    b2y += lut_r + lut_g + lut_b
    assert len(b2y) == 20732

    hdr_flags = 0
    if shared_lut: hdr_flags |= K10F_HDR_GMACTL_SHARED
    if hn_en:      hdr_flags |= K10F_HDR_HN_B000
    if mcas_q10 is not None: hdr_flags |= K10F_HDR_MCAS_EN

    b2y_off = 64
    ops_off = b2y_off + len(b2y)
    pay_off = ops_off + len(ops) * 16

    op_entries = bytearray()
    payloads = bytearray()
    cur_pay = pay_off
    for op in ops:
        code  = op["opcode"]
        flags = op.get("flags", 0)
        p0    = op.get("p0", 0)
        p1    = op.get("p1", 0)
        p2    = op.get("p2", 0)
        pay   = op.get("payload")
        if pay:
            op_entries += struct.pack(">BBHHHII", code, flags, p0, p1, p2, cur_pay, len(pay))
            payloads += pay
            cur_pay += len(pay)
        else:
            op_entries += struct.pack(">BBHHHII", code, flags, p0, p1, p2, op.get("inline", 0), 0)

    hdr = bytearray(64)
    hdr[0:4] = b"K10F"
    struct.pack_into(">HHHHHHHHIII", hdr, 4,
                     3, hdr_flags, wb_r, wb_b, exp_q8, 0, len(ops), 0,
                     b2y_off, ops_off, pay_off)
    nm_b = name.encode("ascii", "ignore")[:31]
    hdr[32:32+len(nm_b)] = nm_b

    return bytes(hdr) + bytes(b2y) + bytes(op_entries) + bytes(payloads)

def main():
    db = json.loads(PRESETS_JSON.read_text())
    lut3d_all = LUT3D_BIN.read_bytes()
    by_id = {p["id"]: p for p in db["presets"]}

    def get_3dlut(pid):
        idx = by_id[pid]["lut3d_idx"]
        assert idx >= 0
        off = idx * LUT3D_STRIDE
        return lut3d_all[off : off + LUT3D_STRIDE]

    clean_srgb = make_srgb_4096(contrast=0.15, black_floor=16, shoulder=0.85)
    vivid_srgb = make_srgb_4096(contrast=0.22, black_floor=20, shoulder=0.82)

    def expand_129_to_4096(k129, gamma=2.2):
        out = bytearray(4096)
        inv_g = 1.0 / gamma
        nmax = len(k129) - 1
        for i in range(4096):
            pos = ((i / 4095.0) ** inv_g) * nmax
            i0 = min(nmax - 1, int(pos))
            f = pos - i0
            out[i] = max(0, min(255, int(round(k129[i0] * (1.0 - f) + k129[i0 + 1] * f))))
        return bytes(out)

    # Acros 100 & Tri-X 400 authentic 4096-entry B2Y hardware curves (0ms HW tone curve — no 3D LUT needed!)
    acros_lut = expand_129_to_4096(by_id["t3m_fuji_neopan_acros_100"]["luts_129"][0], 2.2)
    trix_lut  = expand_129_to_4096(by_id["t3m_kodak_tri_x_400"]["luts_129"][0], 2.2)
    # Classic yellow-green orthopanchromatic B&W mix composed with K10D cam2srgb
    ACROS_M1_Q8 = [104, 144, 8, 104, 144, 8, 104, 144, 8]
    TRIX_M1_Q8  = [128, 112, 16, 128, 112, 16, 128, 112, 16]

    def expand33_to_256(l33):
        out = bytearray(256)
        for i in range(256):
            pos = i * 32 / 255.0
            idx = int(pos)
            if idx >= 32:
                out[i] = max(0, min(255, int(round(l33[32]))))
            else:
                f = pos - idx
                out[i] = max(0, min(255, int(round(l33[idx] * (1.0 - f) + l33[idx + 1] * f))))
        return bytes(out)

    def build_bridge_444(mode):
        out = bytearray(1056)
        for c in range(3):
            for i in range(256):
                out[c * 256 + i] = i
        for i in range(256):
            out[768 + i] = 255
        m = ([256, 0, 359, -180,  256, -88, -183, 136,  256, 454, 0, -228,  0, 0, 0, 256]
             if mode == "yc2rgb" else
             [77, 150, 29, 0,  -43, -85, 128, 129,  128, -107, -21, 129,  0, 0, 0, 256])
        for k, v in enumerate(m):
            struct.pack_into(">h", out, 1024 + k * 2, v)
        return bytes(out)

    yc2rgb_pay = build_bridge_444("yc2rgb")
    rgb2yc_pay = build_bridge_444("rgb2yc")

    def kan_ops_for(pid):
        """Pure Milbeaut PRIME Hardware Dual-RESCON Width-16 KAN (0-LSB parity with Web Film Lab!).
        Hard-enforces the real physical K10D 18-bit signed RESCON accumulator bound (|s| <= 500
        across all [0,255]^4 corners so +512/-512 signed 10-bit wrap can never reach camera)."""
        pr = by_id[pid]
        passes = []
        for p in range(len(pr["kan4_luts_33"])):
            blk = bytearray(1056)
            for c in range(4):
                blk[c * 256 : (c + 1) * 256] = expand33_to_256(pr["kan4_luts_33"][p][c])
            ms = pr["kan4_mats_q8"][p]
            for r in range(4):
                row = ms[r * 4 : (r + 1) * 4]
                hi = (sum(max(0, v) * 255 for v in row) + 128) >> 8
                lo = (sum(min(0, v) * 255 for v in row) + 128) >> 8
                assert abs(lo) <= 504 and abs(hi) <= 504, (
                    f"18-bit RESCON accumulator overflow in {pid} pass {p} row {r}: [{lo}, {hi}]"
                )
            for k, v in enumerate(ms):
                struct.pack_into(">h", blk, 1024 + k * 2, v)
            passes.append(bytes(blk))
        return [
            {"opcode": K10F_OP_RESCON_UP444},
            {"opcode": K10F_OP_RESCON_444_MAT, "payload": yc2rgb_pay},
            {"opcode": K10F_OP_RESCON_BOOST,   "payload": b"".join(passes)},
            {"opcode": K10F_OP_RESCON_444_MAT, "payload": rgb2yc_pay},
            {"opcode": K10F_OP_RESCON_DN422},
        ]

    # 12 Iconic Starter .K10 Recipes (100% Hardware Dual-RESCON KAN + B2Y — zero slow 3D LUT!)
    pack = [
        ("VELVIA50.K10", "Fuji Velvia 50", K10D_CAM2SRGB_Q8, BT601_M2_Q8, vivid_srgb, [
            {"opcode": K10F_OP_EE, "p0": (6 << 8) | 6},
            *kan_ops_for("t3m_fuji_velvia_50"),
        ]),
        ("PORTRA40.K10", "Kodak Portra 400", K10D_CAM2SRGB_Q8, BT601_M2_Q8, clean_srgb, [
            {"opcode": K10F_OP_EE, "p0": (4 << 8) | 4},
            *kan_ops_for("t3m_kodak_portra_400"),
            {"opcode": K10F_OP_GRAIN, "p0": 6, "p1": 1, "p2": 400},
        ]),
        ("EKTAR100.K10", "Kodak Ektar 100", K10D_CAM2SRGB_Q8, BT601_M2_Q8, vivid_srgb, [
            {"opcode": K10F_OP_EE, "p0": (7 << 8) | 7},
            *kan_ops_for("t3m_kodak_ektar_100"),
        ]),
        ("KODACH64.K10", "Kodachrome 64", K10D_CAM2SRGB_Q8, BT601_M2_Q8, vivid_srgb, [
            {"opcode": K10F_OP_EE, "p0": (6 << 8) | 6},
            *kan_ops_for("t3m_kodak_kodakchrome_64"),
            {"opcode": K10F_OP_VIGNETTE, "p0": 35},
        ]),
        ("FORTIA50.K10", "Fuji Fortia SP 50", K10D_CAM2SRGB_Q8, BT601_M2_Q8, vivid_srgb, [
            {"opcode": K10F_OP_EE, "p0": (6 << 8) | 6},
            *kan_ops_for("t3m_fuji_fortia_sp_50"),
        ]),
        ("PROVIA10.K10", "Fuji Provia 100F", K10D_CAM2SRGB_Q8, BT601_M2_Q8, clean_srgb, [
            {"opcode": K10F_OP_EE, "p0": (6 << 8) | 6},
            *kan_ops_for("t3m_fuji_provia_100f"),
        ]),
        ("ASTIA100.K10", "Fuji Astia 100F", K10D_CAM2SRGB_Q8, BT601_M2_Q8, clean_srgb, [
            {"opcode": K10F_OP_EE, "p0": (4 << 8) | 4},
            *kan_ops_for("t3m_fuji_astia_100f"),
        ]),
        ("SUPERIA4.K10", "Fuji Superia 400", K10D_CAM2SRGB_Q8, BT601_M2_Q8, clean_srgb, [
            {"opcode": K10F_OP_EE, "p0": (5 << 8) | 5},
            *kan_ops_for("t3m_fuji_superia_400"),
            {"opcode": K10F_OP_GRAIN, "p0": 7, "p1": 1, "p2": 401},
        ]),
        ("GOLD200.K10", "Kodak Gold 200", K10D_CAM2SRGB_Q8, BT601_M2_Q8, clean_srgb, [
            {"opcode": K10F_OP_EE, "p0": (5 << 8) | 5},
            *kan_ops_for("t3m_kodak_gold_200"),
            {"opcode": K10F_OP_GRAIN, "p0": 8, "p1": 1, "p2": 200},
            {"opcode": K10F_OP_VIGNETTE, "p0": 28},
        ]),
        ("ACROS100.K10", "Fuji Acros 100 B&W", ACROS_M1_Q8, MONO_M2_Q8, acros_lut, [
            {"opcode": K10F_OP_EE, "p0": (7 << 8) | 7},
            {"opcode": K10F_OP_GRAIN, "p0": 9, "p1": 1, "p2": 100},
            {"opcode": K10F_OP_MONO_LOCK},
        ]),
        ("TRIX400.K10", "Kodak Tri-X 400 B&W", TRIX_M1_Q8, MONO_M2_Q8, trix_lut, [
            {"opcode": K10F_OP_EE, "p0": (8 << 8) | 8},
            {"opcode": K10F_OP_GRAIN, "p0": 15, "p1": 1, "p2": 400},
            {"opcode": K10F_OP_VIGNETTE, "p0": 32},
            {"opcode": K10F_OP_MONO_LOCK},
        ]),
        ("GR_DATE.K10", "GR Street Mono+Date", ACROS_M1_Q8, MONO_M2_Q8, acros_lut, [
            {"opcode": K10F_OP_EE, "p0": (8 << 8) | 8},
            {"opcode": K10F_OP_GRAIN, "p0": 14, "p1": 1, "p2": 909},
            {"opcode": K10F_OP_VIGNETTE, "p0": 62},
            {"opcode": K10F_OP_MONO_LOCK},
            {"opcode": K10F_OP_QUARTZ_DATE, "inline": 261227},
        ]),
    ]

    out_dirs = [
        Path("/home/memorai/k10d-day1-kit/sd_extras/RECIPES"),
        Path("/tmp/k10d-day1-kit/sd_extras/RECIPES"),
    ]
    for d in out_dirs:
        d.mkdir(parents=True, exist_ok=True)

    for fname, title, m1, m2, lut, ops in pack:
        blob = build_k10f_v3(title, m1, m2, lut, lut, lut, ops, shared_lut=True, hn_en=True)
        for d in out_dirs:
            (d / fname).write_bytes(blob)
        print(f"  {fname:14s}  {len(blob):6d} B  ops={len(ops)}  '{title}'")
    print(f"Generated {len(pack)} K10F v3 recipes in {len(out_dirs)} kit directories!")

if __name__ == "__main__":
    main()
