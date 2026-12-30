#!/usr/bin/env python3
"""
Generate custom/k10d_rom_t3mujinpack.inc: all 51 calibrated t3mujinpack film stocks
packed into pure const .rodata (~54 KB total, 0 writable .data, 0 RAM bloat!).

- 15 Color Slide + 24 Color Negative = 39 Color stocks: 8-pass Dual-RESCON Width-16 KAN
  (uint8_t luts_33[8][4][33] + int16_t mats_q8[8][16] = 1,312 B each), with hard build-time
  verification of the real physical K10D 18-bit signed RESCON accumulator bound (|s| <= 504).
- 12 Black & White stocks: exact 129-entry calibrated B&W tone curve + Q8.8 orthopanchromatic
  channel mix (m1_q8[9]).
"""
import json, math
from pathlib import Path

PRESETS_JSON = Path("/home/memorai/penth4x-k10d-film-lab/web/presets_t3mujinpack.json")
OUT_INC      = Path("/home/memorai/k10d-worktrees/lvgl-lua-poc/custom/k10d_rom_t3mujinpack.inc")

CAT_ORDER = {
    "Color Slide": 0,
    "Color Negative": 1,
    "Black and White": 2,
}
CAT_TAG = {
    "Color Slide": "SLIDE",
    "Color Negative": "C-NEG",
    "Black and White": "B&W",
}
CAT_COLOR = {
    "Color Slide": 0xD92B6B,
    "Color Negative": 0xE89B74,
    "Black and White": 0xD8DCE4,
}

# Vivid contrast flag for slide stocks & high-contrast negatives (matches gen_k10_recipes.py)
VIVID_IDS = {
    "t3m_fuji_velvia_50", "t3m_fuji_velvia_100", "t3m_fuji_fortia_sp_50",
    "t3m_kodak_ektar_100", "t3m_kodak_kodakchrome_64", "t3m_kodak_kodakchrome_25",
    "t3m_kodak_kodakchrome_200", "t3m_kodak_ektachrome_100_vs", "t3m_kodak_portra_400_vc",
    "t3m_kodak_portra_160_vc", "t3m_kodak_portra_400_uc",
}


def make_srgb_4096(contrast, black_floor, shoulder):
    out = []
    for i in range(4096):
        lin = max(0.0, (i - black_floor) / (4095.0 - black_floor))
        if shoulder < 0.999:
            k = 1.0 / (1.0 - shoulder + 0.25)
            lin = (lin * (1.0 + k)) / (lin + k)
        if lin <= 0.0031308:
            y = 12.92 * lin
        else:
            y = 1.055 * (lin ** (1.0 / 2.4)) - 0.055
        if abs(contrast) > 1e-4:
            y = y + contrast * y * (1.0 - y) * (y - 0.5) * 4.0
        out.append(max(0, min(255, int(round(y * 255.0)))))
    return out


def make_inv_gamma22_4096():
    """Precomputed 4096-entry map: i -> fixed-point Q8 position in [0..128*256] for gamma=2.2."""
    out = []
    inv_g = 1.0 / 2.2
    for i in range(4096):
        pos = ((i / 4095.0) ** inv_g) * 128.0
        q8 = max(0, min(128 * 256, int(round(pos * 256.0))))
        out.append(q8)
    return out


def fmt_u8_arr(vals, indent="    ", per_line=16):
    lines = []
    for i in range(0, len(vals), per_line):
        chunk = ",".join(f"{v}" for v in vals[i:i+per_line])
        lines.append(f"{indent}{chunk},")
    return "\n".join(lines)


def fmt_u16_arr(vals, indent="    ", per_line=12):
    lines = []
    for i in range(0, len(vals), per_line):
        chunk = ",".join(f"{v}" for v in vals[i:i+per_line])
        lines.append(f"{indent}{chunk},")
    return "\n".join(lines)


def fmt_i16_arr(vals, indent="    ", per_line=16):
    lines = []
    for i in range(0, len(vals), per_line):
        chunk = ",".join(f"{v}" for v in vals[i:i+per_line])
        lines.append(f"{indent}{chunk},")
    return "\n".join(lines)


def clean_name(name):
    # Fix upstream typo 'Kodakchrome' -> 'Kodachrome' for clean photographer UI
    return name.replace("Kodakchrome", "Kodachrome")


def main():
    db = json.loads(PRESETS_JSON.read_text())
    t3m = [p for p in db["presets"] if p["id"].startswith("t3m_")]
    t3m.sort(key=lambda p: (CAT_ORDER.get(p.get("category", ""), 9), clean_name(p["name"])))
    assert len(t3m) == 51, len(t3m)

    clean_srgb = make_srgb_4096(contrast=0.15, black_floor=16, shoulder=0.85)
    vivid_srgb = make_srgb_4096(contrast=0.22, black_floor=20, shoulder=0.82)
    inv_g22    = make_inv_gamma22_4096()

    color_blobs = []
    bw_blobs = []
    meta_rows = []
    max_acc = 0

    for p in t3m:
        cat = p.get("category", "Color Negative")
        cat_id = CAT_ORDER.get(cat, 1)
        tag = CAT_TAG.get(cat, "FILM")
        col = CAT_COLOR.get(cat, 0xA855F7)
        nm = clean_name(p["name"])[:27]
        is_bw = 1 if p.get("is_bw") else 0
        vivid = 1 if p["id"] in VIVID_IDS else 0
        ee_lvl = 6 if (cat_id == 0 or is_bw) else 5

        if is_bw:
            idx = len(bw_blobs)
            l129 = [max(0, min(255, int(round(v)))) for v in p["luts_129"][0]]
            assert len(l129) == 129
            # Classic orthopanchromatic B&W mix (or preset m1_q8 if provided & monochrome)
            m1 = p.get("m1_q8")
            if m1 and len(m1) == 9:
                # Row 0 luminance mix repeated across R/G/B (matches gen_k10_recipes.py)
                r0 = [int(m1[0]), int(m1[1]), int(m1[2])]
                s = r0[0] + r0[1] + r0[2]
                if s < 128 or s > 384:
                    r0 = [104, 144, 8]
                bw_m1 = r0 * 3
            else:
                bw_m1 = [104, 144, 8] * 3
            bw_blobs.append((nm, l129, bw_m1))
        else:
            idx = len(color_blobs)
            l33 = p["kan4_luts_33"]
            mq8 = p["kan4_mats_q8"]
            assert len(l33) == 8 and len(mq8) == 8, (p["id"], len(l33), len(mq8))
            flat_luts = []
            flat_mats = []
            for ps in range(8):
                for c in range(4):
                    assert len(l33[ps][c]) == 33
                    for v in l33[ps][c]:
                        flat_luts.append(max(0, min(255, int(round(v)))))
                ms = mq8[ps]
                assert len(ms) == 16
                for r in range(4):
                    row = ms[r * 4 : (r + 1) * 4]
                    hi = (sum(max(0, v) * 255 for v in row) + 128) >> 8
                    lo = (sum(min(0, v) * 255 for v in row) + 128) >> 8
                    max_acc = max(max_acc, abs(lo), abs(hi))
                    assert abs(lo) <= 504 and abs(hi) <= 504, (p["id"], ps, r, lo, hi)
                flat_mats.extend(int(v) for v in ms)
            mcas = p.get("mcas_q10")
            flat_mcas_off6 = []
            if mcas and len(mcas) == 12:
                for s in range(12):
                    r = mcas[s]
                    # 6 off-diagonals [m1, m2, m3, m5, m6, m7], quantized to Q10 multiples of 4 (& 0x3ffc)
                    for idx_o in (1, 2, 3, 5, 6, 7):
                        v = max(-8188, min(8188, int(r[idx_o])))
                        v = int(round(v / 4.0)) * 4
                        flat_mcas_off6.append(v)
            else:
                flat_mcas_off6 = [0] * 72
            color_blobs.append((nm, flat_luts, flat_mats, flat_mcas_off6))

        meta_rows.append((nm, tag, cat_id, is_bw, vivid, ee_lvl, idx, col))

    assert len(color_blobs) == 39 and len(bw_blobs) == 12

    out = []
    out.append("/* AUTO-GENERATED by custom/gen_rom_t3mujinpack.py — DO NOT HAND-EDIT!")
    out.append(f" * All {len(meta_rows)} calibrated t3mujinpack film stocks (39 Color 8-pass Dual-RESCON KAN + 12 B&W).")
    out.append(f" * Pure const .rodata (0 writable .data, 0 RAM); max 18-bit RESCON accumulator = {max_acc} <= 504.")
    out.append(" */")
    out.append("#define K10F_ROM_STOCK_COUNT 51")
    out.append("#define K10F_ROM_KAN_PASSES  8")
    out.append("")
    out.append("typedef struct {")
    out.append("    const char *name;")
    out.append("    const char *tag;")
    out.append("    uint8_t     cat_id;   /* 0=Color Slide, 1=Color Negative, 2=B&W */")
    out.append("    uint8_t     is_bw;")
    out.append("    uint8_t     vivid;")
    out.append("    uint8_t     ee_lvl;")
    out.append("    uint8_t     blob_idx;")
    out.append("    uint32_t    accent_rgb;")
    out.append("} k10f_rom_stock_t;")
    out.append("")
    out.append("typedef struct {")
    out.append("    uint8_t luts_33[K10F_ROM_KAN_PASSES * 4 * 33]; /* 1,056 B */")
    out.append("    int16_t mats_q8[K10F_ROM_KAN_PASSES * 16];     /*   256 B */")
    out.append("    int16_t mcas_off6_q10[12 * 6];                 /*   144 B (diag = 1024 - off1 - off2) */")
    out.append("} k10f_rom_kan_t;")
    out.append("")
    out.append("typedef struct {")
    out.append("    uint8_t luts_129[129];")
    out.append("    int16_t m1_q8[9];")
    out.append("} k10f_rom_bw_t;")
    out.append("")
    out.append("static const uint8_t k_rom_srgb_clean[4096] = {")
    out.append(fmt_u8_arr(clean_srgb))
    out.append("};")
    out.append("")
    out.append("static const uint8_t k_rom_srgb_vivid[4096] = {")
    out.append(fmt_u8_arr(vivid_srgb))
    out.append("};")
    out.append("")
    out.append("static const uint16_t k_rom_inv_g22_q8[4096] = {")
    out.append(fmt_u16_arr(inv_g22))
    out.append("};")
    out.append("")
    out.append("static const k10f_rom_bw_t k_rom_bw_blobs[12] = {")
    for idx, (nm, l129, m1) in enumerate(bw_blobs):
        out.append(f"  {{ /* [{idx}] {nm} */")
        out.append("    {")
        out.append(fmt_u8_arr(l129, indent="      ", per_line=18))
        out.append("    },")
        out.append("    { " + ",".join(str(v) for v in m1) + " }")
        out.append("  },")
    out.append("};")
    out.append("")
    out.append("static const k10f_rom_kan_t k_rom_kan_blobs[39] = {")
    for idx, (nm, fl, fm, fmc) in enumerate(color_blobs):
        out.append(f"  {{ /* [{idx}] {nm} */")
        out.append("    {")
        out.append(fmt_u8_arr(fl, indent="      ", per_line=22))
        out.append("    },")
        out.append("    {")
        out.append(fmt_i16_arr(fm, indent="      ", per_line=16))
        out.append("    },")
        out.append("    {")
        out.append(fmt_i16_arr(fmc, indent="      ", per_line=18))
        out.append("    }")
        out.append("  },")
    out.append("};")
    out.append("")
    out.append("static const k10f_rom_stock_t k_rom_stocks[K10F_ROM_STOCK_COUNT] = {")
    for i, (nm, tag, cat_id, is_bw, vivid, ee_lvl, bidx, col) in enumerate(meta_rows):
        out.append(f'    {{ "{nm}", "{tag}", {cat_id}U, {is_bw}U, {vivid}U, {ee_lvl}U, {bidx}U, 0x{col:06X}U }},')
    out.append("};")
    out.append("")

    OUT_INC.write_text("\n".join(out))
    tot_ro = 4096 * 2 + 4096 * 2 + len(bw_blobs) * (129 + 18) + len(color_blobs) * (1056 + 256 + 144) + len(meta_rows) * 20
    print(f"Generated {OUT_INC} ({OUT_INC.stat().st_size:,} B source -> ~{tot_ro/1024:.1f} KB .rodata, 51 stocks, max_acc={max_acc})")


if __name__ == "__main__":
    main()
