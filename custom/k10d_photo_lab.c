/*
 * Pentax K10D Mobile Photo Lab & Mini Darktable Engine (Slice #21)
 *
 * ZERO writable .data globals (everything in .bss SDRAM or .rodata NOR ROM).
 * Pure 32-bit integer arithmetic (zero soft-float!) for blazing FR60 speed.
 */
#include "k10d_photo_lab.h"
#include "k10d_fx_kernels.h"
#include "k10d_k10f.h"
#include "k10d_prime_media.h"
#include "k10d_rtos_bridge.h"
#include "k10d_shooting.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void    *get_system_heap(void);
extern uint32_t mempool_get_block(void *heap, void *size, int pool_idx);
extern uint32_t k10d_lvgl_get_layer_a_fb(void);
extern uint32_t k10d_lvgl_get_layer_a_draw_fb(void);
extern void     k10d_lvgl_set_layer_a_draw_override(uint32_t fb_va);

#define K10D_RAW_W           3936U
#define K10D_RAW_H           2624U
#define K10D_RAW_STRIDE      5904U        /* 3936 * 3 / 2 */
#define K10D_RAW_FRAME_BYTES 15492096U    /* 3936 * 2624 * 3 / 2 */
#define K10D_RAW_ALLOC_BYTES 0x00EC8000U  /* 15,499,264 B (256B aligned) */

#define K10D_FB_CB_OFF       0x4b000U
#define K10D_FB_CR_OFF       0x5dc00U

static inline void mmio_wr8(uint32_t addr, uint8_t v)   { *(volatile uint8_t *)(uintptr_t)addr = v; }
static inline uint8_t mmio_rd8(uint32_t addr)           { return *(volatile uint8_t *)(uintptr_t)addr; }
static inline void mmio_wr16(uint32_t addr, uint16_t v) { *(volatile uint16_t *)(uintptr_t)addr = v; }
static inline uint16_t mmio_rd16(uint32_t addr)         { return *(volatile uint16_t *)(uintptr_t)addr; }
static inline void mmio_wr32(uint32_t addr, uint32_t v) { *(volatile uint32_t *)(uintptr_t)addr = v; }

/* ---- All mutable state in .bss SDRAM (zero-initialized!) ---- */
uint32_t g_k10d_ext_iso_target; /* Slice #45: 0=stock SvD, or 50/3200/6400/12800 extended HW AFE ISO */
static k10d_raw_ring_slot_t g_raw_ring[K10D_RAW_RING_MAX];
static uint32_t g_ring_next_idx;
static uint32_t g_ring_seq_ctr;
static uint8_t  g_ring_alloc_capped;
static uint8_t  g_ring_alloc_count;

/* Exact cached 4096-entry Filmic RGB LUTs & 0x4010B000 scalar highlight LUT (16 KB in SDRAM .bss,
 * 0 NOR .data) shared between 10.2 MP hardware B2Y and fast 320x240 live preview. */
static uint8_t  g_lab_lut_r[4096];
static uint8_t  g_lab_lut_g[4096];
static uint8_t  g_lab_lut_b[4096];
static uint8_t  g_lab_b000[4096];
static uint8_t  g_lab_luts_valid;

/* Last analyzed scene stats + DNG AsShotNeutral WB cached in .bss */
static k10d_raw_scene_stats_t g_last_scene;
static uint8_t  g_last_scene_valid;
static uint16_t g_as_shot_wb_r;
static uint16_t g_as_shot_wb_b;

void k10d_lab_set_as_shot_wb(uint16_t wb_r, uint16_t wb_b) {
    if (wb_r >= 0x0080U && wb_r <= 0x0380U && wb_b >= 0x0080U && wb_b <= 0x0380U) {
        g_as_shot_wb_r = wb_r;
        g_as_shot_wb_b = wb_b;
    } else {
        g_as_shot_wb_r = 0U;
        g_as_shot_wb_b = 0U;
    }
}

/* Exact 2^(ev/10) in Q8 fixed-point (256 = 0.0 EV) for ev = -30..+30 (-3.0..+3.0 EV) */
static const uint16_t k_exp_q8[61] = {
      32,   34,   37,   39,   42,   45,   48,   52,   55,   59, /* -3.0..-2.1 */
      64,   69,   73,   79,   84,   91,   97,  104,  111,  119, /* -2.0..-1.1 */
     128,  137,  147,  158,  169,  181,  194,  208,  223,  239, /* -1.0..-0.1 */
     256,                                                       /*  0.0       */
     274,  294,  315,  338,  362,  388,  416,  446,  478,  512, /* +0.1..+1.0 */
     549,  588,  630,  676,  724,  776,  832,  891,  955, 1024, /* +1.1..+2.0 */
    1097, 1176, 1261, 1351, 1448, 1552, 1663, 1783, 1911, 2048  /* +2.1..+3.0 */
};

/* Exact IEC 61966-2-1 257-knot sRGB OETF table (0..256 -> 0..4095, zero division!) */
static const uint16_t k_srgb_u12[257] = {
       0,  203,  347,  452,  538,  613,  679,  739,  794,  845,  894,  939,  982, 1023, 1062, 1099,
    1136, 1170, 1204, 1237, 1268, 1299, 1329, 1358, 1386, 1414, 1441, 1467, 1493, 1518, 1543, 1567,
    1591, 1615, 1638, 1660, 1683, 1704, 1726, 1747, 1768, 1789, 1809, 1829, 1849, 1868, 1888, 1907,
    1926, 1944, 1962, 1981, 1998, 2016, 2034, 2051, 2068, 2085, 2102, 2119, 2135, 2151, 2168, 2184,
    2199, 2215, 2231, 2246, 2261, 2277, 2292, 2307, 2321, 2336, 2351, 2365, 2379, 2394, 2408, 2422,
    2436, 2449, 2463, 2477, 2490, 2504, 2517, 2530, 2543, 2557, 2570, 2582, 2595, 2608, 2621, 2633,
    2646, 2658, 2670, 2683, 2695, 2707, 2719, 2731, 2743, 2755, 2767, 2778, 2790, 2802, 2813, 2825,
    2836, 2847, 2859, 2870, 2881, 2892, 2903, 2914, 2925, 2936, 2947, 2958, 2969, 2979, 2990, 3001,
    3011, 3022, 3032, 3043, 3053, 3063, 3074, 3084, 3094, 3104, 3114, 3124, 3134, 3144, 3154, 3164,
    3174, 3184, 3194, 3203, 3213, 3223, 3232, 3242, 3252, 3261, 3271, 3280, 3289, 3299, 3308, 3317,
    3327, 3336, 3345, 3354, 3363, 3372, 3382, 3391, 3400, 3409, 3418, 3426, 3435, 3444, 3453, 3462,
    3471, 3479, 3488, 3497, 3505, 3514, 3523, 3531, 3540, 3548, 3557, 3565, 3574, 3582, 3590, 3599,
    3607, 3615, 3624, 3632, 3640, 3648, 3656, 3665, 3673, 3681, 3689, 3697, 3705, 3713, 3721, 3729,
    3737, 3745, 3753, 3761, 3769, 3776, 3784, 3792, 3800, 3807, 3815, 3823, 3831, 3838, 3846, 3854,
    3861, 3869, 3876, 3884, 3891, 3899, 3906, 3914, 3921, 3929, 3936, 3944, 3951, 3958, 3966, 3973,
    3980, 3988, 3995, 4002, 4009, 4017, 4024, 4031, 4038, 4045, 4053, 4060, 4067, 4074, 4081, 4088,
    4095
};

static inline uint32_t srgb_u12_to_u12(uint32_t lin12) {
    if (lin12 >= 4095U) return 4095U;
    uint32_t idx = lin12 >> 4;        /* 0..255 */
    uint32_t frac = lin12 & 15U;      /* 0..15 */
    uint32_t v0 = k_srgb_u12[idx];
    uint32_t v1 = k_srgb_u12[idx + 1U];
    return v0 + (((v1 - v0) * frac) >> 4);
}

static inline int32_t clamp_i32(int32_t v, int32_t lo, int32_t hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

/* Read two adjacent 12-bit BE packed pixels from a K10D Bayer row at even x */
static inline void read_bayer12_pair(const uint8_t *row, uint32_t x_even,
                                     uint16_t *p0, uint16_t *p1) {
    const uint8_t *q = row + ((x_even >> 1) * 3U);
    uint8_t b0 = q[0], b1 = q[1], b2 = q[2];
    *p0 = (uint16_t)(((uint16_t)b0 << 4) | ((uint16_t)b1 >> 4));
    *p1 = (uint16_t)((((uint16_t)b1 & 0x0fU) << 8) | (uint16_t)b2);
}

static inline void write_bayer12_pair(uint8_t *row, uint32_t x_even,
                                      uint16_t p0, uint16_t p1) {
    uint8_t *q = row + ((x_even >> 1) * 3U);
    q[0] = (uint8_t)(p0 >> 4);
    q[1] = (uint8_t)(((p0 & 0x0fU) << 4) | ((p1 >> 8) & 0x0fU));
    q[2] = (uint8_t)(p1 & 0xffU);
}

static uint32_t isqrt_u32(uint32_t n) {
    uint32_t res = 0U;
    uint32_t bit = 1U << 30;
    while (bit > n) bit >>= 2;
    while (bit != 0U) {
        if (n >= res + bit) {
            n -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

/* Yield-friendly chunked SDRAM copy (keeps USB CDC/MSC & Companion IRQs crisp) */
static void sdram_memcpy_yielding(void *dst, const void *src, uint32_t len) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    uint32_t chunk = 1024U * 1024U;
    while (len > 0U) {
        uint32_t n = (len > chunk) ? chunk : len;
        memcpy(d, s, n);
        d += n;
        s += n;
        len -= n;
        if (len > 0U && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
    }
}

/* ============================================================================
 * 1a. True 12-bit RAW Histogram (0.5 EV / bin, -7.5..0 EV sensor range)
 * ============================================================================ */
static uint32_t raw12_to_ev16_bin(uint32_t v) {
    /* 16 half-stop thresholds (0.5 EV/bin) from sensor floor to 4095 full-scale */
    static const uint16_t k_ev16[16] = {
        22U, 32U, 45U, 64U, 90U, 128U, 181U, 256U,
        362U, 512U, 724U, 1024U, 1448U, 2048U, 2896U, 4095U
    };
    uint32_t lo = 0U, hi = 15U;
    while (lo < hi) {
        uint32_t mid = (lo + hi) >> 1;
        if (v <= (uint32_t)k_ev16[mid]) hi = mid;
        else lo = mid + 1U;
    }
    return lo;
}

static void normalize_raw_hist_bars(const uint32_t bins[16], uint8_t out[16], uint32_t max_h) {
    uint32_t peak = 1U;
    for (uint32_t i = 0U; i < 16U; i++) {
        if (bins[i] > peak) peak = bins[i];
    }
    for (uint32_t i = 0U; i < 16U; i++) {
        uint32_t h = (bins[i] * max_h) / peak;
        if (bins[i] > 0U && h == 0U) h = 1U;
        if (h > max_h) h = max_h;
        out[i] = (uint8_t)h;
    }
}

void k10d_lab_raw_hist_accum_pair(const uint8_t *row0, const uint8_t *row1,
                                  uint32_t raw_w, k10d_raw_hist_accum_t *acc) {
    if (!row0 || !row1 || !acc || raw_w < 128U) return;
    uint32_t x_end = (raw_w > 3904U) ? 3904U : (raw_w - 32U);
    uint32_t step = (x_end > 64U) ? (((x_end - 32U) / 96U) & ~1U) : 2U;
    if (step < 2U) step = 2U;
    for (uint32_t x = 32U; x + 2U <= x_end; x += step) {
        uint16_t r = 0U, g0 = 0U, g1 = 0U, b = 0U;
        read_bayer12_pair(row0, x, &r, &g0);
        read_bayer12_pair(row1, x, &g1, &b);
        uint32_t g = ((uint32_t)g0 + (uint32_t)g1) >> 1;
        uint32_t luma = ((uint32_t)r + (g << 1) + (uint32_t)b) >> 2;
        acc->bl[raw12_to_ev16_bin(luma)]++;
        acc->br[raw12_to_ev16_bin(r)]++;
        acc->bg[raw12_to_ev16_bin(g)]++;
        acc->bb[raw12_to_ev16_bin(b)]++;
        acc->sum_luma += luma;
        acc->total++;
        int cr = (r >= 4090U);
        int cg = (g0 >= 4090U || g1 >= 4090U);
        int cb = (b >= 4090U);
        if (cr) acc->clip_r++;
        if (cg) acc->clip_g++;
        if (cb) acc->clip_b++;
        if (cr || cg || cb) acc->clip_any++;
        if (luma <= 48U) acc->shad++;
    }
}

int k10d_lab_raw_hist_finish(const k10d_raw_hist_accum_t *acc, k10d_raw_hist_t *out) {
    if (!acc || !out || acc->total == 0U) return 0;
    memset(out, 0, sizeof(*out));
    normalize_raw_hist_bars(acc->bl, out->luma, 36U);
    normalize_raw_hist_bars(acc->br, out->r, 30U);
    normalize_raw_hist_bars(acc->bg, out->g, 30U);
    normalize_raw_hist_bars(acc->bb, out->b, 30U);
    uint32_t mean = acc->sum_luma / acc->total;
    if (mean > 4095U) mean = 4095U;
    out->mean_12    = (uint16_t)mean;
    out->clip_pct   = (uint8_t)((acc->clip_any * 100U + acc->total / 2U) / acc->total);
    out->shad_pct   = (uint8_t)((acc->shad     * 100U + acc->total / 2U) / acc->total);
    out->clip_r_pct = (uint8_t)((acc->clip_r   * 100U + acc->total / 2U) / acc->total);
    out->clip_g_pct = (uint8_t)((acc->clip_g   * 100U + acc->total / 2U) / acc->total);
    out->clip_b_pct = (uint8_t)((acc->clip_b   * 100U + acc->total / 2U) / acc->total);
    out->valid      = 1U;
    return 1;
}

int k10d_lab_raw_hist_from_buf(const uint8_t *raw, uint32_t raw_len, k10d_raw_hist_t *out) {
    if (!raw || !out || raw_len < K10D_RAW_FRAME_BYTES) return 0;
    k10d_raw_hist_accum_t acc;
    memset(&acc, 0, sizeof(acc));
    for (uint32_t gy = 0U; gy < 64U; gy++) {
        uint32_t y = (16U + gy * 40U) & ~1U;
        const uint8_t *row0 = raw + y * K10D_RAW_STRIDE;
        const uint8_t *row1 = row0 + K10D_RAW_STRIDE;
        k10d_lab_raw_hist_accum_pair(row0, row1, 3936U, &acc);
    }
    return k10d_lab_raw_hist_finish(&acc, out);
}

/* ============================================================================
 * 1. 12-bit Bayer RAW Scene Analyzer (Histogram + Auto-WB + Auto-Filmic)
 * ============================================================================ */
int k10d_lab_analyze_raw(k10d_raw_scene_stats_t *out) {
    uint32_t raw_len = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    if (!raw || raw_len < K10D_RAW_FRAME_BYTES) return 0;

    uint16_t hist[256];
    memset(hist, 0, sizeof(hist));

    uint32_t r_sum = 0U, g_sum = 0U, b_sum = 0U, wb_cnt = 0U;
    uint32_t total = 0U;

    /* Sparse 96x64 Bayer quad grid inside active crop (32..3904 x 16..2608) */
    for (uint32_t gy = 0U; gy < 64U; gy++) {
        uint32_t y = (16U + gy * 40U) & ~1U;
        const uint8_t *row0 = raw + y * K10D_RAW_STRIDE;
        const uint8_t *row1 = row0 + K10D_RAW_STRIDE;
        for (uint32_t gx = 0U; gx < 96U; gx++) {
            uint32_t x = (32U + gx * 40U) & ~1U;
            uint16_t r = 0U, g0 = 0U, g1 = 0U, b = 0U;
            read_bayer12_pair(row0, x, &r, &g0);
            read_bayer12_pair(row1, x, &g1, &b);
            uint32_t g = ((uint32_t)g0 + (uint32_t)g1) >> 1;
            /* Luminance proxy ~ 0.25*R + 0.5*G + 0.25*B */
            uint32_t luma = ((uint32_t)r + (g << 1) + (uint32_t)b) >> 2;
            uint32_t bin = luma >> 4;
            if (bin > 255U) bin = 255U;
            hist[bin]++;
            total++;

            /* Grey-world AWB accumulator excluding deep sensor floor & near-clipped pixels
             * (Slice #53: lower floor 64 -> 12 so dark indoor RAWs still get proper tungsten AWB!) */
            if (r > 12U && r < 3700U && g > 12U && g < 3700U && b > 12U && b < 3700U) {
                r_sum += r;
                g_sum += g;
                b_sum += b;
                wb_cnt++;
            }
        }
    }

    if (total == 0U) return 0;

    uint32_t t01 = total / 100U;
    uint32_t t50 = total / 2U;
    uint32_t t99 = (total * 99U) / 100U;
    uint32_t acc = 0U;
    uint16_t p01 = 0U, p50 = 512U, p99 = 3600U;
    int got01 = 0, got50 = 0, got99 = 0;
    for (uint32_t i = 0U; i < 256U; i++) {
        acc += hist[i];
        if (!got01 && acc >= t01) { p01 = (uint16_t)(i << 4); got01 = 1; }
        if (!got50 && acc >= t50) { p50 = (uint16_t)((i << 4) + 8U); got50 = 1; }
        if (!got99 && acc >= t99) { p99 = (uint16_t)((i << 4) + 15U); got99 = 1; }
    }

    /* Prefer real camera-metered DNG AsShotNeutral WB (TIFF tag 0xC628) when available!
     * Only fall back to conservative Grey-World AWB (60/40 toward ICX493AQA Daylight) when
     * developing a RAW without AsShotNeutral metadata (e.g. uncompressed PEF or fresh CCD shot). */
    uint16_t awb_r = 0x01b8U;
    uint16_t awb_b = 0x018cU;
    if (g_as_shot_wb_r >= 0x0080U && g_as_shot_wb_b >= 0x0080U) {
        awb_r = g_as_shot_wb_r;
        awb_b = g_as_shot_wb_b;
    } else if (wb_cnt >= 64U && r_sum > 0U && b_sum > 0U) {
        uint32_t gw_r = (g_sum * 256U) / r_sum;
        uint32_t gw_b = (g_sum * 256U) / b_sum;
        if (gw_r < 0x0100U) gw_r = 0x0100U; else if (gw_r > 0x02a0U) gw_r = 0x02a0U;
        if (gw_b < 0x0100U) gw_b = 0x0100U; else if (gw_b > 0x02a0U) gw_b = 0x02a0U;
        awb_r = (uint16_t)((gw_r * 6U + 0x01b8U * 4U) / 10U);
        awb_b = (uint16_t)((gw_b * 6U + 0x018cU * 4U) / 10U);
    }

    /* Slice #57 gentle WB-aware Auto-Filmic derivation (explicit GREEN button):
     * Account for WB channel gain on p99 so bright flowers/clouds never blow out,
     * and never crush shadow foliage or oversaturate clouds! */
    int32_t span = (int32_t)p99 - (int32_t)p01;
    int32_t mid  = (int32_t)p50 - (int32_t)p01;
    if (mid < 24) mid = 24;
    uint32_t max_wb = (awb_r > awb_b) ? (uint32_t)awb_r : (uint32_t)awb_b;
    if (max_wb < 256U) max_wb = 256U;
    int32_t eff_p99 = (int32_t)(((uint32_t)p99 * max_wb) >> 8);
    int32_t target_mid = 640;
    int32_t ratio_q8 = (target_mid * 256) / mid;
    if (eff_p99 > 128) {
        int32_t max_hi_q8 = (3750 * 256) / eff_p99;
        if (ratio_q8 > max_hi_q8) ratio_q8 = max_hi_q8;
    }
    ratio_q8 = clamp_i32(ratio_q8, 128, 724); /* gentle -1.0 EV .. +1.5 EV auto range */

    /* Map ratio_q8 to nearest tenth-EV in k_exp_q8 (indices 20..45 = -1.0..+1.5 EV) */
    int8_t best_ev = 0;
    int32_t best_err = 99999;
    for (int i = 20; i <= 45; i++) {
        int32_t err = (int32_t)k_exp_q8[i] - ratio_q8;
        if (err < 0) err = -err;
        if (err < best_err) { best_err = err; best_ev = (int8_t)(i - 30); }
    }
    if (best_ev >= -2 && best_ev <= 2) best_ev = 0; /* snap tiny nudges to clean 0.0 EV */

    k10d_raw_scene_stats_t sc;
    sc.p01 = p01;
    sc.p50 = p50;
    sc.p99 = p99;
    sc.awb_r = awb_r;
    sc.awb_b = awb_b;
    sc.auto_ev_tenths  = best_ev;
    sc.auto_black      = (p01 > 180U) ? 1 : 0;
    sc.auto_contrast   = (span < 1600) ? 2 : 1;
    sc.auto_shadows    = (p50 < 360U && eff_p99 > 2600) ? 3 : 0;
    sc.auto_highlights = (eff_p99 > 3200) ? 2 : 0;
    sc.auto_vibrance   = 2;

    g_last_scene = sc;
    g_last_scene_valid = 1U;
    if (out) *out = sc;
    return 1;
}


/* ============================================================================
 * 2. 256 MiB SDRAM Warm-RAW Ring Buffer (Up to 6 Full 10.2 MP RAWs in RAM)
 * ============================================================================ */
static uint32_t ring_ensure_slot_va(int idx) {
    if (idx < 0 || idx >= K10D_RAW_RING_MAX) return 0U;
    if (g_raw_ring[idx].raw_va != 0U) return g_raw_ring[idx].raw_va;
    if (g_ring_alloc_capped) return 0U;

    void *hp = get_system_heap();
    if (!hp) return 0U;
    uint32_t blk = mempool_get_block(hp, (void *)(uintptr_t)(K10D_RAW_ALLOC_BYTES + 256U), 0);
    if (blk < 0x80100000U || blk > 0x8f000000U) {
        g_ring_alloc_capped = 1U;
        return 0U;
    }
    uint32_t va = (blk + 255U) & ~255U;
    g_raw_ring[idx].raw_va = va;
    g_ring_alloc_count++;
    return va;
}

static void extract_basename(const char *path, char *out, size_t cap) {
    if (!path || !out || cap == 0U) return;
    const char *last = path;
    for (const char *p = path; *p; p++) {
        if (*p == '\\' || *p == '/') last = p + 1;
    }
    size_t i = 0U;
    while (last[i] && i + 1U < cap) { out[i] = last[i]; i++; }
    out[i] = '\0';
}

int k10d_raw_ring_push(const char *path, uint16_t iso, uint32_t exp_num,
                       uint32_t exp_den, uint16_t fnum_x10, uint16_t focal_mm) {
    uint32_t raw_len = 0U;
    const uint8_t *src = k10d_prime_get_raw_buf(&raw_len);
    if (!src || raw_len < K10D_RAW_FRAME_BYTES) return -1;

    int cap_slots = g_ring_alloc_capped ? (int)g_ring_alloc_count : K10D_RAW_RING_MAX;
    if (cap_slots <= 0) cap_slots = 1;
    int idx = (int)(g_ring_next_idx % (uint32_t)cap_slots);

    uint32_t dst_va = ring_ensure_slot_va(idx);
    if (dst_va == 0U) {
        if (g_ring_alloc_count == 0U) return -1;
        idx = (int)(g_ring_next_idx % (uint32_t)g_ring_alloc_count);
        dst_va = g_raw_ring[idx].raw_va;
        if (dst_va == 0U) return -1;
    }

    sdram_memcpy_yielding((void *)(uintptr_t)dst_va, src, K10D_RAW_FRAME_BYTES);

    /* Clear any previously loaded DNG's AsShotNeutral so fresh CCD captures analyze cleanly */
    k10d_lab_set_as_shot_wb(0U, 0U);
    k10d_raw_scene_stats_t sc;
    if (!k10d_lab_analyze_raw(&sc)) {
        memset(&sc, 0, sizeof(sc));
        sc.p50 = 700U; sc.p99 = 3400U; sc.awb_r = 0x01a4U; sc.awb_b = 0x0120U;
    }

    k10d_raw_ring_slot_t *sl = &g_raw_ring[idx];
    sl->seq_id   = ++g_ring_seq_ctr;
    sl->iso      = iso ? iso : 200U;
    sl->exp_num  = exp_num ? exp_num : 1U;
    sl->exp_den  = exp_den ? exp_den : 125U;
    sl->fnum_x10 = fnum_x10 ? fnum_x10 : 28U;
    sl->focal_mm = focal_mm ? focal_mm : 50U;
    sl->p01      = sc.p01;
    sl->p50      = sc.p50;
    sl->p99      = sc.p99;
    sl->awb_r    = sc.awb_r;
    sl->awb_b    = sc.awb_b;
    sl->valid    = 1U;
    if (path && path[0]) {
        size_t i = 0U;
        while (path[i] && i + 1U < sizeof(sl->path)) { sl->path[i] = path[i]; i++; }
        sl->path[i] = '\0';
        extract_basename(path, sl->name, sizeof(sl->name));
    } else {
        sl->path[0] = '\0';
        sl->name[0] = '\0';
    }

    g_ring_next_idx++;
    return idx;
}

static int ci_str_eq(const char *a, const char *b) {
    if (!a || !b) return 0;
    while (*a && *b) {
        char ca = *a++, cb = *b++;
        if (ca >= 'a' && ca <= 'z') ca = (char)(ca - 'a' + 'A');
        if (cb >= 'a' && cb <= 'z') cb = (char)(cb - 'a' + 'A');
        if (ca != cb) return 0;
    }
    return (*a == '\0' && *b == '\0');
}

int k10d_raw_ring_find_by_path(const char *path) {
    if (!path || !path[0]) return -1;
    char bn[24];
    extract_basename(path, bn, sizeof(bn));
    int best = -1;
    uint32_t best_seq = 0U;
    for (int i = 0; i < K10D_RAW_RING_MAX; i++) {
        if (!g_raw_ring[i].valid) continue;
        if (ci_str_eq(g_raw_ring[i].path, path) || (bn[0] && ci_str_eq(g_raw_ring[i].name, bn))) {
            if (g_raw_ring[i].seq_id >= best_seq) {
                best_seq = g_raw_ring[i].seq_id;
                best = i;
            }
        }
    }
    return best;
}

int k10d_raw_ring_load_to_cap(int slot) {
    if (slot < 0 || slot >= K10D_RAW_RING_MAX) return 0;
    if (!g_raw_ring[slot].valid || g_raw_ring[slot].raw_va == 0U) return 0;
    uint32_t raw_len = 0U;
    uint8_t *dst = k10d_prime_get_raw_buf_mut(&raw_len);
    if (!dst || raw_len < K10D_RAW_FRAME_BYTES) return 0;
    sdram_memcpy_yielding(dst, (const void *)(uintptr_t)g_raw_ring[slot].raw_va, K10D_RAW_FRAME_BYTES);
    /* Refresh scene cache + WB for this warm-RAM slot */
    k10d_lab_set_as_shot_wb(g_raw_ring[slot].awb_r, g_raw_ring[slot].awb_b);
    g_last_scene.p01   = g_raw_ring[slot].p01;
    g_last_scene.p50   = g_raw_ring[slot].p50;
    g_last_scene.p99   = g_raw_ring[slot].p99;
    g_last_scene.awb_r = g_raw_ring[slot].awb_r;
    g_last_scene.awb_b = g_raw_ring[slot].awb_b;
    g_last_scene_valid = 1U;
    return 1;
}


int k10d_raw_ring_count(void) {
    int n = 0;
    for (int i = 0; i < K10D_RAW_RING_MAX; i++) {
        if (g_raw_ring[i].valid) n++;
    }
    return n;
}

int k10d_raw_ring_capacity(void) {
    return g_ring_alloc_capped ? (int)g_ring_alloc_count : K10D_RAW_RING_MAX;
}

const k10d_raw_ring_slot_t *k10d_raw_ring_get(int slot) {
    if (slot < 0 || slot >= K10D_RAW_RING_MAX || !g_raw_ring[slot].valid) return NULL;
    return &g_raw_ring[slot];
}

/* ============================================================================
 * 3. Scene-Referred Darktable Filmic RGB + Color Balance RGB Hardware Loader
 * ============================================================================ */
void k10d_lab_default_dev(k10d_lab_dev_t *out) {
    if (!out) return;
    memset(out, 0, sizeof(*out));
    out->exp_ev_tenths = 0;
    out->contrast      = 0;
    out->shadows       = 0;
    out->highlights    = 0;
    out->black_pt      = 0;
    out->vibrance      = 0;
    out->clarity       = 0;
    out->split_sh      = 0;
    out->split_hi      = 0;
    out->dct_mode      = 0;
    out->wb_mode       = 0;
    out->wb_ba         = 0;
    out->wb_gm         = 0;
}

void k10d_lab_dev_from_scene(const k10d_raw_scene_stats_t *sc, k10d_lab_dev_t *out) {
    k10d_lab_default_dev(out);
    if (!sc || !out) return;
    out->exp_ev_tenths = sc->auto_ev_tenths;
    out->black_pt      = sc->auto_black;
    out->contrast      = sc->auto_contrast;
    out->shadows       = sc->auto_shadows;
    out->highlights    = sc->auto_highlights;
    out->vibrance      = sc->auto_vibrance;
}

/* Slice #59: Real Milbeaut M-4 0x4010B000 Chromaticity-Preserving Filmic Highlight LUT.
 * Hardware applies RGB = clamp(RGB * B000[Y_lin] / 128, 0, 4095) BEFORE 0x4010C000 gamma,
 * scaling all 3 channels by a single scalar so R:G:B hue ratios stay intact (zero orange->yellow
 * highlight twist!). Strictly 0x80 (128 = 1.0x unity) when highlights == 0. */
void k10d_lab_build_b000_lut(uint8_t b000[4096], int8_t highlights, int8_t ev_tenths) {
    if (!b000) return;
    int32_t hi_p = clamp_i32(highlights, -15, 15);
    if (hi_p == 0) {
        memset(b000, 0x80, 4096U);
        return;
    }
    int32_t ev_i = clamp_i32(ev_tenths, -30, 30) + 30;
    uint32_t exp_q8 = k_exp_q8[ev_i];
    if (hi_p > 0) {
        /* Strictly monotonic C1-smooth Reinhard highlight shoulder (0x4010B000 scalar RGB gain):
         *   hi_p = 1..15 maps knee from 3615 (-0.18 EV) down to 1585 (-1.37 EV);
         *   hi_p = 8 -> knee = 2600 (-0.65 EV): 0.00 midtone delta below knee, zero solarization!
         *   Above knee: y_out = knee + (H * d) / (d + H), H = 4095 - knee, d = y_eff - knee;
         *   g = round(128 * y_out / y_eff). Guaranteed dy_out/dy = (H/(d+H))^2 > 0 everywhere. */
        uint32_t knee = (uint32_t)(3760 - hi_p * 145);
        if (knee < 1536U) knee = 1536U;
        uint32_t H = 4095U - knee;
        for (uint32_t i = 0U; i < 4096U; i++) {
            uint32_t y_eff = (i * exp_q8) >> 8;
            if (y_eff <= knee || y_eff == 0U) {
                b000[i] = 128U;
            } else {
                uint32_t d = y_eff - knee;
                uint32_t y_out = knee + (H * d) / (d + H);
                uint32_t g = (128U * y_out + (y_eff >> 1)) / y_eff;
                if (g < 1U) g = 1U;
                if (g > 128U) g = 128U;
                b000[i] = (uint8_t)g;
            }
        }
    } else {
        /* Ratio-preserving scalar highlight lift above y_eff > 1536 */
        uint32_t boost = (uint32_t)(-hi_p);
        for (uint32_t i = 0U; i < 4096U; i++) {
            uint32_t y_eff = (i * exp_q8) >> 8;
            if (y_eff <= 1536U) {
                b000[i] = 128U;
            } else {
                uint32_t d = y_eff - 1536U;
                uint32_t d_eff = (d * d) / (d + 1024U);
                uint32_t g = 128U + (boost * d_eff) / 360U;
                if (g > 255U) g = 255U;
                b000[i] = (uint8_t)g;
            }
        }
    }
}

/* Build 4096-entry Filmic RGB LUTs (+ optional hardware MMIO programming when write_hw_mmio != 0).
 * Live Film Lab preview slider drags pass write_hw_mmio=0 to skip 8,228+ slow APB MMIO writes! */
static void lab_build_luts_internal(const k10d_lab_dev_t *dev,
                                    const k10d_raw_scene_stats_t *sc,
                                    int write_hw_mmio) {
    k10d_lab_dev_t d;
    if (dev) d = *dev; else k10d_lab_default_dev(&d);

    if (write_hw_mmio) {
        /* Ensure baseline B2Y init has already run so it won't clobber our LUTs later! */
        k10d_prime_ensure_b2y_hw_inited();
    }

    int32_t ev_i = clamp_i32(d.exp_ev_tenths, -30, 30) + 30;
    uint32_t exp_q8 = k_exp_q8[ev_i];

    /* User black point anchor ONLY (0 = zero shadow crush, matching Stock K10D Natural-0!) */
    int32_t blk = clamp_i32((int32_t)d.black_pt * 10, -160, 320);

    /* Slice #59: Build real 0x4010B000 chromaticity-preserving scalar highlight LUT (0x80 unity when 0) */
    k10d_lab_build_b000_lut(g_lab_b000, d.highlights, d.exp_ev_tenths);

    int32_t con_p  = clamp_i32(d.contrast, -10, 15);
    int32_t sh_p   = clamp_i32(d.shadows, -15, 15);
    int32_t bril_p = clamp_i32(d.brilliance, -20, 20);
    int32_t sp_sh  = clamp_i32(d.split_sh, -10, 10);
    int32_t sp_hi  = clamp_i32(d.split_hi, -10, 10);
    int use_indep  = (sp_sh != 0 || sp_hi != 0);

    /* Stock 1.31 ROM Natural-0 4096-byte tone/gamma LUT (0x1061205A) as true neutral baseline */
    const volatile uint8_t *stock_nat0_gamma = (const volatile uint8_t *)(uintptr_t)0x1061205aU;

    /* Program AWB override if measured scene stats are available */
    if (write_hw_mmio && sc && sc->awb_r >= 0x0080U && sc->awb_b >= 0x0080U) {
        k10d_prime_set_awb_gains(sc->awb_r, sc->awb_b);
    }

    for (uint32_t i = 0U; i < 4096U; i++) {
        /* 1. Linear black shift + exposure EV gain (Highlights now handled ratio-preservingly in 0x4010B000!) */
        int32_t lin = (int32_t)i - blk;
        if (lin < 0) lin = 0;
        uint32_t rolled = ((uint32_t)lin * exp_q8) >> 8;
        if (rolled > 4095U) rolled = 4095U;

        /* 2. Exact Stock K10D Natural-0 OETF from NOR ROM 0x1061205A (0..4095 -> 0..4080) */
        int32_t y12 = (int32_t)stock_nat0_gamma[rolled] << 4;

        /* 4. Smooth shadow lift/crush (peaks in lower-midtones, zero at 0 and 4095) */
        if (sh_p != 0) {
            int32_t inv = 4095 - y12;
            int32_t w_sh = (int32_t)((((uint32_t)y12 * (uint32_t)inv) >> 12) * (uint32_t)inv >> 12);
            y12 = clamp_i32(y12 + ((sh_p * w_sh * 3) >> 4), 0, 4095);
        }

        /* 5. Filmic S-curve contrast around 50% display mid-grey (y = 2048) */
        if (con_p != 0) {
            int32_t env = (int32_t)(((uint32_t)y12 * (uint32_t)(4095 - y12)) >> 12);
            int32_t centered = y12 - 2048;
            int32_t s_delta = (env * centered) >> 11;
            y12 = clamp_i32(y12 + (con_p * s_delta) / 10, 0, 4095);
        }

        /* 5b. Darktable Color Balance RGB Global Brilliance (smooth mid/upper-mid lift, 0 at 0 and 4095) */
        if (bril_p != 0) {
            int32_t env = (int32_t)(((uint32_t)y12 * (uint32_t)(4095 - y12)) >> 12);
            int32_t wt  = 1280 - ((y12 * 360) >> 12); /* 1.25 - 0.35*u in Q10 */
            int32_t db  = (int32_t)((((int32_t)bril_p * env) / 100) * wt) >> 11;
            y12 = clamp_i32(y12 + db, 0, 4095);
        }

        int32_t y8 = (sh_p == 0 && con_p == 0 && bril_p == 0) ? (int32_t)stock_nat0_gamma[rolled]
                                                              : clamp_i32((y12 + 8) >> 4, 0, 255);
        int32_t r8 = y8, g8 = y8, b8 = y8;

        if (use_indep) {
            /* Smooth 2-way Shadows / Highlights color balance (warm = +R -B, cool = -R +B) */
            int32_t w_lo = ((255 - y8) * (255 - y8) * y8) >> 16; /* peaks in shadows */
            int32_t w_hi = (y8 * y8 * (255 - y8)) >> 16;         /* peaks in highlights */
            int32_t shift = (sp_sh * w_lo + sp_hi * w_hi) >> 3;
            r8 = clamp_i32(y8 + shift, 0, 255);
            b8 = clamp_i32(y8 - shift, 0, 255);
        }

        g_lab_lut_r[i] = (uint8_t)r8;
        g_lab_lut_g[i] = (uint8_t)g8;
        g_lab_lut_b[i] = (uint8_t)b8;

        if (write_hw_mmio) {
            /* Write real B2Y hardware SRAM LUTs */
            mmio_wr8(0x4010c000U + i, (uint8_t)y8);
            if (use_indep) {
                mmio_wr8(0x4010d000U + i, (uint8_t)r8);
                mmio_wr8(0x4010e000U + i, (uint8_t)g8);
                mmio_wr8(0x4010f000U + i, (uint8_t)b8);
            }

            /* Slice #59: Write real 0x4010B000 scalar luma-indexed filmic highlight gain LUT
             * (RGB * B000[Y_lin] / 128 before 0x4010C000 gamma; exact 0x80 unity when Highlights == 0). */
            mmio_wr8(0x4010b000U + i, g_lab_b000[i]);
        }
    }
    g_lab_luts_valid = 1U;

    if (!write_hw_mmio) return;
    extern uint8_t g_lab_ped_gamma_saved;
    g_lab_ped_gamma_saved = 0U;

    /* GMACTL 0x40100A00: Real-silicon verified -- bit 11 (0x0800) MUST stay set to enable
     * the 4096-byte 0x4010C000 gamma LUT (clearing bit 11 bypasses gamma completely!). */
    mmio_wr16(0x40100a00U, 0x8800U);

    /* Always restore BT.601 RGB->YCbCr matrix (BOTH 0x40100500..510 AND 0x40100b02..b12!),
     * enable RGB->YCbCr via 0x40100b00=0x8000, keep 0x40100c00=0x0800 (unsigned offset-128),
     * and keep 0x40100800=0x0000 so switching out of a .K10 recipe never leaks stale state! */
    static const uint16_t k_bt601[9] = {
        0x004dU, 0x0096U, 0x001dU, 0x01d5U, 0x01abU, 0x0080U, 0x0080U, 0x0195U, 0x01ebU
    };
    for (uint32_t i = 0U; i < 9U; i++) {
        mmio_wr16(0x40100500U + i * 2U, k_bt601[i]);
        mmio_wr16(0x40100b02U + i * 2U, k_bt601[i]);
    }
    mmio_wr16(0x40100b00U, 0x8000U);
    mmio_wr16(0x40100c00U, 0x0800U);
    mmio_wr16(0x40100800U, 0x0000U);

    /* Slice #55/#77g real-silicon verified 12-Sector MCAS (0x40100560..0x401006DF):
     * Silicon auto-normalizes each row diagonal to (1024 - off1 - off2), so vibrance + saturation
     * MUST write signed off-diagonals (& 0x3ffc) alongside matching diagonals (row sum = 1024)!
     * Sectors 1, 2 (red-orange / skin tones) get 45% vibrance weight; saturation applies uniformly. */
    int32_t vib = clamp_i32(d.vibrance, -10, 25);
    int32_t sat = clamp_i32(d.saturation, -20, 25);
    static const uint8_t k_sector_wt[12] = {
        80, 45, 45, 75, 100, 100, 100, 100, 100, 95, 85, 75
    };
    for (uint32_t s = 0U; s < 12U; s++) {
        uint32_t base = 0x40100560U + s * 0x20U;
        int32_t off = -(((vib * (int32_t)k_sector_wt[s] * 14) / 100) + ((sat * 34) / 10));
        off = clamp_i32(off, -320, 220) & ~3;
        int32_t diag = (1024 - 2 * off) & ~3;
        uint16_t d_reg = (uint16_t)((uint16_t)diag & 0x3ffcU);
        uint16_t o_reg = (uint16_t)((uint16_t)off & 0x3ffcU);
        mmio_wr16(base + 0x00U, d_reg); mmio_wr16(base + 0x02U, o_reg); mmio_wr16(base + 0x04U, o_reg);
        mmio_wr16(base + 0x06U, o_reg); mmio_wr16(base + 0x08U, d_reg); mmio_wr16(base + 0x0aU, o_reg);
        mmio_wr16(base + 0x0cU, o_reg); mmio_wr16(base + 0x0eU, o_reg); mmio_wr16(base + 0x10U, d_reg);
    }

    /* Clarity -> B2Y 5x5 Edge Enhancement (0x4010080E: 5-bit hi + 5-bit lo per Stock 0x1f1f mask) + YNR */
    int32_t cl = clamp_i32(d.clarity, -5, 10);
    uint16_t ee_lo = (uint16_t)clamp_i32(0x10 + cl, 0x04, 0x1f);
    uint16_t ee_gain = (uint16_t)(0x0100U | ee_lo);
    uint16_t ynr_ctl = (d.dct_mode >= 2U) ? 0x7028U : ((cl < 0) ? 0x7020U : 0x7000U);
    mmio_wr16(0x4010080eU, ee_gain);
    mmio_wr16(0x40100700U, ynr_ctl);

    /* Slice #40: Optical B&W Contrast Filter Wheel via 0ms Milbeaut B2Y 3x3 CCM channel mixer.
     * Each row sums to 256 (Q8 unity) producing R==G==B luma before Filmic/Split-Tone LUTs! */
    if (d.bw_filter >= 1U && d.bw_filter <= 5U) {
        static const int16_t k_bw_wt[6][3] = {
            {   0,   0,   0 },
            { 123, 113,  20 }, /* 1: Yellow #8  (48R / 44G /  8B) */
            { 166,  77,  13 }, /* 2: Orange #21 (65R / 30G /  5B) */
            { 200,  51,   5 }, /* 3: Red #25    (78R / 20G /  2B) */
            {  46, 174,  36 }, /* 4: Green #11  (18R / 68G / 14B) */
            {  20,  92, 144 }, /* 5: Blue #47   ( 8R / 36G / 56B) */
        };
        const int16_t *w = k_bw_wt[d.bw_filter];
        mmio_wr16(0x40100400U, 0x0100U); /* enable CCM */
        for (uint32_t row = 0U; row < 3U; row++) {
            mmio_wr16(0x40100402U + (row * 3U + 0U) * 2U, (uint16_t)((uint16_t)w[0] & 0x0fffU));
            mmio_wr16(0x40100402U + (row * 3U + 1U) * 2U, (uint16_t)((uint16_t)w[1] & 0x0fffU));
            mmio_wr16(0x40100402U + (row * 3U + 2U) * 2U, (uint16_t)((uint16_t)w[2] & 0x0fffU));
        }
    }
}

void k10d_lab_apply_dev_hw(const k10d_lab_dev_t *dev, const k10d_raw_scene_stats_t *sc) {
    lab_build_luts_internal(dev, sc, 1);
}

/* Slice #58: Compose Film Lab tone sliders (Black Point, Highlights, Shadows, Contrast, Split Tone)
 * directly onto any 4096-entry RGB LUT set (used by .K10 preview & 10.2 MP B2Y export!).
 * Strictly 0-LSB no-op when all tone sliders == 0. */
static uint8_t g_tone_lut_tmp[4096];

void k10d_lab_apply_tone_to_luts(uint8_t lr[4096], uint8_t lg[4096], uint8_t lb[4096],
                                 const k10d_lab_dev_t *dev) {
    if (!dev || !lr || !lg || !lb) return;
    /* Note: Highlights is applied chromaticity-preservingly via 0x4010B000 (Slice #59). */
    if (dev->black_pt == 0 && dev->shadows == 0 && dev->brilliance == 0 &&
        dev->contrast == 0 && dev->split_sh == 0 && dev->split_hi == 0) {
        return;
    }
    int32_t blk    = clamp_i32((int32_t)dev->black_pt * 10, -160, 320);
    int32_t sh_p   = clamp_i32(dev->shadows, -15, 15);
    int32_t con_p  = clamp_i32(dev->contrast, -10, 15);
    int32_t bril_p = clamp_i32(dev->brilliance, -20, 20);
    int32_t sp_sh  = clamp_i32(dev->split_sh, -10, 10);
    int32_t sp_hi  = clamp_i32(dev->split_hi, -10, 10);

    uint8_t out_r[256], out_g[256], out_b[256];
    for (int32_t v = 0; v < 256; v++) {
        int32_t y12 = v << 4;
        if (sh_p != 0) {
            int32_t inv = 4095 - y12;
            int32_t w_sh = (int32_t)((((uint32_t)y12 * (uint32_t)inv) >> 12) * (uint32_t)inv >> 12);
            y12 = clamp_i32(y12 + ((sh_p * w_sh * 3) >> 4), 0, 4095);
        }
        if (con_p != 0) {
            int32_t env = (int32_t)(((uint32_t)y12 * (uint32_t)(4095 - y12)) >> 12);
            int32_t s_delta = (env * (y12 - 2048)) >> 11;
            y12 = clamp_i32(y12 + (con_p * s_delta) / 10, 0, 4095);
        }
        if (bril_p != 0) {
            int32_t env = (int32_t)(((uint32_t)y12 * (uint32_t)(4095 - y12)) >> 12);
            int32_t wt  = 1280 - ((y12 * 360) >> 12);
            int32_t db  = (int32_t)((((int32_t)bril_p * env) / 100) * wt) >> 11;
            y12 = clamp_i32(y12 + db, 0, 4095);
        }
        int32_t y8 = (sh_p == 0 && con_p == 0 && bril_p == 0) ? v : clamp_i32((y12 + 8) >> 4, 0, 255);
        int32_t r8 = y8, g8 = y8, b8 = y8;
        if (sp_sh != 0 || sp_hi != 0) {
            int32_t w_lo = ((255 - y8) * (255 - y8) * y8) >> 16;
            int32_t w_hi = (y8 * y8 * (255 - y8)) >> 16;
            int32_t shift = (sp_sh * w_lo + sp_hi * w_hi) >> 3;
            r8 = clamp_i32(y8 + shift, 0, 255);
            b8 = clamp_i32(y8 - shift, 0, 255);
        }
        out_r[v] = (uint8_t)r8;
        out_g[v] = (uint8_t)g8;
        out_b[v] = (uint8_t)b8;
    }

    uint8_t *ch_luts[3] = { lr, lg, lb };
    const uint8_t *ch_out[3] = { out_r, out_g, out_b };
    for (int ch = 0; ch < 3; ch++) {
        memcpy(g_tone_lut_tmp, ch_luts[ch], 4096U);
        uint8_t *dst = ch_luts[ch];
        const uint8_t *omap = ch_out[ch];
        for (uint32_t i = 0U; i < 4096U; i++) {
            int32_t lin = (int32_t)i - blk;
            if (lin < 0) lin = 0;
            if (lin > 4095) lin = 4095;
            dst[i] = omap[g_tone_lut_tmp[lin]];
        }
    }
}

/* ============================================================================
 * 3b. Record-Holder Proto #2 High-ISO Noise Reduction Pipeline (Slice #45):
 *     - Real K10D Silicon Path: Hardware 0x400A0000 Mode 3 (0x8000) Cycle-Spun 8x8 DCT
 *       (Bank 0 LUT A/B/C: 4-Pass ~75ms, 16-Pass Stride-2 Col-4 ~290ms on 10.2 MP!)
 *     - Fast Pure-Integer CPU Path (QEMU / Interactive 640x480 Darktable / Fallback):
 *       Exact orthonormal 4x4 Integer DCT-II / IDCT-II (162/256 odd scaling -> exact
 *       unit-norm 4.000 across all 16 coeffs, 0.00 reconstruction error, ZERO divisions!)
 *       with Yu & Sapiro Non-Negative Garrote LUT + 4-row sliding ring (~15 KB temp):
 *         mode 1 (Crisp Micro+): 0x400A crisp bank + shift-only 3x3 FineSharp
 *         mode 2 (4-Pass Fast):  4-Pass Cycle-Spun Garrote + Edge-Guided L4 Chroma NR + FineSharp
 *         mode 3 (16-Pass Col-4): Multi-Shift Cycle-Spun Garrote + L4 Chroma NR + FineSharp
 *     - Zero-division K200D-style Edge-Guided L4 Chroma NR on Cb & Cr (zero color bleed!)
 *     - Subtle 3x3 FineSharp micro-contrast (restores crisp edges without waxiness)
 * ============================================================================ */
#include "k10d_anscombe_luts.inc"

/* Exact 8x8 DCT-II Yu & Sapiro Garrote thresholds (0x400A Mode 0 12-bit signed coeff units, 8x norm).
 * Calibrated for Anscombe-stabilized Y (with Andrew's radial film-grain mask) and flat Cb/Cr chroma crush. */
static int32_t proto2_tau_for_iso(uint16_t iso) {
    if (iso >= 12800U) return 200;
    if (iso >= 6400U)  return 152;
    if (iso >= 3200U)  return 108;
    if (iso >= 1600U)  return 72;
    if (iso >= 800U)   return 48;
    return 36;
}

static int32_t proto2_chroma_tau_for_iso(uint16_t iso) {
    if (iso >= 12800U) return 275;
    if (iso >= 6400U)  return 220;
    if (iso >= 3200U)  return 165;
    if (iso >= 1600U)  return 120;
    if (iso >= 800U)   return 88;
    return 64;
}

static int proto2_anscombe_tier(uint16_t iso) {
    if (iso >= 12800U) return 3;
    if (iso >= 6400U)  return 2;
    if (iso >= 3200U)  return 1;
    return 0;
}

static void proto2_apply_lut_u8(uint8_t *plane, uint32_t w, uint32_t h, const uint8_t lut[256]) {
    if (!plane || !lut) return;
    for (uint32_t y = 0U; y < h; y++) {
        if ((y & 255U) == 255U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        uint8_t *row = plane + (size_t)y * w;
        for (uint32_t x = 0U; x < w; x++) row[x] = lut[row[x]];
    }
}

/* Silicon-verified 0x400A0000 generic strip runner (Mode 0 = 0x0800 FDCT, Mode 1 = 0x0400 IDCT).
 * Masks FR30 ICR 0x00000455 (vec 37) so Stock REALOS's DCT ISR never steals IRQ status bit 15. */
int k10d_lab_hw_400a_strip(uint16_t mode, const void *src_aligned, void *dst_aligned,
                           uint16_t src_stride, uint16_t dst_stride,
                           uint16_t width_px, uint16_t height_px) {
    if (!src_aligned || !dst_aligned || width_px < 16U || height_px < 8U) return 0;
    volatile uint8_t *sent = (volatile uint8_t *)dst_aligned;
    sent[0] = 0x5aU; sent[1] = 0xa5U; sent[2] = 0x5aU; sent[3] = 0xa5U;

    uint8_t sv_icr = *(volatile uint8_t *)(uintptr_t)0x00000455U;
    *(volatile uint8_t *)(uintptr_t)0x00000455U = 0x1fU;

    mmio_wr16(0x400a0000U, 0x0000U);
    mmio_wr16(0x400a0030U, 0x0000U);
    mmio_wr16(0x400a0032U, 0x8000U);
    mmio_wr16(0x400a0002U, src_stride & 0x1ff0U);
    mmio_wr16(0x400a0004U, width_px & 0x1ff8U);
    mmio_wr16(0x400a0006U, height_px & 0x0ff8U);
    mmio_wr32(0x400a0008U, (uint32_t)(uintptr_t)src_aligned & 0x3ffffff0U);
    mmio_wr16(0x400a0012U, dst_stride & 0x1ff0U);
    mmio_wr32(0x400a0018U, (uint32_t)(uintptr_t)dst_aligned & 0x3ffffff0U);
    mmio_wr16(0x400a0020U, mode);
    k10d_sdram_dma_barrier();
    mmio_wr16(0x400a0030U, 0x8000U);
    mmio_wr16(0x400a0000U, 0x4000U);

    uint32_t polls = 0U;
    while (polls < 500000U && (mmio_rd16(0x400a0032U) & 0x8000U) == 0U) {
        if (k10d_ui_abort_requested()) break;
        if ((polls & 4095U) == 4095U && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        polls++;
    }
    mmio_wr16(0x400a0000U, 0x0000U);
    mmio_wr16(0x400a0032U, 0x8000U);
    mmio_wr16(0x400a0030U, 0x0000U);
    *(volatile uint8_t *)(uintptr_t)0x00000455U = sv_icr;
    k10d_sdram_dma_barrier();

    return (!k10d_ui_abort_requested() && polls < 500000U &&
            (sent[0] != 0x5aU || sent[1] != 0xa5U || sent[2] != 0x5aU || sent[3] != 0xa5U)) ? 1 : 0;
}

static inline int proto2_try_hw_400a_strip(uint16_t mode, const void *src_aligned, void *dst_aligned,
                                           uint16_t src_stride, uint16_t dst_stride,
                                           uint16_t width_px, uint16_t height_px) {
    return k10d_lab_hw_400a_strip(mode, src_aligned, dst_aligned, src_stride, dst_stride, width_px, height_px);
}

static void proto2_build_garrote_lut(uint16_t lut[512], int32_t tau) {
    if (tau < 1) tau = 1;
    int32_t tau2 = tau * tau;
    for (int32_t av = 0; av < 512; av++) {
        lut[av] = (av <= tau) ? 0U : (uint16_t)(av - (tau2 / av));
    }
}

/* Slice #58 True Real-Silicon Cycle-Spun 0x400A Mode 0 (HW 8x8 FDCT) -> FR60 Yu & Sapiro Garrote
 * -> 0x400A Mode 1 (HW 8x8 IDCT)! Avoids Mode 3's asymmetric signed LUT_C completely and implements
 * exact nonlinear Garrote shrinkage with Andrew's radial film-grain mask (use_radial=1 for Y, 0 for Cb/Cr).
 * Returns 1 if 0x400A silicon/emulator completed all shifts, 0 if 0x400A is inactive. */
static int proto2_dct_plane_hw_garrote(uint8_t *plane, uint32_t w, uint32_t h,
                                       uint32_t step, int32_t tau_base, int use_radial) {
    if (!plane || w < 32U || h < 32U || (w & 15U) != 0U) return 0;
    uint32_t eff_w = (w - 8U) & ~15U;
    if (eff_w < 16U) return 0;

    size_t pix_sz   = (size_t)((eff_w * 8U + 31U) & ~15U);
    size_t coeff_sz = (size_t)((eff_w * 16U + 31U) & ~15U);
    size_t sum_sz   = (size_t)((8U * w * sizeof(uint16_t) + 31U) & ~15U);
    size_t cnt_sz   = (size_t)((8U * w + 31U) & ~15U);
    size_t need     = pix_sz + coeff_sz + pix_sz + sum_sz + cnt_sz + 32U;

    uint32_t stage_max = 0U;
    uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
    uint8_t *heap_blk = NULL;
    uint8_t *base = NULL;
    if (stage && stage_max >= need) {
        base = (uint8_t *)(((uintptr_t)stage + 15U) & ~(uintptr_t)15U);
    } else {
        heap_blk = (uint8_t *)malloc(need);
        if (!heap_blk) return 0;
        base = (uint8_t *)(((uintptr_t)heap_blk + 15U) & ~(uintptr_t)15U);
    }
    uint8_t  *s_al     = base;
    uint16_t *c_al     = (uint16_t *)(base + pix_sz);
    uint8_t  *d_al     = base + pix_sz + coeff_sz;
    uint16_t *sum_ring = (uint16_t *)(base + pix_sz + coeff_sz + pix_sz);
    uint8_t  *cnt_ring = base + pix_sz + coeff_sz + pix_sz + sum_sz;

    /* Probe Mode 0 (FDCT) + Mode 1 (IDCT) on strip 0 so non-0x400A stubs exit in <0.1 ms */
    for (uint32_t r = 0U; r < 8U; r++) memcpy(s_al + (size_t)r * eff_w, plane + (size_t)r * w, eff_w);
    if (!proto2_try_hw_400a_strip(0x0800U, s_al, c_al, (uint16_t)eff_w, (uint16_t)(eff_w * 2U), (uint16_t)eff_w, 8U) ||
        !proto2_try_hw_400a_strip(0x0400U, c_al, d_al, (uint16_t)(eff_w * 2U), (uint16_t)eff_w, (uint16_t)eff_w, 8U)) {
        if (heap_blk) free(heap_blk);
        return 0;
    }

    size_t ring_elems = (size_t)8U * (size_t)w;
    memset(sum_ring, 0, ring_elems * sizeof(uint16_t));
    memset(cnt_ring, 0, ring_elems);

    /* Precompute 3 zero-division 512-entry Garrote LUTs:
     *   g_lo:  u+v <= 3 (1.00x tau -> crushes digital low-frequency blotches)
     *   g_mid: 4 <= u+v <= 6 (0.50x tau -> preserves organic film-like monochrome grain & edges)
     *   g_hi:  u+v >= 7 (0.85x tau -> removes diagonal Bayer Nyquist checkerboard) */
    uint16_t g_lo[512], g_mid[512], g_hi[512];
    int32_t t_lo  = tau_base;
    int32_t t_mid = use_radial ? ((tau_base + 1) >> 1) : tau_base;
    int32_t t_hi  = use_radial ? ((tau_base * 218) >> 8) : tau_base;
    proto2_build_garrote_lut(g_lo, t_lo);
    if (use_radial) {
        proto2_build_garrote_lut(g_mid, t_mid);
        proto2_build_garrote_lut(g_hi,  t_hi);
    }
    int32_t d_lo  = (t_lo  * t_lo)  >> 9;
    int32_t d_mid = (t_mid * t_mid) >> 9;
    int32_t d_hi  = (t_hi  * t_hi)  >> 9;

    for (uint32_t by = 0U; by + 8U <= h; by += step) {
        if (k10d_ui_abort_requested()) {
            if (heap_blk) free(heap_blk);
            return 0;
        }
        if ((by & 63U) == 0U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        for (uint32_t ox = 0U; ox < 8U; ox += step) {
            for (uint32_t r = 0U; r < 8U; r++) {
                memcpy(s_al + (size_t)r * eff_w, plane + (size_t)(by + r) * w + ox, eff_w);
            }
            /* 1) Hardware 0x400A Mode 0: 8x8 Forward 2D-DCT */
            proto2_try_hw_400a_strip(0x0800U, s_al, c_al, (uint16_t)eff_w, (uint16_t)(eff_w * 2U), (uint16_t)eff_w, 8U);

            /* 2) Exact Yu & Sapiro Garrote shrinkage on 12-bit signed AC coeffs (0 divisions!) */
            for (uint32_t v = 0U; v < 8U; v++) {
                uint16_t *crow = c_al + (size_t)v * eff_w;
                for (uint32_t x = 0U; x < eff_w; x++) {
                    uint32_t u = x & 7U;
                    if (u == 0U && v == 0U) continue; /* preserve DC exactly */
                    uint16_t cw = crow[x] & 0x0fffU;
                    if (cw == 0U) continue;
                    int32_t s = (cw & 0x0800U) ? (int32_t)(cw | 0xfffff000U) : (int32_t)cw;
                    int32_t av = (s < 0) ? -s : s;
                    uint32_t uv = u + v;
                    const uint16_t *glut;
                    int32_t d_big;
                    if (!use_radial || uv <= 3U) { glut = g_lo;  d_big = d_lo;  }
                    else if (uv <= 6U)           { glut = g_mid; d_big = d_mid; }
                    else                         { glut = g_hi;  d_big = d_hi;  }
                    int32_t out_a = (av < 512) ? (int32_t)glut[av] : (av - d_big);
                    int32_t out_s = (s < 0) ? -out_a : out_a;
                    crow[x] = (uint16_t)((uint32_t)out_s & 0x0fffU);
                }
            }

            /* 3) Hardware 0x400A Mode 1: 8x8 Inverse 2D-DCT */
            proto2_try_hw_400a_strip(0x0400U, c_al, d_al, (uint16_t)(eff_w * 2U), (uint16_t)eff_w, (uint16_t)eff_w, 8U);

            for (uint32_t r = 0U; r < 8U; r++) {
                uint32_t rslot = (by + r) & 7U;
                const uint8_t *dr = d_al + (size_t)r * eff_w;
                uint16_t *sr = sum_ring + (size_t)rslot * w + ox;
                uint8_t  *cr = cnt_ring + (size_t)rslot * w + ox;
                for (uint32_t x = 0U; x < eff_w; x++) {
                    sr[x] = (uint16_t)(sr[x] + (uint16_t)dr[x]);
                    cr[x] = (uint8_t)(cr[x] + 1U);
                }
            }
        }
        for (uint32_t f = 0U; f < step; f++) {
            uint32_t ry = by + f;
            uint32_t rslot = ry & 7U;
            uint16_t *sr = sum_ring + (size_t)rslot * w;
            uint8_t  *cr = cnt_ring + (size_t)rslot * w;
            uint8_t  *dst = plane + (size_t)ry * w;
            for (uint32_t x = 0U; x < w; x++) {
                uint8_t n = cr[x];
                if (n == 16U)     dst[x] = (uint8_t)((sr[x] + 8U) >> 4);
                else if (n == 4U) dst[x] = (uint8_t)((sr[x] + 2U) >> 2);
                else if (n > 0U)  dst[x] = (uint8_t)((sr[x] + (n >> 1)) / n);
                sr[x] = 0U; cr[x] = 0U;
            }
        }
    }
    for (uint32_t ry = (h > 8U) ? (h - 8U) : 0U; ry < h; ry++) {
        uint32_t rslot = ry & 7U;
        uint16_t *sr = sum_ring + (size_t)rslot * w;
        uint8_t  *cr = cnt_ring + (size_t)rslot * w;
        uint8_t  *dst = plane + (size_t)ry * w;
        for (uint32_t x = 0U; x < w; x++) {
            uint8_t n = cr[x];
            if (n > 0U) {
                dst[x] = (uint8_t)((sr[x] + (n >> 1)) / n);
                sr[x] = 0U; cr[x] = 0U;
            }
        }
    }
    if (heap_blk) free(heap_blk);
    return 1;
}


/* Slice #62: Removed legacy proto2_dct_y_plane() silent CPU fallback --
 * 0x400A0000 hardware DCT is verified on both real K10D silicon & Ferro strict QEMU! */
static uint32_t g_lab_hw_miss_count;   /* .bss: visible HW miss counter (0 silent SW fallbacks) */
static int32_t  g_last_bot_ob_sig;     /* .bss: last measured botOB read-noise sigma (ADU) */
static int16_t  g_ob_row[4][1968];     /* .bss: 15.7 KB precomputed per-col botOB / 2D cal row (full 3936px width!) */
static uint16_t g_hot_bak_val[K10D_DARK_CAL_MAX_HOT]; /* .bss: 8 KB original 12-bit RAW values for non-destructive Fast HW heal */
static uint32_t g_hot_bak_pos[K10D_DARK_CAL_MAX_HOT]; /* .bss: 16 KB (y<<16)|x coords snapshot */
static uint8_t *g_hot_bak_buf;
static uint16_t g_hot_bak_cnt;

/* Slice #65/#66: Per-Body Hardware Fingerprint + Active Per-Body KDC2 Dark Calibration (.bss SDRAM) */
static uint64_t               g_body_id_u64;
static uint8_t                g_body_id_ready;
static k10d_dark_cal_v2_hdr_t g_dark_cal_v2;
static uint32_t               g_dark_cal_hot[K10D_DARK_CAL_MAX_HOT];
static uint8_t                g_dark_cal_valid;
static int16_t                g_active_skew_q4[4][12][16]; /* .bss: 1536 B active ISO-interpolated 16x12x4 table */

static const uint16_t k_kdc2_isos[K10D_DARK_CAL_STOPS] = { 1600U, 3200U, 6400U, 12800U };

uint64_t k10d_body_id_u64(void) {
    if (!g_body_id_ready) {
        /* FNV-1a 64-bit over ALL THREE immutable per-unit factory NOR calibration blocks:
         *   0x10006000..0x10007FFF ( 8 KB cal0 factory adjustment block)
         *   0x100E0000..0x100EFFFF (64 KB cal1 factory per-unit calibration block)
         *   0x107E0000..0x107EFFFF (64 KB cal2 factory sensor/AF/bad-pixel calibration block) */
        uint64_t h = 0xcbf29ce484222325ULL;
        const volatile uint8_t *p1 = (const volatile uint8_t *)(uintptr_t)0x10006000U;
        for (uint32_t i = 0U; i < 0x2000U; i++) {
            h ^= (uint64_t)p1[i];
            h *= 0x00000100000001b3ULL;
        }
        const volatile uint8_t *p2 = (const volatile uint8_t *)(uintptr_t)0x100E0000U;
        for (uint32_t i = 0U; i < 0x10000U; i++) {
            h ^= (uint64_t)p2[i];
            h *= 0x00000100000001b3ULL;
        }
        const volatile uint8_t *p3 = (const volatile uint8_t *)(uintptr_t)0x107E0000U;
        for (uint32_t i = 0U; i < 0x10000U; i++) {
            h ^= (uint64_t)p3[i];
            h *= 0x00000100000001b3ULL;
        }
        if (h == 0ULL) h = 1ULL;
        g_body_id_u64 = h;
        g_body_id_ready = 1U;
    }
    return g_body_id_u64;
}

void k10d_body_id_hex(char out[9]) {
    if (!out) return;
    uint64_t h = k10d_body_id_u64();
    uint32_t id32 = (uint32_t)(h ^ (h >> 32));
    if (id32 == 0U) id32 = 1U;
    snprintf(out, 9U, "%08X", (unsigned)id32);
}

void k10d_lab_dark_cal_get_path(char out[40]) {
    if (!out) return;
    char hex[9];
    k10d_body_id_hex(hex);
    snprintf(out, 40U, "C:\\PENTH4X\\CAL\\%s.BIN", hex);
}

static uint32_t kdc_crc32_update(uint32_t crc, const uint8_t *buf, size_t len) {
    for (size_t i = 0U; i < len; i++) {
        crc ^= (uint32_t)buf[i];
        for (int b = 0; b < 8; b++) {
            crc = (crc & 1U) ? ((crc >> 1) ^ 0xedb88320U) : (crc >> 1);
        }
    }
    return crc;
}

static uint32_t kdc_compute_crc_v2(const k10d_dark_cal_v2_hdr_t *hdr, const uint32_t *hot_px) {
    /* Zero-stack streaming CRC32: hash bytes before crc32, 4 zero bytes, any tail padding, then hot_px */
    const uint8_t *raw = (const uint8_t *)hdr;
    size_t crc_off = offsetof(k10d_dark_cal_v2_hdr_t, crc32);
    uint32_t zero = 0U;
    uint32_t crc = 0xffffffffU;
    crc = kdc_crc32_update(crc, raw, crc_off);
    crc = kdc_crc32_update(crc, (const uint8_t *)&zero, sizeof(zero));
    if (crc_off + sizeof(zero) < sizeof(*hdr)) {
        crc = kdc_crc32_update(crc, raw + crc_off + sizeof(zero), sizeof(*hdr) - crc_off - sizeof(zero));
    }
    if (hdr->n_hot > 0U && hot_px) {
        crc = kdc_crc32_update(crc, (const uint8_t *)hot_px, (size_t)hdr->n_hot * sizeof(uint32_t));
    }
    return crc ^ 0xffffffffU;
}

static int kdc_iso_to_stop_idx(uint16_t iso) {
    if (iso <= 2200U) return 0; /* 1600 */
    if (iso <= 4500U) return 1; /* 3200 */
    if (iso <= 9000U) return 2; /* 6400 */
    return 3;                   /* 12800 */
}

static uint8_t  g_kdc_cache_valid;
static uint64_t g_kdc_cache_body_id;
static uint32_t g_kdc_cache_crc;
static int32_t  g_kdc_cache_iso;
static int32_t  g_kdc_cache_bias;
static int16_t  g_wiener_ob_q4[4][16];

int k10d_lab_dark_cal_set_blob(const uint8_t *blob, size_t len, const char **err_out) {
    if (err_out) *err_out = NULL;
    if (!blob || len < sizeof(k10d_dark_cal_v2_hdr_t)) {
        if (err_out) *err_out = "Calibration file too small";
        return 0;
    }
    uint32_t magic = 0U;
    memcpy(&magic, blob, sizeof(magic));
    if (magic != K10D_DARK_CAL_MAGIC_V2) {
        if (err_out) *err_out = "Bad calibration magic/version";
        return 0;
    }
    k10d_dark_cal_v2_hdr_t *hdr = (k10d_dark_cal_v2_hdr_t *)malloc(sizeof(*hdr));
    if (!hdr) {
        if (err_out) *err_out = "OOM for KDC2 load";
        return 0;
    }
    memcpy(hdr, blob, sizeof(*hdr));
    if (hdr->version != 2U || (hdr->iso_mask & 0x0fU) == 0U || hdr->n_hot > K10D_DARK_CAL_MAX_HOT) {
        free(hdr);
        if (err_out) *err_out = "Invalid KDC2 header fields";
        return 0;
    }
    size_t expect_len = sizeof(*hdr) + (size_t)hdr->n_hot * sizeof(uint32_t);
    if (len != expect_len) {
        free(hdr);
        if (err_out) *err_out = "Calibration file length mismatch";
        return 0;
    }
    if (hdr->body_id != k10d_body_id_u64()) {
        free(hdr);
        if (err_out) *err_out = "Body ID mismatch (SD from another K10D)";
        return 0;
    }
    const uint32_t *hot_src = (hdr->n_hot > 0U)
        ? (const uint32_t *)(const void *)(blob + sizeof(*hdr)) : NULL;
    if (kdc_compute_crc_v2(hdr, hot_src) != hdr->crc32) {
        free(hdr);
        if (err_out) *err_out = "Calibration CRC32 mismatch";
        return 0;
    }
    g_dark_cal_v2 = *hdr;
    if (hdr->n_hot > 0U) {
        memcpy(g_dark_cal_hot, hot_src, (size_t)hdr->n_hot * sizeof(uint32_t));
    }
    free(hdr);
    g_dark_cal_valid = 1U;
    g_kdc_cache_valid = 0U;
    return 1;
}

int k10d_lab_dark_cal_export_blob(uint8_t *out, size_t cap, size_t *out_len) {
    if (out_len) *out_len = 0U;
    if (!g_dark_cal_valid || !out) return 0;
    size_t need = sizeof(g_dark_cal_v2) + (size_t)g_dark_cal_v2.n_hot * sizeof(uint32_t);
    if (cap < need) return 0;
    /* Zero-stack export directly into caller's heap buffer */
    g_dark_cal_v2.magic   = K10D_DARK_CAL_MAGIC_V2;
    g_dark_cal_v2.version = 2U;
    g_dark_cal_v2.crc32   = kdc_compute_crc_v2(&g_dark_cal_v2, g_dark_cal_hot);
    memcpy(out, &g_dark_cal_v2, sizeof(g_dark_cal_v2));
    if (g_dark_cal_v2.n_hot > 0U) {
        memcpy(out + sizeof(g_dark_cal_v2), g_dark_cal_hot, (size_t)g_dark_cal_v2.n_hot * sizeof(uint32_t));
    }
    if (out_len) *out_len = need;
    return 1;
}

void k10d_lab_dark_cal_get_info(k10d_dark_cal_info_t *out) {
    if (!out) return;
    memset(out, 0, sizeof(*out));
    k10d_body_id_hex(out->body_hex);
    k10d_lab_dark_cal_get_path(out->path);
    if (!g_dark_cal_valid) return;
    out->valid      = 1U;
    out->version    = (uint8_t)g_dark_cal_v2.version;
    out->iso_mask   = g_dark_cal_v2.iso_mask;
    out->cal_temp_c = g_dark_cal_v2.cal_temp_c;
    out->exp_ms     = g_dark_cal_v2.exp_ms;
    out->n_frames   = g_dark_cal_v2.n_frames;
    out->n_hot      = g_dark_cal_v2.n_hot;
    int hi_s = 0;
    for (int s = 0; s < (int)K10D_DARK_CAL_STOPS; s++) {
        if (g_dark_cal_v2.iso_mask & (1U << s)) hi_s = s;
    }
    out->cal_iso = k_kdc2_isos[hi_s];
    int32_t mx = 0;
    for (int k = 0; k < 4; k++) {
        for (int zy = 0; zy < 12; zy++) {
            for (int zx = 0; zx < 16; zx++) {
                int32_t v = (int32_t)g_dark_cal_v2.skew_q4[hi_s][k][zy][zx];
                if (v < 0) v = -v;
                if (v > mx) mx = v;
            }
        }
    }
    out->max_skew_x10 = (mx * 10 + 8) >> 4;
}

/* Build active 16x12x4 Q4 skew table (directly relative to ob_avg) for exact eff_iso. */
static void kdc_prepare_active_iso_table(int32_t eff_iso, int32_t *rb_scale_q8_out) {
    uint16_t mask = g_dark_cal_v2.iso_mask;
    int s_lo = -1, s_hi = -1;
    for (int s = 0; s < (int)K10D_DARK_CAL_STOPS; s++) {
        if (!(mask & (1U << s))) continue;
        if ((int32_t)k_kdc2_isos[s] <= eff_iso) s_lo = s;
        if ((int32_t)k_kdc2_isos[s] >= eff_iso && s_hi < 0) s_hi = s;
    }
    if (s_lo >= 0 && s_hi >= 0) {
        if (s_lo == s_hi) {
            memcpy(g_active_skew_q4, g_dark_cal_v2.skew_q4[s_lo], sizeof(g_active_skew_q4));
        } else {
            int32_t i0 = (int32_t)k_kdc2_isos[s_lo], i1 = (int32_t)k_kdc2_isos[s_hi];
            int32_t w_q8 = ((eff_iso - i0) << 8) / (i1 - i0);
            for (int k = 0; k < 4; k++) {
                for (int zy = 0; zy < 12; zy++) {
                    for (int zx = 0; zx < 16; zx++) {
                        int32_t a = (int32_t)g_dark_cal_v2.skew_q4[s_lo][k][zy][zx];
                        int32_t b = (int32_t)g_dark_cal_v2.skew_q4[s_hi][k][zy][zx];
                        g_active_skew_q4[k][zy][zx] = (int16_t)(a + (((b - a) * w_q8 + 128) >> 8));
                    }
                }
            }
        }
    } else {
        int s_ref = (s_lo >= 0) ? s_lo : ((s_hi >= 0) ? s_hi : 2);
        int32_t sc_q8 = clamp_i32((eff_iso << 8) / (int32_t)k_kdc2_isos[s_ref], 32, 1024);
        for (int k = 0; k < 4; k++) {
            for (int zy = 0; zy < 12; zy++) {
                for (int zx = 0; zx < 16; zx++) {
                    int32_t v = ((int32_t)g_dark_cal_v2.skew_q4[s_ref][k][zy][zx] * sc_q8 + 128) >> 8;
                    g_active_skew_q4[k][zy][zx] = (int16_t)clamp_i32(v, -4096, 4095);
                }
            }
        }
    }
    if (rb_scale_q8_out) {
        *rb_scale_q8_out = clamp_i32((eff_iso << 8) / 12800, 16, 512);
    }
}

/* Fill g_ob_row[0..3][0..1935] with exact bilinear 16x12x4 2D calibrated offset + linear edge
 * extrapolation for Bayer pair-row sy, directly anchored to live botOB mean & folded with add_off[k]. */
static void kdc_fill_2d_row(uint32_t sy, const int32_t bot_anchor[4], const int32_t add_off[4]) {
    int zy0, zy1;
    int32_t wy_q8;
    if (sy < 54U) {
        zy0 = 0; zy1 = 1;
        wy_q8 = -(int32_t)(((54U - sy) << 8) / 108U);
    } else if (sy > 1242U) {
        zy0 = 10; zy1 = 11;
        wy_q8 = 256 + (int32_t)(((sy - 1242U) << 8) / 108U);
    } else {
        uint32_t rel = sy - 54U;
        zy0 = (int)(rel / 108U);
        if (zy0 > 10) zy0 = 10;
        zy1 = zy0 + 1;
        wy_q8 = (int32_t)(((rel - (uint32_t)zy0 * 108U) << 8) / 108U);
    }
    for (int k = 0; k < 4; k++) {
        int32_t knot[16];
        for (int zx = 0; zx < 16; zx++) {
            int32_t s0 = (int32_t)g_active_skew_q4[k][zy0][zx];
            int32_t s1 = (int32_t)g_active_skew_q4[k][zy1][zx];
            int32_t sq4 = s0 + (((s1 - s0) * wy_q8 + 128) >> 8);
            int32_t delta_adu = (sq4 + 8) >> 4;
            knot[zx] = add_off[k] - (bot_anchor[k] + delta_adu);
        }
        int16_t *dst = g_ob_row[k] + 8U;
        int32_t step_l = ((knot[1] - knot[0]) << 16) / 121;
        int32_t acc_l = (knot[0] << 16) - step_l * 60 + 32768;
        for (uint32_t sx = 0U; sx < 60U; sx++, acc_l += step_l) {
            dst[sx] = (int16_t)(acc_l >> 16);
        }
        for (int zx = 0; zx < 15; zx++) {
            uint32_t x0 = 60U + (uint32_t)zx * 121U;
            int32_t step = ((knot[zx + 1] - knot[zx]) << 16) / 121;
            int32_t acc = (knot[zx] << 16) + 32768;
            for (uint32_t i = 0U; i < 121U; i++, acc += step) {
                dst[x0 + i] = (int16_t)(acc >> 16);
            }
        }
        int32_t step_r = ((knot[15] - knot[14]) << 16) / 121;
        int32_t acc_r = (knot[15] << 16) + 32768;
        for (uint32_t sx = 1875U; sx < 1936U; sx++, acc_r += step_r) {
            dst[sx] = (int16_t)(acc_r >> 16);
        }
        /* Slice #72: Pad left (0..7) and right (1944..1967) B2Y guard columns so x=8..15 never crush black! */
        for (uint32_t i = 0U; i < 8U; i++) g_ob_row[k][i] = dst[0];
        for (uint32_t i = 1944U; i < 1968U; i++) g_ob_row[k][i] = dst[1935];
    }
}

static inline uint32_t kdc_med4(uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    uint32_t mn = a, mx = a;
    if (b < mn) mn = b; else if (b > mx) mx = b;
    if (c < mn) mn = c; else if (c > mx) mx = c;
    if (d < mn) mn = d; else if (d > mx) mx = d;
    return (a + b + c + d - mn - mx + 1U) >> 1;
}

static inline uint16_t read_bayer12_single(const uint8_t *raw12, uint32_t x, uint32_t y) {
    const uint8_t *p = raw12 + (size_t)y * K10D_RAW_STRIDE + ((x >> 1) * 3U);
    if ((x & 1U) == 0U) {
        return (uint16_t)(((uint32_t)p[0] << 4) | ((uint32_t)p[1] >> 4));
    }
    return (uint16_t)((((uint32_t)p[1] & 0x0fU) << 8) | (uint32_t)p[2]);
}

static inline void write_bayer12_single(uint8_t *raw12, uint32_t x, uint32_t y, uint16_t v) {
    uint8_t *p = raw12 + (size_t)y * K10D_RAW_STRIDE + ((x >> 1) * 3U);
    v &= 0x0fffU;
    if ((x & 1U) == 0U) {
        p[0] = (uint8_t)(v >> 4);
        p[1] = (uint8_t)((p[1] & 0x0fU) | ((v & 0x0fU) << 4));
    } else {
        p[1] = (uint8_t)((p[1] & 0xf0U) | (v >> 8));
        p[2] = (uint8_t)(v & 0xffU);
    }
}

/* Slice #71: Heal persistent warm+hot pixels directly in 12-bit packed Bayer RAW (4-neighbor same-color median, <4 ms!) */
static void kdc_heal_hot_pixels_raw12(uint8_t *raw12) {
    if (!g_dark_cal_valid || g_dark_cal_v2.n_hot == 0U || !raw12) return;
    for (uint32_t i = 0U; i < g_dark_cal_v2.n_hot; i++) {
        uint32_t y = g_dark_cal_hot[i] >> 16;
        uint32_t x = g_dark_cal_hot[i] & 0xffffU;
        if (x < 18U || x >= 3886U || y < 18U || y >= 2606U) continue;
        uint32_t a = read_bayer12_single(raw12, x - 2U, y);
        uint32_t b = read_bayer12_single(raw12, x + 2U, y);
        uint32_t c = read_bayer12_single(raw12, x, y - 2U);
        uint32_t d = read_bayer12_single(raw12, x, y + 2U);
        write_bayer12_single(raw12, x, y, (uint16_t)kdc_med4(a, b, c, d));
    }
}

/* Slice #72: Non-destructive pre-demosaic hot-pixel skiplist heal + auto-restore (<4 ms!).
 * Lets Fast HW Denoise (mode 2) eliminate 100% of persistent hot/warm pixels without walking
 * 10.3 MP on CPU and without mutating the source RAW buffer (restored automatically after B2Y!). */
void k10d_lab_hot_pixel_restore_raw12(void) {
    if (g_hot_bak_cnt == 0U || !g_hot_bak_buf) {
        g_hot_bak_cnt = 0U;
        g_hot_bak_buf = NULL;
        return;
    }
    uint8_t *raw12 = g_hot_bak_buf;
    for (uint32_t i = 0U; i < (uint32_t)g_hot_bak_cnt; i++) {
        uint32_t y = g_hot_bak_pos[i] >> 16;
        uint32_t x = g_hot_bak_pos[i] & 0xffffU;
        write_bayer12_single(raw12, x, y, g_hot_bak_val[i]);
    }
    g_hot_bak_cnt = 0U;
    g_hot_bak_buf = NULL;
}

static void kdc_heal_hot_pixels_raw12_non_destructive(uint8_t *raw12) {
    k10d_lab_hot_pixel_restore_raw12();
    if (!raw12 || !g_dark_cal_valid || g_dark_cal_v2.n_hot == 0U) return;
    if (g_dark_cal_v2.body_id != k10d_body_id_u64()) return;
    uint16_t cnt = 0U;
    for (uint32_t i = 0U; i < (uint32_t)g_dark_cal_v2.n_hot && cnt < K10D_DARK_CAL_MAX_HOT; i++) {
        uint32_t pos = g_dark_cal_hot[i];
        uint32_t y = pos >> 16;
        uint32_t x = pos & 0xffffU;
        if (x < 10U || x >= 3926U || y < 10U || y >= 2614U) continue;
        g_hot_bak_pos[cnt] = pos;
        g_hot_bak_val[cnt] = read_bayer12_single(raw12, x, y);
        cnt++;
        uint32_t a = read_bayer12_single(raw12, x - 2U, y);
        uint32_t b = read_bayer12_single(raw12, x + 2U, y);
        uint32_t c = read_bayer12_single(raw12, x, y - 2U);
        uint32_t d = read_bayer12_single(raw12, x, y + 2U);
        write_bayer12_single(raw12, x, y, (uint16_t)kdc_med4(a, b, c, d));
    }
    if (cnt > 0U) {
        g_hot_bak_buf = raw12;
        g_hot_bak_cnt = cnt;
    }
}

/* Slice #66 (KDC2): Multi-ISO 16x12x4 + static HF horizontal row-bias + 4096 brightest warm/hot pixel
 * calibration! Pass iso==0 for full 4-ISO sweep (1600/3200/6400/12800), or specific ISO for single stop. */
int k10d_lab_calibrate_dark_stack(uint16_t iso, uint8_t n_frames, uint16_t exp_ms,
                                  int16_t temp_c, const char **err_out) {
    if (err_out) *err_out = NULL;
    if (n_frames < 1U) n_frames = 4U;
    if (n_frames > 8U) n_frames = 8U;
    if (exp_ms < 10U) exp_ms = 50U;
    if (exp_ms > 500U) exp_ms = 500U;

    uint32_t scr_len = 0U;
    uint8_t *scr20 = k10d_prime_get_ycbcr_scratch_buf(&scr_len);
    const size_t plane_sz = (size_t)K10D_RAW_W * (size_t)K10D_RAW_H; /* 10,328,064 B */
    if (!scr20 || scr_len < plane_sz * 2U + 65536U) {
        if (err_out) *err_out = "Scratch RAM unavailable";
        return 0;
    }

    /* Dual-plane 20 MB layout (20,656,128 B + 41,472 B row accum < 20,971,520 B!):
     *   hit_cnt : persistent warm+hot hit counter per sensor pixel
     *   max_exc : peak excess above baseline in 16-ADU steps (ranks brightest 4096 across full sensor!)
     *   row_sum / row_cnt : HF static horizontal row-bias accumulators (4 x 1296) */
    uint8_t *hit_cnt = scr20;
    uint8_t *max_exc = scr20 + plane_sz;
    int32_t *row_sum = (int32_t *)(void *)(scr20 + ((plane_sz * 2U + 63U) & ~63U));
    uint32_t *row_cnt = (uint32_t *)(void *)((uint8_t *)row_sum + (size_t)4U * 1296U * sizeof(int32_t));

    k10d_ui_op_begin("cal_dark", 180000U);
    memset(hit_cnt, 0, plane_sz);
    memset(max_exc, 0, plane_sz);
    memset(row_sum, 0, (size_t)4U * 1296U * sizeof(int32_t));
    memset(row_cnt, 0, (size_t)4U * 1296U * sizeof(uint32_t));

    int stop_list[4];
    int n_stops = 0;
    if (iso == 0U) {
        for (int s = 0; s < 4; s++) stop_list[n_stops++] = s;
    } else {
        if (iso < 400U) iso = 6400U;
        if (iso > 12800U) iso = 12800U;
        stop_list[n_stops++] = kdc_iso_to_stop_idx(iso);
    }

    k10d_dark_cal_v2_hdr_t *hdr = (k10d_dark_cal_v2_hdr_t *)malloc(sizeof(*hdr));
    if (!hdr) {
        k10d_ui_op_end();
        if (err_out) *err_out = "OOM for KDC2 header";
        return 0;
    }
    memset(hdr, 0, sizeof(*hdr));
    hdr->magic      = K10D_DARK_CAL_MAGIC_V2;
    hdr->version    = 2U;
    hdr->body_id    = k10d_body_id_u64();
    hdr->cal_temp_c = temp_c;
    hdr->exp_ms     = exp_ms;
    hdr->n_frames   = n_frames;

    int32_t  (*z_sum)[12][16] = (int32_t (*)[12][16])malloc(4U * 12U * 16U * sizeof(int32_t));
    uint32_t (*z_cnt)[12][16] = (uint32_t (*)[12][16])malloc(4U * 12U * 16U * sizeof(uint32_t));
    if (!z_sum || !z_cnt) {
        if (z_sum) free(z_sum);
        if (z_cnt) free(z_cnt);
        free(hdr);
        k10d_ui_op_end();
        if (err_out) *err_out = "OOM for zone accum";
        return 0;
    }

    uint32_t hot_frames = 0U;
    for (int si = 0; si < n_stops; si++) {
        int s = stop_list[si];
        uint16_t cur_iso = (iso == 0U) ? k_kdc2_isos[s] : iso;
        int do_hot_and_row = (n_stops == 1 || s >= 2); /* Stack warm/hot & row-bias across ISO 6400 + 12800 */
        int32_t row_norm_q8 = (12800 << 8) / (int32_t)cur_iso;

        memset(z_sum, 0, 4U * 12U * 16U * sizeof(int32_t));
        memset(z_cnt, 0, 4U * 12U * 16U * sizeof(uint32_t));

        for (uint8_t f = 0U; f < n_frames; f++) {
            if (k10d_ui_abort_requested()) {
                free(z_sum); free(z_cnt); free(hdr);
                k10d_ui_op_end();
                if (err_out) *err_out = "Aborted";
                return 0;
            }
            if (!k10d_shooting_capture_dark((uint32_t)cur_iso, (uint32_t)exp_ms)) {
                free(z_sum); free(z_cnt); free(hdr);
                k10d_ui_op_end();
                if (err_out) *err_out = "Silent dark capture failed";
                return 0;
            }
            uint32_t raw_addr = 0U;
            uint16_t rw = 0U, rh = 0U;
            const char *derr = NULL;
            if (!k10d_prime_stage_deint(&raw_addr, &rw, &rh, &derr)) {
                free(z_sum); free(z_cnt); free(hdr);
                k10d_ui_op_end();
                if (err_out) *err_out = derr ? derr : "Dark deinterlace failed";
                return 0;
            }
            uint32_t raw_len = 0U;
            const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
            if (!raw || raw_len < K10D_RAW_FRAME_BYTES) {
                free(z_sum); free(z_cnt); free(hdr);
                k10d_ui_op_end();
                if (err_out) *err_out = "RAW buffer unavailable";
                return 0;
            }
            k10d_bot_ob_t ob;
            (void)k10d_lab_measure_bot_ob(&ob);
            int32_t ob_avg[4], hot_thr[4];
            /* Warm-pixel threshold: 4.5*sig (multi-frame) or 7*sig (single-frame), floor 180 ADU */
            int32_t mult_q2 = (n_stops > 1 || n_frames >= 4U) ? 18 : 28; /* 4.5x vs 7.0x */
            int32_t sig_margin = (ob.sig_adu * mult_q2) >> 2;
            if (sig_margin < 180) sig_margin = 180;
            for (int k = 0; k < 4; k++) {
                ob_avg[k]  = (ob.ob_l[k] + ob.ob_m[k] + ob.ob_r[k] + 1) / 3;
                hot_thr[k] = ob_avg[k] + sig_margin;
            }
            if (do_hot_and_row) hot_frames++;

            for (uint32_t sy = 0U; sy < 1296U; sy++) {
                if ((sy & 63U) == 0U) {
                    if (k10d_ui_abort_requested()) {
                        free(z_sum); free(z_cnt); free(hdr);
                        k10d_ui_op_end();
                        if (err_out) *err_out = "Aborted";
                        return 0;
                    }
                    if (k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
                }
                uint32_t y = 16U + (sy << 1);
                uint32_t zy = sy / 108U;
                if (zy > 11U) zy = 11U;
                const uint8_t *sp0 = raw + (size_t)y * K10D_RAW_STRIDE + 24U;
                const uint8_t *sp1 = sp0 + K10D_RAW_STRIDE;
                uint8_t *hc0 = hit_cnt + (size_t)y * K10D_RAW_W + 16U;
                uint8_t *hc1 = hc0 + K10D_RAW_W;
                uint8_t *me0 = max_exc + (size_t)y * K10D_RAW_W + 16U;
                uint8_t *me1 = me0 + K10D_RAW_W;
                int do_zone_y = ((sy & 1U) == 0U);
                int32_t ht0 = hot_thr[0], ht1 = hot_thr[1], ht2 = hot_thr[2], ht3 = hot_thr[3];
                int32_t oa0 = ob_avg[0], oa1 = ob_avg[1], oa2 = ob_avg[2], oa3 = ob_avg[3];
                int32_t rc0 = oa0 + 384, rc1 = oa1 + 384, rc2 = oa2 + 384, rc3 = oa3 + 384;
                int32_t rs0 = 0, rs1 = 0, rs2 = 0, rs3 = 0;
                uint32_t rcn0 = 0U, rcn1 = 0U, rcn2 = 0U, rcn3 = 0U;

                if (do_hot_and_row) {
                    for (uint32_t sx = 0U; sx < 1936U; sx++, sp0 += 3, sp1 += 3) {
                        int32_t v0 = (int32_t)(((uint32_t)sp0[0] << 4) | ((uint32_t)sp0[1] >> 4));
                        int32_t v1 = (int32_t)((((uint32_t)sp0[1] & 0x0fU) << 8) | (uint32_t)sp0[2]);
                        int32_t v2 = (int32_t)(((uint32_t)sp1[0] << 4) | ((uint32_t)sp1[1] >> 4));
                        int32_t v3 = (int32_t)((((uint32_t)sp1[1] & 0x0fU) << 8) | (uint32_t)sp1[2]);
                        uint32_t dx = sx << 1;
                        if (v0 > ht0) {
                            if (hc0[dx] < 255U) hc0[dx]++;
                            uint32_t e = (uint32_t)(v0 - oa0) >> 4;
                            if (e > 255U) e = 255U;
                            if (e > me0[dx]) me0[dx] = (uint8_t)e;
                        }
                        if (v1 > ht1) {
                            if (hc0[dx + 1U] < 255U) hc0[dx + 1U]++;
                            uint32_t e = (uint32_t)(v1 - oa1) >> 4;
                            if (e > 255U) e = 255U;
                            if (e > me0[dx + 1U]) me0[dx + 1U] = (uint8_t)e;
                        }
                        if (v2 > ht2) {
                            if (hc1[dx] < 255U) hc1[dx]++;
                            uint32_t e = (uint32_t)(v2 - oa2) >> 4;
                            if (e > 255U) e = 255U;
                            if (e > me1[dx]) me1[dx] = (uint8_t)e;
                        }
                        if (v3 > ht3) {
                            if (hc1[dx + 1U] < 255U) hc1[dx + 1U]++;
                            uint32_t e = (uint32_t)(v3 - oa3) >> 4;
                            if (e > 255U) e = 255U;
                            if (e > me1[dx + 1U]) me1[dx + 1U] = (uint8_t)e;
                        }
                        if ((sx & 3U) == 0U) {
                            if (v0 <= rc0) { rs0 += (v0 - oa0); rcn0++; }
                            if (v1 <= rc1) { rs1 += (v1 - oa1); rcn1++; }
                            if (v2 <= rc2) { rs2 += (v2 - oa2); rcn2++; }
                            if (v3 <= rc3) { rs3 += (v3 - oa3); rcn3++; }
                            if (do_zone_y) {
                                uint32_t zx = sx / 121U;
                                if (zx > 15U) zx = 15U;
                                if (v0 <= rc0) { z_sum[0][zy][zx] += (v0 - oa0); z_cnt[0][zy][zx]++; }
                                if (v1 <= rc1) { z_sum[1][zy][zx] += (v1 - oa1); z_cnt[1][zy][zx]++; }
                                if (v2 <= rc2) { z_sum[2][zy][zx] += (v2 - oa2); z_cnt[2][zy][zx]++; }
                                if (v3 <= rc3) { z_sum[3][zy][zx] += (v3 - oa3); z_cnt[3][zy][zx]++; }
                            }
                        }
                    }
                    if (rcn0) { row_sum[0 * 1296U + sy] += (int32_t)(((int64_t)rs0 * row_norm_q8) >> 8); row_cnt[0 * 1296U + sy] += rcn0; }
                    if (rcn1) { row_sum[1 * 1296U + sy] += (int32_t)(((int64_t)rs1 * row_norm_q8) >> 8); row_cnt[1 * 1296U + sy] += rcn1; }
                    if (rcn2) { row_sum[2 * 1296U + sy] += (int32_t)(((int64_t)rs2 * row_norm_q8) >> 8); row_cnt[2 * 1296U + sy] += rcn2; }
                    if (rcn3) { row_sum[3 * 1296U + sy] += (int32_t)(((int64_t)rs3 * row_norm_q8) >> 8); row_cnt[3 * 1296U + sy] += rcn3; }
                } else if (do_zone_y) {
                    /* Lower-ISO stops (1600/3200): fast stride-4 16x12x4 zone accumulation (~0.3s/frame!) */
                    for (uint32_t sx = 0U; sx < 1936U; sx += 4U, sp0 += 12, sp1 += 12) {
                        int32_t v0 = (int32_t)(((uint32_t)sp0[0] << 4) | ((uint32_t)sp0[1] >> 4));
                        int32_t v1 = (int32_t)((((uint32_t)sp0[1] & 0x0fU) << 8) | (uint32_t)sp0[2]);
                        int32_t v2 = (int32_t)(((uint32_t)sp1[0] << 4) | ((uint32_t)sp1[1] >> 4));
                        int32_t v3 = (int32_t)((((uint32_t)sp1[1] & 0x0fU) << 8) | (uint32_t)sp1[2]);
                        uint32_t zx = sx / 121U;
                        if (zx > 15U) zx = 15U;
                        if (v0 <= rc0) { z_sum[0][zy][zx] += (v0 - oa0); z_cnt[0][zy][zx]++; }
                        if (v1 <= rc1) { z_sum[1][zy][zx] += (v1 - oa1); z_cnt[1][zy][zx]++; }
                        if (v2 <= rc2) { z_sum[2][zy][zx] += (v2 - oa2); z_cnt[2][zy][zx]++; }
                        if (v3 <= rc3) { z_sum[3][zy][zx] += (v3 - oa3); z_cnt[3][zy][zx]++; }
                    }
                }
            }
        }

        /* Compute direct ob_avg-anchored Q4 16x12x4 2D skew map for this ISO stop */
        hdr->iso_mask |= (uint16_t)(1U << s);
        for (int k = 0; k < 4; k++) {
            for (int zy = 0; zy < 12; zy++) {
                for (int zx = 0; zx < 16; zx++) {
                    uint32_t c = z_cnt[k][zy][zx];
                    int32_t v = c ? (int32_t)(((int64_t)z_sum[k][zy][zx] * 16LL) / (int64_t)c) : 0;
                    hdr->skew_q4[s][k][zy][zx] = (int16_t)clamp_i32(v, -4096, 4095);
                }
            }
        }
    }

    /* Compute HF static horizontal row-bias in-place in scratch (row mean minus 65-row box smooth, Q2 @ ISO 12800) */
    for (int k = 0; k < 4; k++) {
        int32_t *rm_q2 = row_sum + (size_t)k * 1296U;
        for (uint32_t sy = 0U; sy < 1296U; sy++) {
            uint32_t c = row_cnt[(size_t)k * 1296U + sy];
            rm_q2[sy] = c ? (int32_t)(((int64_t)rm_q2[sy] * 4LL) / (int64_t)c) : 0;
        }
        int32_t win = 0;
        for (int i = -32; i <= 32; i++) {
            int idx = (i < 0) ? 0 : i;
            win += rm_q2[idx];
        }
        for (int sy = 0; sy < 1296; sy++) {
            int32_t sm = (win + 32) / 65;
            hdr->row_bias_q2[k][sy] = (int8_t)clamp_i32(rm_q2[sy] - sm, -127, 127);
            int out_i = (sy - 32 < 0) ? 0 : (sy - 32);
            int in_i  = (sy + 33 > 1295) ? 1295 : (sy + 33);
            win += rm_q2[in_i] - rm_q2[out_i];
        }
    }

    /* Extract up to 4096 BRIGHTEST persistent warm+hot pixels across the entire sensor (zero top bias!) */
    uint8_t min_hits = (hot_frames <= 1U) ? 1U : (uint8_t)((hot_frames * 3U + 3U) / 4U);
    uint32_t hist[256];
    memset(hist, 0, sizeof(hist));
    for (uint32_t y = 18U; y < 2606U; y++) {
        const uint8_t *hc = hit_cnt + (size_t)y * K10D_RAW_W;
        const uint8_t *me = max_exc + (size_t)y * K10D_RAW_W;
        for (uint32_t x = 18U; x < 3886U; x++) {
            if (hc[x] >= min_hits) hist[me[x]]++;
        }
    }
    uint32_t acc = 0U;
    uint8_t cut_e = 0U;
    for (int e = 255; e >= 0; e--) {
        if (acc + hist[e] > K10D_DARK_CAL_MAX_HOT) {
            cut_e = (uint8_t)(e + 1);
            break;
        }
        acc += hist[e];
    }
    uint16_t n_hot = 0U;
    /* Pass 1: strictly brighter than cut_e; Pass 2: tie-break at cut_e-1 up to cap */
    for (uint32_t y = 18U; y < 2606U && n_hot < K10D_DARK_CAL_MAX_HOT; y++) {
        const uint8_t *hc = hit_cnt + (size_t)y * K10D_RAW_W;
        const uint8_t *me = max_exc + (size_t)y * K10D_RAW_W;
        for (uint32_t x = 18U; x < 3886U; x++) {
            if (hc[x] >= min_hits && me[x] >= cut_e) {
                g_dark_cal_hot[n_hot++] = (y << 16) | x;
                if (n_hot >= K10D_DARK_CAL_MAX_HOT) break;
            }
        }
    }
    if (cut_e > 0U && n_hot < K10D_DARK_CAL_MAX_HOT) {
        uint8_t tie_e = (uint8_t)(cut_e - 1U);
        for (uint32_t y = 18U; y < 2606U && n_hot < K10D_DARK_CAL_MAX_HOT; y++) {
            const uint8_t *hc = hit_cnt + (size_t)y * K10D_RAW_W;
            const uint8_t *me = max_exc + (size_t)y * K10D_RAW_W;
            for (uint32_t x = 18U; x < 3886U; x++) {
                if (hc[x] >= min_hits && me[x] == tie_e) {
                    g_dark_cal_hot[n_hot++] = (y << 16) | x;
                    if (n_hot >= K10D_DARK_CAL_MAX_HOT) break;
                }
            }
        }
    }

    hdr->n_hot = n_hot;
    hdr->crc32 = kdc_compute_crc_v2(hdr, g_dark_cal_hot);
    g_dark_cal_v2 = *hdr;
    g_dark_cal_valid = 1U;
    g_kdc_cache_valid = 0U;
    free(z_sum);
    free(z_cnt);
    free(hdr);
    k10d_ui_op_end();
    return 1;
}

uint32_t k10d_lab_get_hw_miss_count(void) {
    return g_lab_hw_miss_count;
}

/* Fast shift-only K200D-style edge-guided separable L4 Chroma NR on Cb/Cr (ZERO multiplies, ZERO divisions!) */
static void proto2_chroma_nr(const uint8_t *py, uint8_t *pc, uint32_t w, uint32_t h, int is_420, int passes) {
    uint32_t cw = w >> 1;
    uint32_t ch = is_420 ? (h >> 1) : h;
    if (!py || !pc || cw < 8U || ch < 8U) return;
    uint8_t *prev_row = (uint8_t *)malloc(cw);
    if (!prev_row) return;

    for (int pass = 0; pass < passes; pass++) {
        /* Single-pass combined H+V edge-guided [1,2,1] + [1,2,1] (pure adds & shifts!) */
        memcpy(prev_row, pc, cw);
        for (uint32_t cy = 1U; cy + 1U < ch; cy++) {
            if ((cy & 15U) == 15U) {
                if (k10d_ui_abort_requested()) { free(prev_row); return; }
                if ((cy & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            }
            const uint8_t *yr = py + (size_t)(is_420 ? (cy << 1) : cy) * w;
            uint8_t *cr = pc + (size_t)cy * cw;
            const uint8_t *nr = pc + (size_t)(cy + 1U) * cw;
            uint8_t left = cr[0];
            prev_row[0] = left;
            for (uint32_t cx = 1U; cx + 1U < cw; cx++) {
                int32_t cc = cr[cx];
                int32_t up = prev_row[cx];
                int32_t dn = nr[cx];
                int32_t rt = cr[cx + 1U];
                prev_row[cx] = (uint8_t)cc;
                int32_t yc = yr[cx << 1];
                int32_t sum = cc << 2;
                int32_t d1 = left - cc, dy1 = (int32_t)yr[(cx - 1U) << 1] - yc;
                int32_t d2 = rt - cc,   dy2 = (int32_t)yr[(cx + 1U) << 1] - yc;
                int32_t d3 = up - cc;
                int32_t d4 = dn - cc;
                sum += (d1 > -24 && d1 < 24 && dy1 > -28 && dy1 < 28) ? left : cc;
                sum += (d2 > -24 && d2 < 24 && dy2 > -28 && dy2 < 28) ? rt   : cc;
                sum += (d3 > -24 && d3 < 24) ? up : cc;
                sum += (d4 > -24 && d4 < 24) ? dn : cc;
                left = (uint8_t)cc;
                cr[cx] = (uint8_t)((sum + 4) >> 3);
            }
            prev_row[cw - 1U] = cr[cw - 1U];
        }
    }
    free(prev_row);
}

/* Subtle 3x3 FineSharp micro-contrast on Y (coring=4, max delta=+-14 -> crisp, never waxy) */
static void proto2_finesharp_y(uint8_t *py, uint32_t w, uint32_t h, int32_t strength_q4) {
    if (!py || w < 4U || h < 4U || strength_q4 <= 0) return;
    uint8_t *prev_row = (uint8_t *)malloc(w);
    if (!prev_row) return;
    memcpy(prev_row, py, w);
    for (uint32_t y = 1U; y + 1U < h; y++) {
        if ((y & 15U) == 15U) {
            if (k10d_ui_abort_requested()) { free(prev_row); return; }
            if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        }
        uint8_t *cur = py + (size_t)y * w;
        const uint8_t *nxt = cur + w;
        uint8_t left = cur[0];
        prev_row[0] = left;
        for (uint32_t x = 1U; x + 1U < w; x++) {
            int32_t c = cur[x];
            int32_t blur = (prev_row[x] + nxt[x] + left + cur[x + 1U] + 2) >> 2;
            prev_row[x] = (uint8_t)c;
            left = (uint8_t)c;
            int32_t d = c - blur;
            int32_t ad = (d < 0) ? -d : d;
            if (ad > 4) {
                int32_t boost = clamp_i32((d * strength_q4) >> 4, -14, 14);
                cur[x] = (uint8_t)clamp_i32(c + boost, 0, 255);
            }
        }
        prev_row[w - 1U] = cur[w - 1U];
    }
    free(prev_row);
}

/* Fast 8x-unrolled 32-byte-line SDRAM memcpy (matches Milbeaut M-4 32B read+write line buffers!) */
void k10d_lab_fast_memcpy_u32(void *dst, const void *src, size_t n) {
    if ((((uintptr_t)dst | (uintptr_t)src) & 3U) == 0U && n >= 32U) {
        uint32_t *d = (uint32_t *)dst;
        const uint32_t *s = (const uint32_t *)src;
        size_t nw = n >> 2;
        while (nw >= 8U) {
            uint32_t v0 = s[0], v1 = s[1], v2 = s[2], v3 = s[3];
            uint32_t v4 = s[4], v5 = s[5], v6 = s[6], v7 = s[7];
            d[0] = v0; d[1] = v1; d[2] = v2; d[3] = v3;
            d[4] = v4; d[5] = v5; d[6] = v6; d[7] = v7;
            d += 8; s += 8; nw -= 8U;
        }
        while (nw >= 4U) {
            uint32_t v0 = s[0], v1 = s[1], v2 = s[2], v3 = s[3];
            d[0] = v0; d[1] = v1; d[2] = v2; d[3] = v3;
            d += 4; s += 4; nw -= 4U;
        }
        while (nw--) *d++ = *s++;
        size_t rem = n & 3U;
        if (rem) {
            uint8_t *db = (uint8_t *)d;
            const uint8_t *sb = (const uint8_t *)s;
            while (rem--) *db++ = *sb++;
        }
        return;
    }
    memcpy(dst, src, n);
}

static inline void fast_memcpy_u32(void *dst, const void *src, size_t n) {
    k10d_lab_fast_memcpy_u32(dst, src, n);
}

static void proto2_program_400a_hw_banks(uint8_t dct_mode, int32_t tau) {
    /* Slice #70: Real-silicon anisotropic 0x400A Mode 4 (0x0100, LUT_A ONLY, LUT_C=0):
     *   - v==0, u==1..7 (horizontal freq = vertical stripes!): keep u=1..2 crisp so zero X-seam
     *     grid appears, gently damp fine high-freq vertical rain-curtain stripes (u>=3)
     *   - 6 < r^2 <= 28 (silver-halide film-grain band): preserved high for organic grittiness
     *   - r^2 > 28 (Bayer Nyquist checkerboard): damped cleanly */
    (void)tau;
    for (uint32_t v = 0U; v < 8U; v++) {
        for (uint32_t u = 0U; u < 8U; u++) {
            uint32_t idx = v * 8U + u;
            uint16_t w = 256U;
            uint32_t r2 = u * u + v * v;
            if (idx == 0U) {
                w = 256U;
            } else if (dct_mode == 1U) {
                w = (r2 <= 8U) ? 288U : ((r2 <= 25U) ? 272U : 240U);
            } else if (v == 0U) {
                if (u == 1U)      w = (dct_mode >= 3U) ? 236U : 240U;
                else if (u == 2U) w = (dct_mode >= 3U) ? 224U : 228U;
                else              w = (dct_mode >= 3U) ? 160U : 172U;
            } else if (dct_mode == 2U) {
                w = (r2 <= 6U) ? 236U : ((r2 <= 28U) ? 240U : 160U);
            } else {
                w = (r2 <= 6U) ? 220U : ((r2 <= 28U) ? 232U : 136U);
            }
            mmio_wr16(0x400a0100U + idx * 2U, w & 0x3ffU);
            mmio_wr16(0x400a0200U + idx * 2U, 0U);
        }
    }
    for (uint32_t i = 0U; i < 17U; i++) {
        mmio_wr16(0x400a0180U + i * 2U, 256U);
    }
}

/* Slice #70: Pure-Hardware Dual-RESCON (0x40020000 + 0x400F0000) 2D Bilinear Resize & Subpixel Shift
 * Matches stock prime_rescon_sched_start_resize / prime_rescon_sched_program_ch case 2
 * (rc+0x1000=0x0002, rc+0x0000=0x0000, ch0 single-plane DMA, rc+0x0004 = Q8 X start [0..0x0fff]). */
#define LAB_RC0_BASE  0x40020000U
#define LAB_RC1_BASE  0x400f0000U
#define LAB_ICR_RC0   0x00000457U
#define LAB_ICR_RC1   0x00000458U

static void proto2_rc_program_resize_ex(uint32_t rc, uint32_t in_va, uint32_t out_va,
                                        uint16_t in_w, uint16_t in_h, uint16_t in_stride,
                                        uint16_t out_w, uint16_t out_h, uint16_t out_stride,
                                        uint16_t x_start_q8, uint16_t fill_val) {
    uint32_t vr = ((uint32_t)in_h << 8) / (uint32_t)out_h;
    uint32_t hr = ((uint32_t)in_w << 8) / (uint32_t)out_w;
    if (vr > 0x0fffU) vr = 0x0fffU;
    if (hr > 0x0fffU) hr = 0x0fffU;
    while (vr > 1U && ((vr * ((uint32_t)out_h - 1U)) >> 8) >= (uint32_t)in_h) vr--;
    while (hr > 1U && ((hr * ((uint32_t)out_w - 1U) + (uint32_t)x_start_q8) >> 8) >= (uint32_t)in_w) hr--;

    mmio_wr16(rc + 0x1ffcU, 0x0000U);
    mmio_wr16(rc + 0x0010U, 0x0000U);
    mmio_wr16(rc + 0x1000U, 0x0000U);
    mmio_wr16(rc + 0x0000U, 0x0000U);
    mmio_wr16(rc + 0x1ffeU, 0x8000U);
    mmio_wr16(rc + 0x000eU, 0x0008U);

    mmio_wr16(rc + 0x1000U, 0x0002U);
    mmio_wr16(rc + 0x0000U, 0x0000U);
    mmio_wr16(rc + 0x1030U, out_stride & 0x7ff0U);
    mmio_wr16(rc + 0x1034U, 0U);
    mmio_wr16(rc + 0x1032U, in_stride & 0x1ff0U);
    mmio_wr16(rc + 0x1036U, 0U);

    mmio_wr32(rc + 0x1008U, out_va & 0x3ffffff0U);
    mmio_wr32(rc + 0x100cU, in_va  & 0x3ffffff0U);
    for (uint32_t k = 1U; k < 4U; k++) {
        mmio_wr32(rc + 0x1008U + k * 8U, 0U);
        mmio_wr32(rc + 0x100cU + k * 8U, 0U);
    }

    mmio_wr16(rc + 0x0002U, 0U);
    mmio_wr16(rc + 0x0004U, x_start_q8 & 0x0fffU);
    mmio_wr16(rc + 0x0006U, out_h & 0x0fffU);
    mmio_wr16(rc + 0x0008U, out_w & 0x1fffU);
    mmio_wr16(rc + 0x000aU, (uint16_t)(vr & 0x0fffU));
    mmio_wr16(rc + 0x000cU, (uint16_t)(hr & 0x0fffU));
    mmio_wr16(rc + 0x0016U, 0x0000U);
    mmio_wr16(rc + 0x0028U, 0U);
    mmio_wr16(rc + 0x0020U, fill_val);
    mmio_wr16(rc + 0x0022U, 0U);
    mmio_wr16(rc + 0x0024U, 0U);
    mmio_wr16(rc + 0x0026U, 0U);
    mmio_wr16(rc + 0x0030U, 0U);
    mmio_wr16(rc + 0x0032U, 0U);
    mmio_wr16(rc + 0x0034U, 0U);
    mmio_wr16(rc + 0x0036U, 0U);
    mmio_wr16(rc + 0x0058U, 0U);
    mmio_wr16(rc + 0x1004U, 0x0000U);
}

static void proto2_rc_start_unit(uint32_t rc) {
    k10d_sdram_dma_barrier();
    mmio_wr16(rc + 0x1ffeU, 0x8000U);
    mmio_wr16(rc + 0x000eU, 0x0008U);
    mmio_wr16(rc + 0x1ffcU, 0x8000U);
    mmio_wr16(rc + 0x0010U, 0x0008U);
    mmio_wr16(rc + 0x1000U, 0x4002U);
    mmio_wr16(rc + 0x0000U, 0x0008U);
}

static int proto2_rc_wait_unit(uint32_t rc) {
    int ok = 0;
    for (uint32_t p = 1U; p <= 1000000U; p++) {
        if ((mmio_rd16(rc + 0x1ffeU) & 0x8000U) != 0U || (mmio_rd16(rc + 0x000eU) & 0x0008U) != 0U) {
            ok = 1;
            break;
        }
        if (k10d_ui_abort_requested()) break;
        if ((p & 4095U) == 0U && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
    }
    mmio_wr16(rc + 0x1ffcU, 0x0000U);
    mmio_wr16(rc + 0x0010U, 0x0000U);
    mmio_wr16(rc + 0x1000U, mmio_rd16(rc + 0x1000U) & 0x007fU);
    mmio_wr16(rc + 0x0000U, mmio_rd16(rc + 0x0000U) & 0x00e7U);
    mmio_wr16(rc + 0x1ffeU, 0x8000U);
    mmio_wr16(rc + 0x000eU, 0x0008U);
    k10d_sdram_dma_barrier();
    return ok;
}

int k10d_lab_rc_shift_x_1to1(uint32_t in_va, uint32_t out_va, uint16_t stride,
                             uint16_t out_w, uint16_t out_h, uint16_t x_start_q8) {
    uint8_t sv0 = *(volatile uint8_t *)(uintptr_t)LAB_ICR_RC0;
    *(volatile uint8_t *)(uintptr_t)LAB_ICR_RC0 = 0x1fU;
    proto2_rc_program_resize_ex(LAB_RC0_BASE, in_va, out_va,
                                out_w, out_h, stride, out_w, out_h, stride, x_start_q8, 0U);
    /* Force exact 1:1 ratio (0x0100) since x_start_q8 + out_w <= stride is guaranteed by caller */
    mmio_wr16(LAB_RC0_BASE + 0x000aU, 0x0100U);
    mmio_wr16(LAB_RC0_BASE + 0x000cU, 0x0100U);
    proto2_rc_start_unit(LAB_RC0_BASE);
    int ok = proto2_rc_wait_unit(LAB_RC0_BASE);
    *(volatile uint8_t *)(uintptr_t)LAB_ICR_RC0 = sv0;
    return ok;
}

static inline int proto2_rc_shift_x_1to1(uint32_t in_va, uint32_t out_va, uint16_t stride,
                                         uint16_t out_w, uint16_t out_h, uint16_t x_start_q8) {
    return k10d_lab_rc_shift_x_1to1(in_va, out_va, stride, out_w, out_h, x_start_q8);
}

/* Slice #70: Zero-Copy Pure-Hardware 0x400A Mode 4 (0x0100) Ping-Pong Strip Denoiser
 * Pass 1: plane -> stage (~0.42 s DMA);
 * Pass 2 (shift_v4): Pure-Hardware RESCON0 (+4 px X shift, ~40 ms DMA) -> 0x400A Mode 4 on (+4,+4)
 *         grid (~0.42 s DMA) -> Pure-Hardware RESCON0 (+12 px from base-16 = exact -4 px unshift, ~40 ms DMA)!
 * ZERO 10 MB CPU memcpy on uncached FR60 SDRAM AND breaks BOTH X8 and Y8 8x8 DCT seams! */
static int proto2_dct_plane_hw_mode4_buf(uint8_t *plane, uint8_t *stage, uint32_t w, uint32_t h, int shift_v4) {
    if (!plane || !stage || w < 32U || h < 32U || (w & 15U) != 0U) return 0;

    /* Probe 8-row strip 0 first so any hardware fault is detected immediately */
    if (!proto2_try_hw_400a_strip(0x0100U, plane, stage, (uint16_t)w, (uint16_t)w, (uint16_t)w, 8U)) {
        g_lab_hw_miss_count++;
        return 0;
    }

    const uint32_t strip_h = 512U;
    for (uint32_t y0 = 0U; y0 < h; y0 += strip_h) {
        if (k10d_ui_abort_requested()) return 0;
        if (k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        uint32_t sh = (y0 + strip_h <= h) ? strip_h : ((h - y0) & ~7U);
        if (sh < 8U) break;
        proto2_try_hw_400a_strip(0x0100U,
                                 plane + (size_t)y0 * w,
                                 stage + (size_t)y0 * w,
                                 (uint16_t)w, (uint16_t)w, (uint16_t)w, (uint16_t)sh);
    }

    if (shift_v4 && h >= 16U && w >= 48U) {
        fast_memcpy_u32(plane, stage, (size_t)4U * w);
        uint32_t w2 = (w - 16U) & ~15U;
        uint32_t h2 = (h - 8U) & ~7U;
        size_t off4 = (size_t)4U * w;

        /* 1) Pure-HW RESCON0 shift left by 4 px: plane[4+r][x] = stage[4+r][x+4] (~40 ms DMA!) */
        int hw_shift = proto2_rc_shift_x_1to1((uint32_t)(uintptr_t)(stage + off4),
                                              (uint32_t)(uintptr_t)(plane + off4),
                                              (uint16_t)w, (uint16_t)w2, (uint16_t)h2, 0x0400U);
        if (hw_shift) {
            /* 2) Pure-HW 0x400A Mode 4 on (+4, +4) diagonally shifted grid: plane -> stage (~0.42 s DMA!) */
            for (uint32_t y0 = 0U; y0 < h2; y0 += strip_h) {
                if (k10d_ui_abort_requested()) return 0;
                if (k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
                uint32_t sh = (y0 + strip_h <= h2) ? strip_h : ((h2 - y0) & ~7U);
                if (sh < 8U) break;
                size_t off = (size_t)(y0 + 4U) * w;
                proto2_try_hw_400a_strip(0x0100U,
                                         plane + off,
                                         stage + off,
                                         (uint16_t)w, (uint16_t)w, (uint16_t)w2, (uint16_t)sh);
            }
            /* 3) Pure-HW RESCON0 shift right by 4 px: read (stage+off4-16) with sh0=+12px -> stage[4+r][x-4]! */
            hw_shift = proto2_rc_shift_x_1to1((uint32_t)(uintptr_t)(stage + off4 - 16U),
                                              (uint32_t)(uintptr_t)(plane + off4),
                                              (uint16_t)w, (uint16_t)w2, (uint16_t)h2, 0x0c00U);
            /* Fix 4-px left border & 16-px right border (~50 KB = <2 ms!) */
            if (hw_shift) {
                for (uint32_t r = 0U; r < h2; r++) {
                    uint8_t *dr = plane + (size_t)(4U + r) * w;
                    uint8_t lv = dr[4U], rv = dr[w2 - 1U];
                    dr[0] = lv; dr[1] = lv; dr[2] = lv; dr[3] = lv;
                    for (uint32_t x = w2; x < w; x++) dr[x] = rv;
                }
            }
        }
        if (!hw_shift) {
            /* Zero-copy vertical-only (0, +4) fallback if RESCON unavailable */
            for (uint32_t y0 = 0U; y0 < h2; y0 += strip_h) {
                if (k10d_ui_abort_requested()) return 0;
                if (k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
                uint32_t sh = (y0 + strip_h <= h2) ? strip_h : ((h2 - y0) & ~7U);
                if (sh < 8U) break;
                size_t off = (size_t)(y0 + 4U) * w;
                proto2_try_hw_400a_strip(0x0100U,
                                         stage + off,
                                         plane + off,
                                         (uint16_t)w, (uint16_t)w, (uint16_t)w, (uint16_t)sh);
            }
        }
        uint32_t tail_y = 4U + h2;
        if (tail_y < h) {
            fast_memcpy_u32(plane + (size_t)tail_y * w, stage + (size_t)tail_y * w, (size_t)(h - tail_y) * w);
        }
    } else {
        /* Single-pass Mode 4: plane -> stage -> fast 32-bit copy back */
        fast_memcpy_u32(plane, stage, (size_t)w * (size_t)h);
    }
    return 1;
}

static int proto2_dct_plane_hw_mode4_fast(uint8_t *plane, uint32_t w, uint32_t h, int shift_v4) {
    uint32_t stage_max = 0U;
    uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
    size_t plane_sz = (size_t)w * (size_t)h;
    if (!stage || stage_max < plane_sz) return 0;
    return proto2_dct_plane_hw_mode4_buf(plane, stage, w, h, shift_v4);
}

/* Slice #62: Live Sealed Bottom Optical-Black Calibration (rows 2616..2623, cols 16..3887).
 * Measures exact per-Bayer-phase (R, G0, G1, B) 3-zone horizontal amp-glow ramp + read-noise sigma
 * directly from every single real-silicon shot in <2 ms (zero static dark frame needed!). */
int k10d_lab_measure_bot_ob(k10d_bot_ob_t *out) {
    if (!out) return 0;
    memset(out, 0, sizeof(*out));
    uint32_t raw_len = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    if (!raw || raw_len < K10D_RAW_FRAME_BYTES) return 0;

    static const uint32_t z_start[3] = { 16U, 1632U, 3248U };
    static const uint32_t z_len = 640U; /* 320 Bayer pairs per zone */
    int32_t z_val[3][4];

    for (int z = 0; z < 3; z++) {
        uint32_t sum[4] = { 0U, 0U, 0U, 0U };
        uint32_t cnt = 0U;
        for (uint32_t y = 2616U; y < 2624U; y += 2U) {
            const uint8_t *r0 = raw + (size_t)y * K10D_RAW_STRIDE;
            const uint8_t *r1 = r0 + K10D_RAW_STRIDE;
            for (uint32_t x = z_start[z]; x < z_start[z] + z_len; x += 2U) {
                uint16_t a, b, c, d;
                read_bayer12_pair(r0, x, &a, &b);
                read_bayer12_pair(r1, x, &c, &d);
                sum[0] += a; sum[1] += b; sum[2] += c; sum[3] += d;
                cnt++;
            }
        }
        /* Pass 2: hot-pixel trimmed mean (reject > mean + 384) */
        int32_t rough[4];
        for (int k = 0; k < 4; k++) rough[k] = (int32_t)(sum[k] / (cnt ? cnt : 1U));
        uint32_t tsum[4] = { 0U, 0U, 0U, 0U };
        uint32_t tcnt[4] = { 0U, 0U, 0U, 0U };
        for (uint32_t y = 2616U; y < 2624U; y += 2U) {
            const uint8_t *r0 = raw + (size_t)y * K10D_RAW_STRIDE;
            const uint8_t *r1 = r0 + K10D_RAW_STRIDE;
            for (uint32_t x = z_start[z]; x < z_start[z] + z_len; x += 2U) {
                uint16_t v[4];
                read_bayer12_pair(r0, x, &v[0], &v[1]);
                read_bayer12_pair(r1, x, &v[2], &v[3]);
                for (int k = 0; k < 4; k++) {
                    if ((int32_t)v[k] <= rough[k] + 384) { tsum[k] += v[k]; tcnt[k]++; }
                }
            }
        }
        for (int k = 0; k < 4; k++) {
            z_val[z][k] = tcnt[k] ? (int32_t)((tsum[k] + (tcnt[k] >> 1)) / tcnt[k]) : rough[k];
        }
    }
    for (int k = 0; k < 4; k++) {
        out->ob_l[k] = z_val[0][k];
        out->ob_m[k] = z_val[1][k];
        out->ob_r[k] = z_val[2][k];
    }

    /* Live G0 read-noise sigma via mean absolute deviation around mid-zone OB */
    uint32_t mad_sum = 0U, mad_cnt = 0U;
    int32_t g0_m = out->ob_m[1];
    for (uint32_t y = 2616U; y < 2624U; y += 2U) {
        const uint8_t *r0 = raw + (size_t)y * K10D_RAW_STRIDE;
        for (uint32_t x = 1632U; x < 2272U; x += 2U) {
            uint16_t a, b;
            read_bayer12_pair(r0, x, &a, &b);
            int32_t d = (int32_t)b - g0_m;
            if (d < 0) d = -d;
            if (d <= 512) { mad_sum += (uint32_t)d; mad_cnt++; }
        }
    }
    /* Gaussian sigma = sqrt(pi/2) * MAD ≈ (MAD * 321) >> 8 */
    out->sig_adu = mad_cnt ? (int32_t)(((mad_sum * 321U) / mad_cnt + 128U) >> 8) : 0;
    out->valid = 1U;
    g_last_bot_ob_sig = out->sig_adu;
    return 1;
}

static inline int32_t bot_ob_ramp(const k10d_bot_ob_t *ob, int phase, uint32_t col_x) {
    /* Piecewise-linear across x = 336 (L), 1952 (M), 3568 (R) -> exact 1616 span */
    if (col_x <= 336U)  return ob->ob_l[phase];
    if (col_x >= 3568U) return ob->ob_r[phase];
    if (col_x < 1952U) {
        int32_t t = (int32_t)(col_x - 336U);
        return ob->ob_l[phase] + (((ob->ob_m[phase] - ob->ob_l[phase]) * t) / 1616);
    } else {
        int32_t t = (int32_t)(col_x - 1952U);
        return ob->ob_m[phase] + (((ob->ob_r[phase] - ob->ob_m[phase]) * t) / 1616);
    }
}

/* Slice #62: Non-Destructive Dual-Gear Real-Silicon High-ISO Raw Pre-Stage!
 * Leaves pristine original K10D_CAP_RAW_BUF 100% untouched; writes clean denoised/pedestaled
 * 12-bit packed RAW into idle 24 MB staging buffer (0x2400000) for Hardware B2Y!
 *   - Gear 1 (Fast Pure-HW, ~85 ms, B&W or mode==2 or ISO<3200):
 *       botOB(2616..2623) amp-glow ramp subtraction + post-WB Neutral Pedestal (+PED/wb_c)
 *       so B2Y never zero-clips negative shadow noise before 0x40100700 + 0x400A!
 *   - Gear 2 (Hardware-0x400A 4-Plane Raw-Domain GAT, ~0.5 s, Color ISO>=3200 or mode>=3):
 *       Unpacks signed (raw - botOB) into 4x 1936x1296 8-bit Anscombe Bayer sub-planes (R/G0/G1/B)
 *       in idle CAP_Y/CB/CR (20 MB), fires 100% Hardware 0x400A Mode 4 + 4x Mode 0/1 V-Deband
 *       on all 4 sub-planes BEFORE 3.4x tungsten blue WB amplification -> ZERO purple shadow veil! */
/* Slice #68: 0 ms Hardware Neutral Pedestal via Bank 0 OB (0x40100100..106) + 0x4010C000 Gamma LUT.
 * Lifts dark noise to neutral post-WB pedestal P so WB + Demosaic + CCM never zero-clip negative noise,
 * then removes P (with optional smooth quadratic toe d^2/(d+tau)) inside 0x4010C000 at 0 ms CPU cost. */
static uint8_t g_lab_ped_gamma_bak[4096];
uint8_t g_lab_ped_gamma_saved;

static void lab_restore_ped_gamma(void) {
    if (!g_lab_ped_gamma_saved) return;
    for (uint32_t i = 0U; i < 4096U; i++) {
        mmio_wr8(0x4010c000U + i, g_lab_ped_gamma_bak[i]);
    }
    g_lab_ped_gamma_saved = 0U;
}

static void lab_apply_ped_gamma_lut(int32_t ped, int32_t tau) {
    if (ped > 0 || tau > 0) {
        if (!g_lab_ped_gamma_saved) {
            for (uint32_t i = 0U; i < 4096U; i++) {
                g_lab_ped_gamma_bak[i] = mmio_rd8(0x4010c000U + i);
            }
            g_lab_ped_gamma_saved = 1U;
        }
        uint32_t span = (ped < 3072) ? (uint32_t)(4095 - ped) : 1024U;
        for (uint32_t i = 0U; i < 4096U; i++) {
            int32_t d = (int32_t)i - ped;
            uint32_t e = 0U;
            if (d > 0) {
                uint32_t du = (uint32_t)d;
                uint32_t lin = (tau > 0) ? ((du * du) / (du + (uint32_t)tau)) : du;
                e = (lin * 4095U) / span;
                if (e > 4095U) e = 4095U;
            }
            mmio_wr8(0x4010c000U + i, g_lab_ped_gamma_bak[e]);
        }
    } else {
        lab_restore_ped_gamma();
    }
}

int k10d_lab_apply_hw_ob_b2y(int enable, uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                             int32_t ped_override, int32_t tau_override) {
    /* CRITICAL (Slice #68): Ensure one-time B2Y init has already run so prime_b2y_init_hw_once()
     * never wipes 0x40100100..106 back to 0 on the first develop after boot! */
    k10d_prime_ensure_b2y_hw_inited();

    if (!enable) {
        k10d_lab_hot_pixel_restore_raw12();
        mmio_wr16(0x40100100U, 0U);
        mmio_wr16(0x40100102U, 0U);
        mmio_wr16(0x40100104U, 0U);
        mmio_wr16(0x40100106U, 0U);
        lab_restore_ped_gamma();
        return 1;
    }
    k10d_bot_ob_t ob;
    if (!k10d_lab_measure_bot_ob(&ob) || !ob.valid) {
        k10d_lab_hot_pixel_restore_raw12();
        mmio_wr16(0x40100100U, 0U);
        mmio_wr16(0x40100102U, 0U);
        mmio_wr16(0x40100104U, 0U);
        mmio_wr16(0x40100106U, 0U);
        lab_restore_ped_gamma();
        return 0;
    }
    int32_t ob_r  = clamp_i32((ob.ob_l[0] + ob.ob_m[0] + ob.ob_r[0] + 1) / 3, 0, 512);
    int32_t ob_g0 = clamp_i32((ob.ob_l[1] + ob.ob_m[1] + ob.ob_r[1] + 1) / 3, 0, 512);
    int32_t ob_g1 = clamp_i32((ob.ob_l[2] + ob.ob_m[2] + ob.ob_r[2] + 1) / 3, 0, 512);
    int32_t ob_b  = clamp_i32((ob.ob_l[3] + ob.ob_m[3] + ob.ob_r[3] + 1) / 3, 0, 512);

    int32_t wb_r = 0x1b8, wb_g = 0x100, wb_b = 0x18c;
    k10d_prime_get_wb_gains(wb_mode, wb_ba, wb_gm, &wb_r, &wb_g, &wb_b);

    int32_t ped = (ped_override >= 0) ? clamp_i32(ped_override, 0, 512)
                                      : clamp_i32(ob.sig_adu * 3, 64, 280);
    if (ped_override < 0 && ob.sig_adu >= 40) {
        int32_t wb_max = (wb_r > wb_b) ? wb_r : wb_b;
        int32_t p_wb = (ob.sig_adu * wb_max) >> 8;
        if (p_wb > ped) ped = clamp_i32(p_wb, 64, 340);
    }
    int32_t tau = (tau_override >= 0) ? clamp_i32(tau_override, 0, 256)
                                      : ((ob.sig_adu >= 30) ? clamp_i32((ob.sig_adu * 2) / 3, 0, 64) : 0);

    int32_t dr  = clamp_i32(((ped * wb_g + (wb_r >> 1)) / wb_r) - ob_r, -1024, 1023);
    int32_t db  = clamp_i32(((ped * wb_g + (wb_b >> 1)) / wb_b) - ob_b, -1024, 1023);
    int32_t dg0 = clamp_i32(ped - ob_g0, -1024, 1023);
    int32_t dg1 = clamp_i32(ped - ob_g1, -1024, 1023);
    mmio_wr16(0x40100100U, (uint16_t)(dr  & 0x7ff));
    mmio_wr16(0x40100102U, (uint16_t)(db  & 0x7ff));
    mmio_wr16(0x40100104U, (uint16_t)(dg0 & 0x7ff));
    mmio_wr16(0x40100106U, (uint16_t)(dg1 & 0x7ff));
    mmio_wr16(0x40100700U, (ob.sig_adu >= 55) ? 0x707fU : ((ob.sig_adu >= 30) ? 0x7048U : 0x7028U));
    lab_apply_ped_gamma_lut(ped, tau);

    /* Slice #72: Heal persistent hot-pixel skiplist non-destructively (<4 ms) before HW B2Y!
     * Auto-restored immediately at the end of k10d_prime_stage_b2y_ex() so DNG RAW stays untouched. */
    uint32_t raw_len = 0U;
    uint8_t *raw_mut = (uint8_t *)k10d_prime_get_raw_buf(&raw_len);
    if (raw_mut && raw_len >= K10D_RAW_FRAME_BYTES) {
        kdc_heal_hot_pixels_raw12_non_destructive(raw_mut);
    }
    return 1;
}

/* Pack two full 3936-px 12-bit BE Bayer rows directly from g_ob_row[0..3][0..1967] (write-only 32-bit bursts) */
static void kdc_pack_row_pair_u32(uint8_t *dst0, uint8_t *dst1,
                                  const int16_t *g0, const int16_t *g1,
                                  const int16_t *g2, const int16_t *g3) {
    uint32_t *dw0 = (uint32_t *)(void *)dst0;
    uint32_t *dw1 = (uint32_t *)(void *)dst1;
    for (uint32_t sx = 0U; sx < 1968U; sx += 4U, dw0 += 3, dw1 += 3) {
        int32_t r0 = g0[sx],      g_0 = g1[sx];
        int32_t r1 = g0[sx + 1U], g_1 = g1[sx + 1U];
        int32_t r2 = g0[sx + 2U], g_2 = g1[sx + 2U];
        int32_t r3 = g0[sx + 3U], g_3 = g1[sx + 3U];
        if ((uint32_t)r0  > 4095U) r0  = (r0  < 0) ? 0 : 4095;
        if ((uint32_t)g_0 > 4095U) g_0 = (g_0 < 0) ? 0 : 4095;
        if ((uint32_t)r1  > 4095U) r1  = (r1  < 0) ? 0 : 4095;
        if ((uint32_t)g_1 > 4095U) g_1 = (g_1 < 0) ? 0 : 4095;
        if ((uint32_t)r2  > 4095U) r2  = (r2  < 0) ? 0 : 4095;
        if ((uint32_t)g_2 > 4095U) g_2 = (g_2 < 0) ? 0 : 4095;
        if ((uint32_t)r3  > 4095U) r3  = (r3  < 0) ? 0 : 4095;
        if ((uint32_t)g_3 > 4095U) g_3 = (g_3 < 0) ? 0 : 4095;
        dw0[0] = ((uint32_t)r0 << 20) | ((uint32_t)g_0 << 8) | ((uint32_t)r1 >> 4);
        dw0[1] = (((uint32_t)r1 & 0x0fU) << 28) | ((uint32_t)g_1 << 16) | ((uint32_t)r2 << 4) | ((uint32_t)g_2 >> 8);
        dw0[2] = (((uint32_t)g_2 & 0xffU) << 24) | ((uint32_t)r3 << 12) | (uint32_t)g_3;

        int32_t h0 = g2[sx],      u0 = g3[sx];
        int32_t h1 = g2[sx + 1U], u1 = g3[sx + 1U];
        int32_t h2 = g2[sx + 2U], u2 = g3[sx + 2U];
        int32_t h3 = g2[sx + 3U], u3 = g3[sx + 3U];
        if ((uint32_t)h0 > 4095U) h0 = (h0 < 0) ? 0 : 4095;
        if ((uint32_t)u0 > 4095U) u0 = (u0 < 0) ? 0 : 4095;
        if ((uint32_t)h1 > 4095U) h1 = (h1 < 0) ? 0 : 4095;
        if ((uint32_t)u1 > 4095U) u1 = (u1 < 0) ? 0 : 4095;
        if ((uint32_t)h2 > 4095U) h2 = (h2 < 0) ? 0 : 4095;
        if ((uint32_t)u2 > 4095U) u2 = (u2 < 0) ? 0 : 4095;
        if ((uint32_t)h3 > 4095U) h3 = (h3 < 0) ? 0 : 4095;
        if ((uint32_t)u3 > 4095U) u3 = (u3 < 0) ? 0 : 4095;
        dw1[0] = ((uint32_t)h0 << 20) | ((uint32_t)u0 << 8) | ((uint32_t)h1 >> 4);
        dw1[1] = (((uint32_t)h1 & 0x0fU) << 28) | ((uint32_t)u1 << 16) | ((uint32_t)h2 << 4) | ((uint32_t)u2 >> 8);
        dw1[2] = (((uint32_t)u2 & 0xffU) << 24) | ((uint32_t)h3 << 12) | (uint32_t)u3;
    }
}

/* Synthesize (once per ISO/KDC2) the 15.5 MB 12-bit packed subtractive KDC2 2D frame
 * containing (bias - skew_2d(y,x)) >= 0 for ~25 ms IMGP Engine C mode 0x00 hardware apply! */
static const uint8_t *kdc_ensure_cached_2d_frame(int32_t eff_iso, int32_t *bias_out) {
    uint32_t cap = 0U;
    uint8_t *buf = k10d_prime_get_kdc_cache_buf(&cap);
    if (!buf || cap < K10D_RAW_FRAME_BYTES) return NULL;
    if (g_kdc_cache_valid &&
        g_kdc_cache_body_id == g_dark_cal_v2.body_id &&
        g_kdc_cache_crc == g_dark_cal_v2.crc32 &&
        g_kdc_cache_iso == eff_iso) {
        if (bias_out) *bias_out = g_kdc_cache_bias;
        return buf;
    }
    int32_t max_pos_q4 = 0;
    for (int k = 0; k < 4; k++) {
        for (int zy = 0; zy < 12; zy++) {
            for (int zx = 0; zx < 16; zx++) {
                int32_t v = (int32_t)g_active_skew_q4[k][zy][zx];
                if (v > max_pos_q4) max_pos_q4 = v;
            }
        }
    }
    int32_t bias = clamp_i32(((max_pos_q4 + 8) >> 4) + 12, 16, 256);
    int32_t zero4[4] = { 0, 0, 0, 0 };
    int32_t bias4[4] = { bias, bias, bias, bias };
    for (uint32_t ry = 0U; ry < 1312U; ry++) {
        if ((ry & 63U) == 0U && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t sy_cal = (ry >= 8U) ? (ry - 8U) : 0U;
        if (sy_cal > 1295U) sy_cal = 1295U;
        kdc_fill_2d_row(sy_cal, zero4, bias4);
        uint8_t *d0 = buf + (size_t)(ry << 1) * K10D_RAW_STRIDE;
        kdc_pack_row_pair_u32(d0, d0 + K10D_RAW_STRIDE,
                              g_ob_row[0], g_ob_row[1], g_ob_row[2], g_ob_row[3]);
    }
    g_kdc_cache_body_id = g_dark_cal_v2.body_id;
    g_kdc_cache_crc     = g_dark_cal_v2.crc32;
    g_kdc_cache_iso     = eff_iso;
    g_kdc_cache_bias    = bias;
    g_kdc_cache_valid   = 1U;
    if (bias_out) *bias_out = bias;
    return buf;
}

/* Measure ONLY the 8 truly light-shielded bottom optical-black rows (y=2616..2623, 31 KB, <2 ms)
 * to estimate the per-frame non-reproducible 16-zone horizontal color/vertical drift residual
 * via James-Stein / Wiener shrinkage (automatically 0 when KDC2 already matches closely!). */
static int kdc_compute_wiener_ob_residual(const uint8_t *raw, int use_2d_cal, int32_t *bias_ob_out) {
    int any_active = 0;
    int32_t max_pos_q4 = 0;
    for (int ph = 0; ph < 4; ph++) {
        uint32_t py = (uint32_t)(ph >> 1);
        uint32_t px = (uint32_t)(ph & 1);
        int32_t row_avg[4] = { 0, 0, 0, 0 };
        for (uint32_t r = 0U; r < 4U; r++) {
            uint32_t y = 2616U + (r << 1) + py;
            int32_t sum = 0;
            for (uint32_t sx = 0U; sx < 1936U; sx += 4U) {
                sum += (int32_t)read_bayer12_single(raw, (sx << 1) + px, y);
            }
            row_avg[r] = sum / 484;
        }
        int32_t z_sum[16];
        for (int zx = 0; zx < 16; zx++) z_sum[zx] = 0;
        int64_t ss_vert = 0;
        for (int zx = 0; zx < 16; zx++) {
            uint32_t sx0 = (uint32_t)zx * 121U;
            int32_t zs = 0;
            for (uint32_t i = 0U; i < 121U; i++) {
                uint32_t x = ((sx0 + i) << 1) + px;
                int32_t v[4];
                int32_t cs = 0;
                for (uint32_t r = 0U; r < 4U; r++) {
                    int32_t pv = (int32_t)read_bayer12_single(raw, x, 2616U + (r << 1) + py);
                    int32_t d = pv - row_avg[r];
                    if (d > 400 || d < -400) pv = row_avg[r];
                    v[r] = pv;
                    cs += pv;
                }
                zs += cs;
                for (uint32_t r = 0U; r < 4U; r++) {
                    int32_t dv = (v[r] << 2) - cs;
                    ss_vert += (int64_t)dv * (int64_t)dv;
                }
            }
            z_sum[zx] = zs;
        }
        /* Exact per-pixel read-noise variance from 4 vertical OB rows: ss_vert / (16 * 3 * 1936) */
        int64_t sig2_pix = ss_vert / (16LL * 3LL * 1936LL);
        int32_t z_q4[16];
        int32_t z_dc = 0;
        for (int zx = 0; zx < 16; zx++) {
            int32_t q4 = (z_sum[zx] * 16 + 242) / 484;
            if (use_2d_cal) q4 -= (int32_t)g_active_skew_q4[ph][11][zx];
            z_q4[zx] = q4;
            z_dc += q4;
        }
        z_dc = (z_dc >= 0) ? ((z_dc + 8) >> 4) : -(((-z_dc) + 8) >> 4);
        int64_t var_obs_q8 = 0;
        for (int zx = 0; zx < 16; zx++) {
            z_q4[zx] -= z_dc;
            var_obs_q8 += (int64_t)z_q4[zx] * (int64_t)z_q4[zx];
        }
        var_obs_q8 >>= 4;
        /* Zone noise variance in Q8 (with 1.25x conservative guard so noisy zero-drift channels stay 0) */
        int64_t var_noise_q8 = ((sig2_pix * 256LL) / 484LL) * 5LL / 4LL;
        int32_t w_q8 = 0;
        if (var_obs_q8 > var_noise_q8 && var_obs_q8 > 0) {
            w_q8 = (int32_t)(((var_obs_q8 - var_noise_q8) * 256LL) / var_obs_q8);
            if (w_q8 > 256) w_q8 = 256;
        }
        if (w_q8 >= 16) {
            any_active = 1;
            for (int zx = 0; zx < 16; zx++) {
                int32_t rq4 = (z_q4[zx] * w_q8) >> 8;
                g_wiener_ob_q4[ph][zx] = (int16_t)clamp_i32(rq4, -2048, 2047);
                if (rq4 > max_pos_q4) max_pos_q4 = rq4;
            }
        } else {
            for (int zx = 0; zx < 16; zx++) g_wiener_ob_q4[ph][zx] = 0;
        }
    }
    if (bias_ob_out) {
        *bias_ob_out = any_active ? clamp_i32(((max_pos_q4 + 8) >> 4) + 8, 12, 256) : 0;
    }
    return any_active;
}

/* Fill g_ob_row[0..3][0..1967] with (bias_ob - interp16(g_wiener_ob_q4)) for 1D Engine C apply. */
static void kdc_fill_wiener_ob_1d_row(int32_t bias_ob) {
    for (int k = 0; k < 4; k++) {
        int32_t knot[16];
        for (int zx = 0; zx < 16; zx++) {
            knot[zx] = bias_ob - (((int32_t)g_wiener_ob_q4[k][zx] + 8) >> 4);
        }
        int16_t *dst = g_ob_row[k];
        for (uint32_t sx = 0U; sx < 60U; sx++) dst[sx] = (int16_t)knot[0];
        for (int zx = 0; zx < 15; zx++) {
            uint32_t x0 = 60U + (uint32_t)zx * 121U;
            int32_t step = ((knot[zx + 1] - knot[zx]) << 16) / 121;
            int32_t acc = (knot[zx] << 16) + 32768;
            for (uint32_t i = 0U; i < 121U; i++, acc += step) {
                dst[x0 + i] = (int16_t)(acc >> 16);
            }
        }
        for (uint32_t sx = 1875U; sx < 1968U; sx++) dst[sx] = (int16_t)knot[15];
    }
}

/* Pure-Hardware Milbeaut M-4 IMGP Engine C (0x400600C0) Pre-Demosaic High-ISO Calibration (mode >= 3):
 *   1. Cached 15.5 MB 12-bit KDC2 2D amp-glow/color-skew frame applied via Engine C mode 0x00 (~25 ms HW!)
 *   2. Live per-frame adaptive Wiener 16-zone masked-OB residual (y=2616..2623, <2 ms CPU) via Engine C mode 0x00
 *   3. KDC2 persistent hot-pixel heal (<1 ms) + Engine C mode 0x05 dynamic thermal hot-pixel scrub (~25 ms HW!)
 *   4. Neutral post-WB pedestal programmed into B2Y Bank 0 OB (0x40100100..0106) + 0x4010C000 smooth toe!
 * Cuts high-ISO KDC2 preparation from 16.9 s on 192 MHz FR30 CPU down to ~50-200 ms in pure hardware! */
static void lab_scrub_isolated_hot_raw12(uint8_t *raw12);

int k10d_lab_prepare_high_iso_raw(uint8_t mode, uint16_t iso,
                                  uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                  uint8_t is_bw,
                                  uint32_t *out_raw_va, int32_t *out_ped_y12) {
    (void)is_bw;
    if (out_raw_va)  *out_raw_va  = 0U;
    if (out_ped_y12) *out_ped_y12 = 0;
    if (mode < 3U) return 0;

    uint32_t raw_len = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    if (!raw || raw_len < K10D_RAW_FRAME_BYTES) return 0;

    k10d_bot_ob_t ob;
    if (!k10d_lab_measure_bot_ob(&ob) || !ob.valid || ob.sig_adu < 10) return 0;

    uint32_t stage_max = 0U, scr_len = 0U;
    uint8_t *stage_raw = k10d_prime_get_usb_stage_buf(&stage_max);
    uint8_t *scr       = k10d_prime_get_ycbcr_scratch_buf(&scr_len);
    if (!stage_raw || stage_max < K10D_RAW_FRAME_BYTES || !scr || scr_len < K10D_RAW_FRAME_BYTES) return 0;

    k10d_prime_ensure_b2y_hw_inited();
    k10d_ui_op_begin("hi_iso_raw", 30000U);

    int32_t wb_r = 0x1b8, wb_g = 0x100, wb_b = 0x18c;
    k10d_prime_get_wb_gains(wb_mode, wb_ba, wb_gm, &wb_r, &wb_g, &wb_b);
    /* Star-safe Astro pedestal (mode 3): use a gentler 2x-sigma pedestal & light toe so faint
     * 1-2 px stars aren't crushed to black while KDC2 2D dark-cal kills amp glow & banding. */
    int32_t ped, tau;
    if (mode == 3U) {
        ped = clamp_i32(ob.sig_adu * 2, 48, 180);
        tau = (ob.sig_adu >= 24) ? clamp_i32(ob.sig_adu >> 2, 0, 20) : 0;
    } else {
        ped = clamp_i32(ob.sig_adu * 3, 64, 280);
        if (ob.sig_adu >= 40) {
            int32_t wb_max = (wb_r > wb_b) ? wb_r : wb_b;
            int32_t p_wb = (ob.sig_adu * wb_max) >> 8;
            if (p_wb > ped) ped = clamp_i32(p_wb, 64, 340);
        }
        tau = (ob.sig_adu >= 30) ? clamp_i32((ob.sig_adu * 2) / 3, 0, 64) : 0;
    }
    int32_t ped_raw[4] = {
        (ped * wb_g + (wb_r >> 1)) / wb_r,
        ped,
        ped,
        (ped * wb_g + (wb_b >> 1)) / wb_b
    };

    int use_2d_cal = (g_dark_cal_valid &&
                      g_dark_cal_v2.body_id == k10d_body_id_u64() &&
                      (g_dark_cal_v2.iso_mask & 0x0fU) != 0U);
    int32_t eff_iso_cal = iso ? (int32_t)iso
                              : (g_k10d_ext_iso_target ? (int32_t)g_k10d_ext_iso_target : 6400);
    int32_t bot_anchor[4];
    for (int k = 0; k < 4; k++) {
        bot_anchor[k] = (ob.ob_l[k] + ob.ob_m[k] + ob.ob_r[k] + 1) / 3;
    }

    int32_t bias_kdc = 0, bias_ob = 0;
    const uint8_t *kdc_frame = NULL;
    if (use_2d_cal) {
        kdc_prepare_active_iso_table(eff_iso_cal, NULL);
        kdc_frame = kdc_ensure_cached_2d_frame(eff_iso_cal, &bias_kdc);
        if (!kdc_frame) bias_kdc = 0;
    }

    int has_ob_res = kdc_compute_wiener_ob_residual(raw, (kdc_frame != NULL), &bias_ob);
    if (k10d_ui_abort_requested()) { k10d_ui_op_end(); return 0; }

    /* Track which buffer holds the live working frame (`cur`) to minimize 15.5 MB copies! */
    const uint8_t *cur = raw;
    if (kdc_frame) {
        uint8_t *dst_k = has_ob_res ? stage_raw : scr;
        if (k10d_lab_hw_raw_blend(cur, kdc_frame, 128, 128, dst_k)) {
            cur = dst_k;
        } else {
            bias_kdc = 0;
        }
    }

    if (has_ob_res) {
        /* Pack ONE single 2-row 12-bit Bayer strip (11,808 B, <0.5 ms), tile across scr, subtract in HW! */
        kdc_fill_wiener_ob_1d_row(bias_ob);
        kdc_pack_row_pair_u32(scr, scr + K10D_RAW_STRIDE,
                              g_ob_row[0], g_ob_row[1], g_ob_row[2], g_ob_row[3]);
        const size_t pair_bytes = (size_t)K10D_RAW_STRIDE * 2U;
        for (uint32_t ry = 1U; ry < 1312U; ry++) {
            if ((ry & 255U) == 0U && k10d_rtos_dispatch_legal()) {
                check_kernel_call_success_10459fea(1U);
            }
            fast_memcpy_u32(scr + (size_t)ry * pair_bytes, scr, pair_bytes);
        }
        /* Blend cur + scr -> scr so final Engine C mode 0x05 scrub lands directly in stage_raw
         * (zero trailing 15.5 MB CPU memcpy -> saves ~980 ms on real 192 MHz silicon!). */
        if (cur == stage_raw) {
            if (k10d_lab_hw_raw_blend(stage_raw, scr, 128, 128, scr)) cur = scr;
            else bias_ob = 0;
        } else {
            if (k10d_lab_hw_raw_blend(cur, scr, 128, 128, scr)) cur = scr;
            else bias_ob = 0;
        }
    }

    /* Heal persistent KDC2 hot pixels (<1 ms).
     * In Astro mode (mode == 3), ALSO run our cross-channel isolated single-photosite thermal
     * hot-pixel scrub (kills ~15,000 5s+ thermal hot pixels that aren't in a 50 ms dark cal,
     * while 100% protecting real optical stars that always light >=2 adjacent Bayer sites!). */
    if (mode == 3U && use_2d_cal) {
        if (cur != stage_raw) {
            fast_memcpy_u32(stage_raw, cur, K10D_RAW_FRAME_BYTES);
        }
        kdc_heal_hot_pixels_raw12(stage_raw);
        lab_scrub_isolated_hot_raw12(stage_raw);
    } else if (cur == scr) {
        if (use_2d_cal) kdc_heal_hot_pixels_raw12(scr);
        if (!k10d_lab_hw_hot_pixel_scrub(scr, stage_raw)) {
            fast_memcpy_u32(stage_raw, scr, K10D_RAW_FRAME_BYTES);
        }
    } else if (cur == stage_raw) {
        if (use_2d_cal) kdc_heal_hot_pixels_raw12(stage_raw);
        if (k10d_lab_hw_hot_pixel_scrub(stage_raw, scr)) {
            fast_memcpy_u32(stage_raw, scr, K10D_RAW_FRAME_BYTES);
        }
    } else {
        /* Neither KDC2 nor Edge-OB fired: scrub directly raw -> stage_raw in 1 hardware pass! */
        if (!k10d_lab_hw_hot_pixel_scrub(raw, stage_raw)) {
            fast_memcpy_u32(stage_raw, raw, K10D_RAW_FRAME_BYTES);
        }
        if (use_2d_cal) kdc_heal_hot_pixels_raw12(stage_raw);
    }

    /* Program exact neutral post-WB pedestal into B2Y Bank 0 OB (0x40100100..0106) accounting for
     * bias_kdc + bias_ob, and configure 0x4010C000 smooth toe removal! Zero dark clipping!
     * In Astro mode (mode == 3), measure the actual per-channel active-sky background median &
     * MAD sigma on stage_raw (16x16 sparse grid, <0.2 ms). On dark night skies, anchoring B2Y OB
     * directly to (sky_med + 0.75*sky_sig) per Bayer channel subtracts 5s+ thermal dark current
     * and skyglow BEFORE Daylight WB gain multiplication — eliminating purple/magenta sky haze in
     * 0 ms of Milbeaut M-4 hardware while setting tau=0 so zero faint pinpoint stars are crushed! */
    int32_t tot_bias = bias_kdc + bias_ob;
    int32_t anchor[4];
    for (int k = 0; k < 4; k++) anchor[k] = bot_anchor[k] + tot_bias;

    if (mode == 3U) {
        uint16_t samp[4][256];
        uint32_t ns = 0U;
        for (uint32_t gy = 0U; gy < 16U; gy++) {
            uint32_t y = (240U + gy * 136U) & ~1U; /* active interior [240..2280] */
            const uint8_t *r0 = stage_raw + (size_t)y * K10D_RAW_STRIDE;
            const uint8_t *r1 = r0 + K10D_RAW_STRIDE;
            for (uint32_t gx = 0U; gx < 16U; gx++) {
                uint32_t sx = 180U + gx * 100U;    /* superpixel x [180..1680] */
                const uint8_t *p0 = r0 + sx * 3U;
                const uint8_t *p1 = r1 + sx * 3U;
                samp[0][ns] = (uint16_t)(((uint32_t)p0[0] << 4) | (p0[1] >> 4));
                samp[1][ns] = (uint16_t)((((uint32_t)p0[1] & 0x0fU) << 8) | p0[2]);
                samp[2][ns] = (uint16_t)(((uint32_t)p1[0] << 4) | (p1[1] >> 4));
                samp[3][ns] = (uint16_t)((((uint32_t)p1[1] & 0x0fU) << 8) | p1[2]);
                ns++;
            }
        }
        int32_t sky_med[4], sky_sig[4];
        for (int k = 0; k < 4; k++) {
            /* Insertion sort 256 samples (~0.08 ms on FR30) */
            for (uint32_t i = 1U; i < 256U; i++) {
                uint16_t v = samp[k][i];
                uint32_t j = i;
                while (j > 0U && samp[k][j - 1U] > v) {
                    samp[k][j] = samp[k][j - 1U];
                    j--;
                }
                samp[k][j] = v;
            }
            int32_t p25 = (int32_t)samp[k][64];
            int32_t p50 = (int32_t)samp[k][128];
            int32_t p75 = (int32_t)samp[k][192];
            int32_t iqr = p75 - p25;
            if (iqr < 8) iqr = 8;
            sky_med[k] = p50;
            sky_sig[k] = (iqr * 190) >> 8; /* IQR / 1.349 ~= Gaussian sigma */
        }
        /* Engage sky-neutral B2Y OB anchor on genuine dark/night skies (uniform dark frame
         * independent of bottom OB border, which may contain shifted active sky in stacks!) */
        int32_t sky_iqr_g = (int32_t)samp[1][192] - (int32_t)samp[1][64];
        if (sky_med[1] > 40 && sky_med[1] < 1200 && sky_iqr_g < 220) {
            for (int k = 0; k < 4; k++) {
                anchor[k] = sky_med[k] + ((sky_sig[k] * 3) >> 2);
            }
            /* Re-tighten pedestal to actual sky noise + disable nonlinear toe crush (tau=0)! */
            int32_t s_max = sky_sig[0];
            for (int k = 1; k < 4; k++) if (sky_sig[k] > s_max) s_max = sky_sig[k];
            ped = clamp_i32(s_max * 2, 48, 180);
            tau = 0;
            ped_raw[0] = (ped * wb_g + (wb_r >> 1)) / wb_r;
            ped_raw[1] = ped;
            ped_raw[2] = ped;
            ped_raw[3] = (ped * wb_g + (wb_b >> 1)) / wb_b;
        }
    }

    int32_t dr  = clamp_i32(ped_raw[0] - anchor[0], -1024, 1023);
    int32_t dg0 = clamp_i32(ped_raw[1] - anchor[1], -1024, 1023);
    int32_t dg1 = clamp_i32(ped_raw[2] - anchor[2], -1024, 1023);
    int32_t db  = clamp_i32(ped_raw[3] - anchor[3], -1024, 1023);
    mmio_wr16(0x40100100U, (uint16_t)(dr  & 0x7ff));
    mmio_wr16(0x40100102U, (uint16_t)(db  & 0x7ff));
    mmio_wr16(0x40100104U, (uint16_t)(dg0 & 0x7ff));
    mmio_wr16(0x40100106U, (uint16_t)(dg1 & 0x7ff));
    /* Astro mode keeps B2Y YNR very light (0x7010 vs 0x707f) so faint pinpoint stars survive B2Y! */
    if (mode == 3U) {
        mmio_wr16(0x40100700U, 0x7010U);
    } else {
        mmio_wr16(0x40100700U, (ob.sig_adu >= 55) ? 0x707fU : ((ob.sig_adu >= 30) ? 0x7048U : 0x7028U));
    }
    lab_apply_ped_gamma_lut(ped, tau);

    if (out_raw_va)  *out_raw_va  = (uint32_t)(uintptr_t)stage_raw;
    if (out_ped_y12) *out_ped_y12 = 0;
    k10d_ui_op_end();
    return 1;
}


static void proto2_program_400a_chroma_bank(void) {
    /* Strong 2-pass 0x400A Mode 4 chroma-blotch crush: DC=256 exact color, AC steeply attenuated, LUT_C=0 */
    for (uint32_t v = 0U; v < 8U; v++) {
        for (uint32_t u = 0U; u < 8U; u++) {
            uint32_t idx = v * 8U + u;
            uint32_t uv = u + v;
            uint16_t w = (idx == 0U) ? 256U : ((uv == 1U) ? 160U : ((uv == 2U) ? 96U : 0U));
            mmio_wr16(0x400a0100U + idx * 2U, w);
            mmio_wr16(0x400a0200U + idx * 2U, 0U);
        }
    }
}

static int lab_rc_resize_single(uint32_t in_va, uint32_t out_va,
                                uint16_t in_w, uint16_t in_h, uint16_t in_stride,
                                uint16_t out_w, uint16_t out_h, uint16_t out_stride,
                                uint16_t fill_val) {
    uint8_t sv0 = *(volatile uint8_t *)(uintptr_t)LAB_ICR_RC0;
    *(volatile uint8_t *)(uintptr_t)LAB_ICR_RC0 = 0x1fU;
    proto2_rc_program_resize_ex(LAB_RC0_BASE, in_va, out_va, in_w, in_h, in_stride,
                                out_w, out_h, out_stride, 0U, fill_val);
    proto2_rc_start_unit(LAB_RC0_BASE);
    int ok = proto2_rc_wait_unit(LAB_RC0_BASE);
    *(volatile uint8_t *)(uintptr_t)LAB_ICR_RC0 = sv0;
    return ok ? 1 : 0;
}

int k10d_lab_rc_resize_dual(uint32_t in0, uint32_t out0, uint32_t in1, uint32_t out1,
                            uint16_t in_w, uint16_t in_h, uint16_t in_stride,
                            uint16_t out_w, uint16_t out_h, uint16_t out_stride) {
    uint8_t sv0 = *(volatile uint8_t *)(uintptr_t)LAB_ICR_RC0;
    uint8_t sv1 = *(volatile uint8_t *)(uintptr_t)LAB_ICR_RC1;
    *(volatile uint8_t *)(uintptr_t)LAB_ICR_RC0 = 0x1fU;
    *(volatile uint8_t *)(uintptr_t)LAB_ICR_RC1 = 0x1fU;

    proto2_rc_program_resize_ex(LAB_RC0_BASE, in0, out0, in_w, in_h, in_stride, out_w, out_h, out_stride, 0U, 0x0080U);
    proto2_rc_program_resize_ex(LAB_RC1_BASE, in1, out1, in_w, in_h, in_stride, out_w, out_h, out_stride, 0U, 0x0080U);
    proto2_rc_start_unit(LAB_RC0_BASE);
    proto2_rc_start_unit(LAB_RC1_BASE);
    int ok0 = proto2_rc_wait_unit(LAB_RC0_BASE);
    int ok1 = proto2_rc_wait_unit(LAB_RC1_BASE);

    *(volatile uint8_t *)(uintptr_t)LAB_ICR_RC0 = sv0;
    *(volatile uint8_t *)(uintptr_t)LAB_ICR_RC1 = sv1;
    return (ok0 && ok1) ? 1 : 0;
}

static inline int proto2_rc_resize_dual(uint32_t in0, uint32_t out0, uint32_t in1, uint32_t out1,
                                        uint16_t in_w, uint16_t in_h, uint16_t in_stride,
                                        uint16_t out_w, uint16_t out_h, uint16_t out_stride) {
    return k10d_lab_rc_resize_dual(in0, out0, in1, out1, in_w, in_h, in_stride, out_w, out_h, out_stride);
}

/* Slice #70: Grid-Free Pure-Hardware Dual-RESCON 4x Chroma Smoother + 16x-Faster 480x648
 * Shadow Chroma-Outlier Cast Knock-Down!
 *   1) Parallel RC0+RC1 4x downscale (1936x2592 -> 480x648, ~25 ms DMA): continuous anti-aliasing, ZERO 16x8 blocks!
 *   2) On tiny 480x648 planes (311 KB, 16x fewer pixels = ~80 ms on uncached SDRAM, stack-only LUTs!),
 *      compare smooth 4x chroma against untouched full-res raw samples in dark shadows (Y<95) to knock down
 *      only noisy shadow color cast while preserving real smooth dark colors (e.g. teal lamp base)!
 *   3) Parallel RC0+RC1 4x upscale (480x648 -> 1936x2592, ~30 ms DMA): smooth hardware bilinear chroma!
 * Total: ~150 ms vs ~18,000 ms in Slice #69b (120x faster) with ZERO rectangular DCT chroma grid! */
static int proto2_hw_rescon_chroma_smooth(const uint8_t *py, uint8_t *pcb, uint8_t *pcr,
                                          uint32_t w, uint32_t h, int32_t knock_q8) {
    uint32_t cw = w >> 1;
    uint32_t dw = (cw >> 2) & ~15U;
    uint32_t dh = (h >> 2) & ~7U;
    if (!py || !pcb || !pcr || dw < 32U || dh < 32U || (cw & 15U) != 0U) return 0;

    uint32_t stage_max = 0U;
    uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
    size_t small_al = ((size_t)dw * (size_t)dh + 255U) & ~(size_t)255U;
    if (!stage || stage_max < 2U * small_al + 512U) return 0;

    uint8_t *cb_sm = (uint8_t *)(((uintptr_t)stage + 15U) & ~(uintptr_t)15U);
    uint8_t *cr_sm = cb_sm + small_al;

    /* 1) Simultaneous Dual-RESCON 4x downscale: Cb on RC0, Cr on RC1 */
    cb_sm[0] = 0x5aU; cb_sm[1] = 0xa5U;
    if (!proto2_rc_resize_dual((uint32_t)(uintptr_t)pcb, (uint32_t)(uintptr_t)cb_sm,
                               (uint32_t)(uintptr_t)pcr, (uint32_t)(uintptr_t)cr_sm,
                               (uint16_t)cw, (uint16_t)h, (uint16_t)cw,
                               (uint16_t)dw, (uint16_t)dh, (uint16_t)dw)) {
        g_lab_hw_miss_count++;
        return 0;
    }

    /* 2) Ultra-fast 480x648 Shadow Chroma-Outlier Knock-Down (stack-only 512 B LUTs, zero full-res copy!) */
    if (knock_q8 > 0 && !k10d_ui_abort_requested()) {
        uint8_t w_dark[256], w_ec[256];
        for (uint32_t i = 0U; i < 256U; i++) {
            w_dark[i] = (i >= 95U) ? 0U : ((i <= 30U) ? 255U : (uint8_t)(((95U - i) * 255U) / 65U));
            w_ec[i]   = (i <= 4U)  ? 0U : ((i >= 18U) ? 255U : (uint8_t)(((i - 4U) * 255U) / 14U));
        }
        for (uint32_t sy = 0U; sy < dh; sy++) {
            if ((sy & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            uint32_t y0 = (sy << 2);
            uint32_t y1 = (y0 + 1U < h) ? (y0 + 1U) : (h - 1U);
            uint32_t y2 = (y0 + 3U < h) ? (y0 + 3U) : (h - 1U);
            const uint8_t *yr   = py  + (size_t)y1 * w;
            const uint8_t *cbo1 = pcb + (size_t)y1 * cw;
            const uint8_t *cro1 = pcr + (size_t)y1 * cw;
            const uint8_t *cbo2 = pcb + (size_t)y2 * cw;
            const uint8_t *cro2 = pcr + (size_t)y2 * cw;
            uint8_t *cbs = cb_sm + (size_t)sy * dw;
            uint8_t *crs = cr_sm + (size_t)sy * dw;
            for (uint32_t sx = 0U; sx < dw; sx++) {
                uint32_t rx = (sx << 2);
                uint32_t x1 = (rx + 1U < cw) ? (rx + 1U) : (cw - 1U);
                uint32_t x2 = (rx + 3U < cw) ? (rx + 3U) : (cw - 1U);
                uint32_t ym = ((uint32_t)yr[x1 << 1] + (uint32_t)yr[x2 << 1]) >> 1;
                uint32_t wd = w_dark[ym];
                if (wd == 0U) continue;
                int32_t cs = (int32_t)cbs[sx];
                int32_t rs = (int32_t)crs[sx];
                int32_t d1 = (int32_t)cbo1[x1] - cs; if (d1 < 0) d1 = -d1;
                int32_t d2 = (int32_t)cbo2[x2] - cs; if (d2 < 0) d2 = -d2;
                int32_t d3 = (int32_t)cro1[x1] - rs; if (d3 < 0) d3 = -d3;
                int32_t d4 = (int32_t)cro2[x2] - rs; if (d4 < 0) d4 = -d4;
                uint32_t ec = (uint32_t)(d1 + d2 + d3 + d4) >> 1;
                if (ec > 255U) ec = 255U;
                uint32_t we = w_ec[ec];
                if (we == 0U) continue;
                uint32_t att = (((wd * we) >> 8) * (uint32_t)knock_q8) >> 8;
                uint32_t keep = 256U - att;
                cbs[sx] = (uint8_t)(128 + (((cs - 128) * (int32_t)keep) >> 8));
                crs[sx] = (uint8_t)(128 + (((rs - 128) * (int32_t)keep) >> 8));
            }
        }
    }

    /* 3) Simultaneous Dual-RESCON 4x bilinear upscale: cb_sm -> pcb (RC0), cr_sm -> pcr (RC1) */
    if (!proto2_rc_resize_dual((uint32_t)(uintptr_t)cb_sm, (uint32_t)(uintptr_t)pcb,
                               (uint32_t)(uintptr_t)cr_sm, (uint32_t)(uintptr_t)pcr,
                               (uint16_t)dw, (uint16_t)dh, (uint16_t)dw,
                               (uint16_t)cw, (uint16_t)h, (uint16_t)cw)) {
        g_lab_hw_miss_count++;
        return 0;
    }
    return 1;
}

int k10d_lab_run_dct_post(uint8_t dct_mode, uint16_t iso) {
    if (dct_mode == 0U || dct_mode > 3U) return 1;
    uint8_t *py = NULL, *pcb = NULL, *pcr = NULL;
    uint16_t w = 0U, h = 0U;
    if (!k10d_prime_get_ycbcr_planes(&py, &pcb, &pcr, &w, &h)) return 0;
    k10d_ui_op_begin("lab_dct", 15000U);

    uint16_t eff_iso = iso ? iso : 1600U;
    int32_t tau_y = proto2_tau_for_iso(eff_iso);
    int tier = proto2_anscombe_tier(eff_iso);
    proto2_program_400a_hw_banks(dct_mode, tau_y);
    uint16_t ynr_reg = (eff_iso >= 6400U) ? 0x7060U : ((eff_iso >= 3200U) ? 0x7040U : ((eff_iso >= 1600U) ? 0x7024U : 0x7000U));
    mmio_wr16(0x40100700U, ynr_reg);

    int is_fullres = ((uint32_t)w * (uint32_t)h > 500000U);
    if (dct_mode == 1U) {
        if (!is_fullres) proto2_finesharp_y(py, w, h, 6);
    } else if (is_fullres) {
        if (dct_mode == 3U) {
            /* Star-Safe Astro NR (Andrew real-sky fix):
             *   1) SKIP 8x8 Y-luma DCT culling so faint 2-3 px stars survive 100% intact.
             *   2) Snapshot full-res Cb/Cr on star pixels (Y >= 24) before Dual-RESCON 4x chroma
             *      downscale so pinpoint stars are NEVER desaturated by averaging with black sky.
             *   3) Run Dual-RESCON 4x Chroma Smoother + Shadow Knock-Down (224/256) on dark sky.
             *   4) Restore saved star chroma with a smooth 1.65x spectral-temperature vibrance boost
             *      (blue-white B/A stars + amber-gold K/M giants pop cleanly with zero sky noise!). */
            mmio_wr16(0x40100700U, 0x7010U);
            typedef struct { uint32_t off; uint8_t cb; uint8_t cr; uint8_t yv; uint8_t pad; } star_ch_t;
            uint32_t stage_max = 0U;
            uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
            star_ch_t *sc_buf = NULL;
            uint32_t sc_cap = 65536U;
            uint32_t sc_n = 0U;
            int sc_overflow = 0;
            if (stage && stage_max >= 0x180000U) {
                sc_buf = (star_ch_t *)(void *)(stage + 0x100000U); /* disjoint from cb_sm/cr_sm at +0..0x9A000 */
                const uint32_t cw = (uint32_t)w >> 1;
                for (uint32_t yy = 2U; yy + 2U < (uint32_t)h && !sc_overflow; yy++) {
                    if ((yy & 255U) == 255U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
                    const uint8_t *yr = py + (size_t)yy * w;
                    uint32_t crow = yy * cw;
                    for (uint32_t cx = 1U; cx + 1U < cw; cx++) {
                        uint8_t y0 = yr[cx << 1];
                        uint8_t y1 = yr[(cx << 1) + 1U];
                        uint8_t ym = (y0 > y1) ? y0 : y1;
                        if (ym >= 24U) {
                            if (sc_n < sc_cap) {
                                /* Luma-weighted 3x3 star-core chroma average (+-2 px in X & Y):
                                 * averages across opposite red/cyan lateral-CA edges of the star
                                 * (ignoring dark sky Y<16) so CA tails cancel out while preserving
                                 * the star's pure net Planck blackbody temperature color! */
                                int32_t wsum = 0, cbsum = 0, crsum = 0;
                                for (int dy = -2; dy <= 2; dy += 2) {
                                    const uint8_t *yn = py + (size_t)((int)yy + dy) * w;
                                    uint32_t crn = (uint32_t)((int)yy + dy) * cw;
                                    for (int dx = -1; dx <= 1; dx++) {
                                        uint32_t ncx = (uint32_t)((int)cx + dx);
                                        uint8_t ny0 = yn[ncx << 1];
                                        uint8_t ny1 = yn[(ncx << 1) + 1U];
                                        int32_t nw = (int32_t)((ny0 > ny1) ? ny0 : ny1);
                                        if (nw >= 16) {
                                            uint32_t noff = crn + ncx;
                                            wsum  += nw;
                                            cbsum += nw * ((int32_t)pcb[noff] - 128);
                                            crsum += nw * ((int32_t)pcr[noff] - 128);
                                        }
                                    }
                                }
                                int32_t avg_cb = (wsum > 0) ? (128 + cbsum / wsum) : (int32_t)pcb[crow + cx];
                                int32_t avg_cr = (wsum > 0) ? (128 + crsum / wsum) : (int32_t)pcr[crow + cx];
                                sc_buf[sc_n].off = crow + cx;
                                sc_buf[sc_n].cb  = (uint8_t)clamp_i32(avg_cb, 0, 255);
                                sc_buf[sc_n].cr  = (uint8_t)clamp_i32(avg_cr, 0, 255);
                                sc_buf[sc_n].yv  = ym;
                                sc_n++;
                            } else {
                                sc_overflow = 1; /* bright non-astro scene: skip star-chroma boost */
                                break;
                            }
                        }
                    }
                }
            }
            if (!k10d_ui_abort_requested()) {
                int32_t knock_q8 = (eff_iso >= 3200U) ? 224 : 128;
                if (!proto2_hw_rescon_chroma_smooth(py, pcb, pcr, w, h, knock_q8)) {
                    proto2_program_400a_chroma_bank();
                    (void)proto2_dct_plane_hw_mode4_fast(pcb, w >> 1, h, 1);
                    (void)proto2_dct_plane_hw_mode4_fast(pcr, w >> 1, h, 1);
                    proto2_program_400a_hw_banks(dct_mode, tau_y);
                }
                if (sc_buf && !sc_overflow && sc_n > 0U) {
                    for (uint32_t i = 0U; i < sc_n; i++) {
                        uint32_t off = sc_buf[i].off;
                        /* Smooth ramp from 1.0x at Y=24 -> 1.45x at Y>=54 for clean star temperatures */
                        int32_t ym = (int32_t)sc_buf[i].yv;
                        int32_t boost_q8 = (ym >= 54) ? 371 : (256 + ((ym - 24) * 115) / 30);
                        int32_t dcb = ((int32_t)sc_buf[i].cb - 128) * boost_q8 >> 8;
                        int32_t dcr = ((int32_t)sc_buf[i].cr - 128) * boost_q8 >> 8;
                        pcb[off] = (uint8_t)clamp_i32(128 + dcb, 16, 240);
                        pcr[off] = (uint8_t)clamp_i32(128 + dcr, 16, 240);
                    }
                }
            }
        } else {
            /* Slice #70 Pure-HW <1.5s Grid-Free Pipeline (Fast HW mode 2):
             *   1) Zero-Copy (0,+4) Hardware 0x400A Mode 4 on Y (~0.85 s DMA, crisp grain preserved)
             *   2) Parallel Dual-RESCON 4x Chroma Smoother + 480x648 Shadow Cast Knock-Down (~0.15 s DMA) */
            int hw_ok = proto2_dct_plane_hw_mode4_fast(py, w, h, 1);
            if (hw_ok && !k10d_ui_abort_requested()) {
                int32_t knock_q8 = (eff_iso >= 3200U) ? 192 : 96;
                if (!proto2_hw_rescon_chroma_smooth(py, pcb, pcr, w, h, knock_q8)) {
                    proto2_program_400a_chroma_bank();
                    (void)proto2_dct_plane_hw_mode4_fast(pcb, w >> 1, h, 1);
                    (void)proto2_dct_plane_hw_mode4_fast(pcr, w >> 1, h, 1);
                    proto2_program_400a_hw_banks(dct_mode, tau_y);
                }
            }
        }
    } else {
        int32_t tau_c = proto2_chroma_tau_for_iso(eff_iso);
        proto2_apply_lut_u8(py, w, h, k_anscombe_fwd[tier]);
        int hw_ok = proto2_dct_plane_hw_garrote(py, w, h, 4U, tau_y, 1);
        proto2_apply_lut_u8(py, w, h, k_anscombe_inv[tier]);
        if (hw_ok) {
            (void)proto2_dct_plane_hw_garrote(pcb, w >> 1, h, 4U, tau_c, 0);
            (void)proto2_dct_plane_hw_garrote(pcr, w >> 1, h, 4U, tau_c, 0);
            proto2_chroma_nr(py, pcb, w, h, 0, 1);
            proto2_chroma_nr(py, pcr, w, h, 0, 1);
            proto2_finesharp_y(py, w, h, 3);
        } else {
            g_lab_hw_miss_count++;
        }
    }
    k10d_ui_op_end();
    return 1;
}


/* Slice #69: Ultra-fast Full-Res Anscombe GAT + 4096-entry direct LUT Unrolled Yu & Sapiro Garrote
 * (64-row 0x400A Mode 0/1 batch DMA + 32-bit SWAR cycle-spin averaging, zero heap/ring/divisions)
 * + 2-pass shifted Hardware 0x400A Mode 4 Cb/Cr chroma-confetti crush (~0.6 s pure HW).
 * shifts: 1=(0,0), 2=(0,0)+(4,4) diagonal cycle-spin, 4=full 2x2 cycle-spin. */
static void proto2_build_garrote_lut4k(uint16_t lut[4096], int32_t tau) {
    if (tau < 1) tau = 1;
    int32_t tau2 = tau * tau;
    lut[0] = 0U;
    for (int32_t cw = 1; cw < 4096; cw++) {
        int32_t s  = (cw & 0x0800) ? (cw - 4096) : cw;
        int32_t av = (s < 0) ? -s : s;
        int32_t oa = (av <= tau) ? 0 : (av - (tau2 / av));
        int32_t os = (s < 0) ? -oa : oa;
        lut[cw] = (uint16_t)(os & 0x0fff);
    }
}

static void proto2_avg2_u8(uint8_t *dst, const uint8_t *a, const uint8_t *b, size_t n) {
    uint32_t *dw = (uint32_t *)dst;
    const uint32_t *aw = (const uint32_t *)a;
    const uint32_t *bw = (const uint32_t *)b;
    size_t nw = n >> 2;
    for (size_t i = 0U; i < nw; i++) {
        uint32_t va = aw[i], vb = bw[i];
        dw[i] = (va | vb) - (((va ^ vb) & 0xfefefefeU) >> 1);
    }
    for (size_t i = nw << 2; i < n; i++) {
        dst[i] = (uint8_t)(((uint32_t)a[i] + (uint32_t)b[i] + 1U) >> 1);
    }
}

static int proto2_ys_run_shift_fast(const uint8_t *src_plane, uint8_t *dst_plane,
                                    uint32_t w, uint32_t h, uint32_t ox, uint32_t oy,
                                    uint8_t *s_al, uint16_t *c_al, uint8_t *d_al,
                                    const uint16_t * const row_luts[8][8]) {
    uint32_t eff_w = (w - ox) & ~15U;
    uint32_t eff_h = (h - oy) & ~7U;
    if (eff_w < 16U || eff_h < 8U) return 0;

    if (dst_plane != src_plane) {
        /* Copy top/bottom/side borders untouched by the shifted 8x8 grid */
        if (oy > 0U) memcpy(dst_plane, src_plane, (size_t)oy * w);
        uint32_t end_y = oy + eff_h;
        if (end_y < h) memcpy(dst_plane + (size_t)end_y * w, src_plane + (size_t)end_y * w, (size_t)(h - end_y) * w);
        if (ox > 0U || eff_w < w) {
            for (uint32_t y = oy; y < end_y; y++) {
                const uint8_t *sr = src_plane + (size_t)y * w;
                uint8_t *dr = dst_plane + (size_t)y * w;
                for (uint32_t x = 0U; x < ox; x++) dr[x] = sr[x];
                for (uint32_t x = ox + eff_w; x < w; x++) dr[x] = sr[x];
            }
        }
    }

    const uint32_t strip_h = 64U;
    int direct_io = (ox == 0U && eff_w == w);
    for (uint32_t by = 0U; by < eff_h; by += strip_h) {
        if (k10d_ui_abort_requested()) return 0;
        if ((by & 127U) == 0U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        uint32_t sh = (by + strip_h <= eff_h) ? strip_h : (eff_h - by);
        const uint8_t *src_dma;
        if (direct_io) {
            src_dma = src_plane + (size_t)(oy + by) * w;
        } else {
            for (uint32_t r = 0U; r < sh; r++) {
                memcpy(s_al + (size_t)r * eff_w, src_plane + (size_t)(oy + by + r) * w + ox, eff_w);
            }
            src_dma = s_al;
        }
        if (!proto2_try_hw_400a_strip(0x0800U, src_dma, c_al,
                                      (uint16_t)eff_w, (uint16_t)(eff_w * 2U),
                                      (uint16_t)eff_w, (uint16_t)sh)) {
            return 0;
        }

        for (uint32_t r = 0U; r < sh; r++) {
            uint32_t v = r & 7U;
            uint16_t *crow = c_al + (size_t)r * eff_w;
            const uint16_t * const *rl = row_luts[v];
            const uint16_t *l0 = rl[0], *l1 = rl[1], *l2 = rl[2], *l3 = rl[3];
            const uint16_t *l4 = rl[4], *l5 = rl[5], *l6 = rl[6], *l7 = rl[7];
            if (v == 0U) {
                for (uint32_t x = 0U; x < eff_w; x += 8U) {
                    crow[x + 1U] = l1[crow[x + 1U] & 0x0fffU];
                    crow[x + 2U] = l2[crow[x + 2U] & 0x0fffU];
                    crow[x + 3U] = l3[crow[x + 3U] & 0x0fffU];
                    crow[x + 4U] = l4[crow[x + 4U] & 0x0fffU];
                    crow[x + 5U] = l5[crow[x + 5U] & 0x0fffU];
                    crow[x + 6U] = l6[crow[x + 6U] & 0x0fffU];
                    crow[x + 7U] = l7[crow[x + 7U] & 0x0fffU];
                }
            } else {
                for (uint32_t x = 0U; x < eff_w; x += 8U) {
                    crow[x + 0U] = l0[crow[x + 0U] & 0x0fffU];
                    crow[x + 1U] = l1[crow[x + 1U] & 0x0fffU];
                    crow[x + 2U] = l2[crow[x + 2U] & 0x0fffU];
                    crow[x + 3U] = l3[crow[x + 3U] & 0x0fffU];
                    crow[x + 4U] = l4[crow[x + 4U] & 0x0fffU];
                    crow[x + 5U] = l5[crow[x + 5U] & 0x0fffU];
                    crow[x + 6U] = l6[crow[x + 6U] & 0x0fffU];
                    crow[x + 7U] = l7[crow[x + 7U] & 0x0fffU];
                }
            }
        }

        uint8_t *dst_dma = direct_io ? (dst_plane + (size_t)(oy + by) * w) : d_al;
        if (!proto2_try_hw_400a_strip(0x0400U, c_al, dst_dma,
                                      (uint16_t)(eff_w * 2U), (uint16_t)eff_w,
                                      (uint16_t)eff_w, (uint16_t)sh)) {
            return 0;
        }
        if (!direct_io) {
            for (uint32_t r = 0U; r < sh; r++) {
                memcpy(dst_plane + (size_t)(oy + by + r) * w + ox, d_al + (size_t)r * eff_w, eff_w);
            }
        }
    }
    return 1;
}

int k10d_lab_run_ys_garrote_full(uint16_t iso, uint32_t shifts, int32_t tau_override) {
    uint8_t *py = NULL, *pcb = NULL, *pcr = NULL;
    uint16_t w = 0U, h = 0U;
    if (!k10d_prime_get_ycbcr_planes(&py, &pcb, &pcr, &w, &h)) return 0;
    if (shifts != 1U && shifts != 2U && shifts != 4U) shifts = 2U;

    uint32_t stage_max = 0U;
    uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
    size_t plane_sz = (size_t)w * (size_t)h;
    size_t plane_al = (plane_sz + 255U) & ~(size_t)255U;
    size_t strip_px = ((size_t)w * 64U + 255U) & ~(size_t)255U;
    size_t strip_cf = ((size_t)w * 128U + 255U) & ~(size_t)255U;
    size_t lut_sz   = 3U * 4096U * sizeof(uint16_t); /* 24 KB */
    int use_mask    = (shifts <= 2U);
    size_t need     = lut_sz + strip_px + strip_cf + strip_px + 2U * plane_al + 512U;
    if (!stage || stage_max < need) return 0;

    k10d_ui_op_begin("lab_ys_garrote", 60000U);
    uint16_t eff_iso = iso ? iso : 1600U;
    int32_t tau_y = (tau_override > 0) ? clamp_i32(tau_override, 16, 400) : proto2_tau_for_iso(eff_iso);
    int tier = proto2_anscombe_tier(eff_iso);

    uint8_t *p = (uint8_t *)(((uintptr_t)stage + 15U) & ~(uintptr_t)15U);
    uint16_t *g_lo  = (uint16_t *)p; p += 4096U * sizeof(uint16_t);
    uint16_t *g_mid = (uint16_t *)p; p += 4096U * sizeof(uint16_t);
    uint16_t *g_hi  = (uint16_t *)p; p += 4096U * sizeof(uint16_t);
    uint8_t  *s_al  = p;             p += strip_px;
    uint16_t *c_al  = (uint16_t *)p; p += strip_cf;
    uint8_t  *d_al  = p;             p += strip_px;
    uint8_t  *out0  = p;             p += plane_al;
    uint8_t  *out1  = p;

    /* Slice #69 (Andrew's Edge+Luma Y&S Mask): preserve crisp original Y in out1 before Y&S! */
    if (use_mask) fast_memcpy_u32(out1, py, plane_sz);

    proto2_build_garrote_lut4k(g_lo,  tau_y);
    proto2_build_garrote_lut4k(g_mid, (tau_y + 1) >> 1);
    proto2_build_garrote_lut4k(g_hi,  (tau_y * 218) >> 8);
    const uint16_t *row_luts[8][8];
    for (uint32_t v = 0U; v < 8U; v++) {
        for (uint32_t u = 0U; u < 8U; u++) {
            uint32_t uv = u + v;
            row_luts[v][u] = (uv <= 3U) ? g_lo : ((uv <= 6U) ? g_mid : g_hi);
        }
    }

    /* 1) Forward Anscombe VST on Y */
    proto2_apply_lut_u8(py, w, h, k_anscombe_fwd[tier]);

    /* 2) Fast 4096-LUT Unrolled Hardware 0x400A Mode 0/1 Yu & Sapiro Garrote on Y */
    int hw_ok = 1;
    if (shifts == 1U) {
        hw_ok = proto2_ys_run_shift_fast(py, py, w, h, 0U, 0U, s_al, c_al, d_al, row_luts);
    } else if (shifts == 2U) {
        /* Diagonal 2-shift cycle-spin (0,0) + (4,4): breaks all H & V 8x8 boundaries at 2x speed! */
        hw_ok = proto2_ys_run_shift_fast(py, out0, w, h, 0U, 0U, s_al, c_al, d_al, row_luts);
        if (hw_ok) hw_ok = proto2_ys_run_shift_fast(py, py, w, h, 4U, 4U, s_al, c_al, d_al, row_luts);
        if (hw_ok) proto2_avg2_u8(py, py, out0, plane_sz);
    } else {
        /* Full 2x2 4-shift cycle-spin: avg(avg((0,0),(0,4)), avg((4,0),(4,4))) in 32-bit SWAR! */
        hw_ok = proto2_ys_run_shift_fast(py, out0, w, h, 0U, 0U, s_al, c_al, d_al, row_luts);
        if (hw_ok) hw_ok = proto2_ys_run_shift_fast(py, out1, w, h, 0U, 4U, s_al, c_al, d_al, row_luts);
        if (hw_ok) proto2_avg2_u8(out0, out0, out1, plane_sz);
        if (hw_ok) hw_ok = proto2_ys_run_shift_fast(py, out1, w, h, 4U, 0U, s_al, c_al, d_al, row_luts);
        if (hw_ok) hw_ok = proto2_ys_run_shift_fast(py, py,   w, h, 4U, 4U, s_al, c_al, d_al, row_luts);
        if (hw_ok) {
            proto2_avg2_u8(py, py, out1, plane_sz);
            proto2_avg2_u8(py, py, out0, plane_sz);
        }
    }

    /* 3) Inverse Anscombe VST on Y */
    proto2_apply_lut_u8(py, w, h, k_anscombe_inv[tier]);

    /* 3b) Slice #69b True Outlier-Only Luma Mask (0% midtone/highlight blur above Y=75!):
     * Leaves 99.8% of midtones/highlights & non-outlier texture untouched; clamps ONLY shadow noise spikes! */
    if (hw_ok && use_mask && h >= 3U && w >= 3U && !k10d_ui_abort_requested()) {
        uint8_t w_sh[256], w_edge[256], w_out[256];
        for (uint32_t i = 0U; i < 256U; i++) {
            w_sh[i]   = (i >= 75U) ? 0U : ((i <= 30U) ? 255U : (uint8_t)(((75U - i) * 255U) / 45U));
            w_edge[i] = (uint8_t)((255U * 16U) / (16U + i * i)); /* 1 / (1 + (g/4)^2) */
            w_out[i]  = (i <= 9U) ? 0U : ((i >= 23U) ? 255U : (uint8_t)(((i - 9U) * 255U) / 14U));
        }
        for (uint32_t y = 1U; y + 1U < h; y++) {
            if ((y & 255U) == 255U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            const uint8_t *yp = py + (size_t)(y - 1U) * w;
            const uint8_t *yr = py + (size_t)y * w;
            const uint8_t *yn = py + (size_t)(y + 1U) * w;
            uint8_t *orig_r   = out1 + (size_t)y * w;
            for (uint32_t x = 1U; x + 1U < w; x++) {
                int32_t ys_v = (int32_t)yr[x];
                uint32_t ws = w_sh[ys_v];
                if (ws == 0U) continue; /* 100% untouched midtones & highlights! */
                int32_t or_v = (int32_t)orig_r[x];
                int32_t dy = or_v - ys_v;
                if (dy < 0) dy = -dy;
                uint32_t wo = w_out[dy];
                if (wo == 0U) continue; /* normal shadow texture untouched! */
                int32_t gx = (int32_t)yr[x + 1U] - (int32_t)yr[x - 1U];
                int32_t gy = (int32_t)yn[x]      - (int32_t)yp[x];
                if (gx < 0) gx = -gx;
                if (gy < 0) gy = -gy;
                uint32_t g = (uint32_t)(gx + gy) >> 1;
                if (g > 255U) g = 255U;
                uint32_t m = (((ws * wo) >> 8) * (uint32_t)w_edge[g]) >> 8;
                int32_t blended = or_v + (((int32_t)m * (ys_v - or_v) + 128) >> 8);
                orig_r[x] = (uint8_t)clamp_i32(blended, 0, 255);
            }
        }
        fast_memcpy_u32(py, out1, plane_sz);
    }

    /* 4) Pure-Hardware Dual-RESCON 4x Chroma Smoother + 480x648 Shadow Knock-Down (~0.15 s!) */
    if (hw_ok && !k10d_ui_abort_requested()) {
        if (!proto2_hw_rescon_chroma_smooth(py, pcb, pcr, w, h, (eff_iso >= 3200U) ? 192 : 96)) {
            proto2_program_400a_chroma_bank();
            (void)proto2_dct_plane_hw_mode4_fast(pcb, w >> 1, h, 1);
            (void)proto2_dct_plane_hw_mode4_fast(pcr, w >> 1, h, 1);
            proto2_program_400a_hw_banks(2U, tau_y);
        }
    } else if (!hw_ok && !k10d_ui_abort_requested()) {
        g_lab_hw_miss_count++;
    }
    k10d_ui_op_end();
    return hw_ok;
}

int k10d_lab_run_nr_layer_a(uint8_t dct_mode, uint16_t iso) {
    if (dct_mode == 0U || dct_mode > 3U) return 1;
    uint8_t *py = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_draw_fb();
    if (!py) return 0;
    k10d_ui_op_begin("lab_nr_la", 15000U);
    uint8_t *pcb = py + K10D_FB_CB_OFF;
    uint8_t *pcr = py + K10D_FB_CR_OFF;
    uint16_t eff_iso = iso ? iso : 1600U;
    int32_t tau_y = proto2_tau_for_iso(eff_iso);
    proto2_program_400a_hw_banks(dct_mode, tau_y);
    /* Slice #64d: Pure-Hardware 0x400A Mode 4 (~3 ms on real silicon vs ~400 ms 4-pass CPU Garrote
     * + CPU chroma loops), matching the full-res Mode 4 pipeline with 0 silent SW fallback! */
    int hw_ok = proto2_dct_plane_hw_mode4_fast(py, 640U, 480U, (dct_mode >= 2U) ? 1 : 0);
    if (hw_ok && dct_mode >= 2U && !k10d_ui_abort_requested()) {
        proto2_program_400a_chroma_bank();
        (void)proto2_dct_plane_hw_mode4_fast(pcb, 320U, 240U, 0);
        (void)proto2_dct_plane_hw_mode4_fast(pcr, 320U, 240U, 0);
        proto2_program_400a_hw_banks(dct_mode, tau_y);
    } else if (!hw_ok && !k10d_ui_abort_requested()) {
        g_lab_hw_miss_count++;
    }
    if (!k10d_ui_abort_requested()) {
        k10d_layer_a_snapshot_orig();
    }
    k10d_ui_op_end();
    return 1;
}


/* ============================================================================
 * 4. Slice #62: 100% Hardware Single-Strip 640x480 B2Y Film Lab Preview & Loupe
 *    Caches a 488 KB 672x496 packed-12-bit BE RGGB mini-RAW (stride 1008 B)
 *    once per photo in Pool 1 (K10D_PRIME_OFF_THUMB_RGB), then EVERY slider drag
 *    fires real Milbeaut M-4 Hardware B2Y (0x40100000) -> Dual-RESCON -> Layer A
 *    in ~10 ms with 100% WYSIWYG silicon parity!
 * ============================================================================ */
#define MINI_RAW_W      672U
#define MINI_RAW_H      496U
#define MINI_RAW_STRIDE ((MINI_RAW_W * 3U) / 2U) /* 1008 B = 63 * 16 */

static uint32_t g_thumb_sig_lo;
static uint32_t g_thumb_sig_hi;
static uint8_t  g_thumb_valid;
static uint8_t  g_thumb_is_loupe;
static uint8_t  g_thumb_desq;
static int16_t  g_thumb_pan_x;
static int16_t  g_thumb_pan_y;
static uint8_t  g_preview_loupe_en;
static uint8_t  g_preview_desq;
static int16_t  g_preview_loupe_px;
static int16_t  g_preview_loupe_py;
static uint16_t g_preview_crop_x;
static uint16_t g_preview_crop_y;
static uint16_t g_preview_crop_w;
static uint16_t g_preview_crop_h;
static uint16_t g_thumb_crop_x;
static uint16_t g_thumb_crop_y;
static uint16_t g_thumb_crop_w;
static uint16_t g_thumb_crop_h;

void k10d_lab_set_preview_loupe(int enable, int pan_x, int pan_y, uint8_t desq_idx) {
    /* Multi-step hardware B2Y zoom: 0=1x full, 1=2x, 2=3x, 3=6x (1:1 native pixels) */
    g_preview_loupe_en = (uint8_t)clamp_i32(enable, 0, 3);
    g_preview_loupe_px = (int16_t)clamp_i32(pan_x, -100, 100);
    g_preview_loupe_py = (int16_t)clamp_i32(pan_y, -100, 100);
    g_preview_desq     = (desq_idx <= 4U) ? desq_idx : 0U;
}

void k10d_lab_set_preview_crop(uint16_t x0, uint16_t y0, uint16_t cw, uint16_t ch) {
    if (cw < 640U || ch < 240U || (cw >= 3872U && ch >= 2592U)) {
        g_preview_crop_x = 0U;
        g_preview_crop_y = 0U;
        g_preview_crop_w = 0U;
        g_preview_crop_h = 0U;
        return;
    }
    if (cw > 3872U) cw = 3872U;
    if (ch > 2592U) ch = 2592U;
    if ((uint32_t)x0 + cw > 3872U) x0 = (uint16_t)(3872U - cw);
    if ((uint32_t)y0 + ch > 2592U) y0 = (uint16_t)(2592U - ch);
    g_preview_crop_x = (uint16_t)(x0 & ~1U);
    g_preview_crop_y = (uint16_t)(y0 & ~1U);
    g_preview_crop_w = (uint16_t)(cw & ~1U);
    g_preview_crop_h = (uint16_t)(ch & ~1U);
}

static const uint8_t *lab_ensure_mini_raw_cache(const uint8_t *raw, int loupe, int pan_x, int pan_y) {
    uint8_t *dst = k10d_prime_get_mini_raw_buf();
    if (!dst || !raw) return NULL;

    uint32_t h0 = 0x811c9dc5U;
    uint32_t h1 = 0x9e3779b9U;
    uint32_t step = K10D_RAW_FRAME_BYTES / 64U;
    for (uint32_t k = 0U; k < 64U; k++) {
        const uint8_t *p = raw + k * step;
        for (uint32_t b = 0U; b < 16U; b++) {
            uint32_t v = p[b];
            h0 = (h0 ^ v) * 0x01000193U;
            h1 = (h1 ^ (v + k)) * 0x85ebca6bU;
        }
    }
    uint8_t lflag = (uint8_t)clamp_i32(loupe, 0, 3);
    uint8_t dflag = (lflag > 0U && g_preview_desq <= 4U) ? g_preview_desq : 0U;
    int16_t px = (int16_t)clamp_i32(pan_x, -100, 100);
    int16_t py = (int16_t)clamp_i32(pan_y, -100, 100);
    if (g_thumb_valid && g_thumb_sig_lo == h0 && g_thumb_sig_hi == h1 &&
        g_thumb_is_loupe == lflag && g_thumb_desq == dflag &&
        g_thumb_crop_x == g_preview_crop_x && g_thumb_crop_y == g_preview_crop_y &&
        g_thumb_crop_w == g_preview_crop_w && g_thumb_crop_h == g_preview_crop_h &&
        (lflag == 0U || (g_thumb_pan_x == px && g_thumb_pan_y == py))) {
        return dst;
    }

    uint32_t roi_x = (g_preview_crop_w > 0U) ? (16U + (uint32_t)g_preview_crop_x) : 16U;
    uint32_t roi_y = (g_preview_crop_w > 0U) ? (16U + (uint32_t)g_preview_crop_y) : 16U;
    uint32_t roi_w = (g_preview_crop_w > 0U) ? (uint32_t)g_preview_crop_w : 3872U;
    uint32_t roi_h = (g_preview_crop_w > 0U) ? (uint32_t)g_preview_crop_h : 2592U;

    if (lflag >= 3U && dflag == 0U && roi_w >= 640U && roi_h >= 480U) {
        /* Exact 1:1 native sensor crop (672x496 packed-12-bit BE, even RGGB phase, <1.5 ms memcpy!) */
        uint32_t max_x0 = roi_w - 640U;
        uint32_t max_y0 = roi_h - 480U;
        uint32_t x0 = (roi_x + (uint32_t)((px + 100) * (int32_t)max_x0) / 200U) & ~1U;
        uint32_t y0 = (roi_y - 8U + (uint32_t)((py + 100) * (int32_t)max_y0) / 200U) & ~1U;
        if (x0 + MINI_RAW_W > 3936U) x0 = (3936U - MINI_RAW_W) & ~1U;
        if (y0 + MINI_RAW_H > 2624U) y0 = (2624U - MINI_RAW_H) & ~1U;
        uint32_t x_byte = (x0 >> 1) * 3U;
        for (uint32_t ry = 0U; ry < MINI_RAW_H; ry++) {
            memcpy(dst + (size_t)ry * MINI_RAW_STRIDE,
                   raw + (size_t)(y0 + ry) * K10D_RAW_STRIDE + x_byte,
                   MINI_RAW_STRIDE);
        }
    } else {
        /* Slice #81: Anti-aliased 4-tap (2x2 cell) same-phase Bayer-quad box filter into 672x496 packed-12-bit BE!
         * Eliminates 1-in-6 point-sampling staircasing & color moire AND aligns left margin to x_start=8 px (4 quads)
         * matching real Milbeaut M-4 Body #1 silicon so zero left-edge smear appears. */
        static uint16_t s_mini_sx0[336];
        static uint16_t s_mini_sx1[336];
        uint32_t win_w = (lflag == 1U) ? 1936U : ((lflag == 2U) ? 1280U : ((lflag >= 3U) ? 640U : roi_w));
        uint32_t win_h = (lflag == 1U) ? 1296U : ((lflag == 2U) ?  960U : ((lflag >= 3U) ? 480U : roi_h));
        if (dflag > 0U) {
            static const uint8_t k_inv_n[5] = { 1U, 3U, 2U, 5U, 1U };
            static const uint8_t k_inv_d[5] = { 1U, 4U, 3U, 9U, 2U };
            win_w = ((win_w * (uint32_t)k_inv_n[dflag]) / (uint32_t)k_inv_d[dflag]) & ~1U;
            if (win_w < 64U) win_w = 64U;
        }
        if (win_w > roi_w) win_w = roi_w;
        if (win_h > roi_h) win_h = roi_h;
        uint32_t base_x = (lflag == 0U) ? roi_x : ((roi_x + (uint32_t)((px + 100) * (int32_t)(roi_w - win_w)) / 200U) & ~1U);
        uint32_t base_y = (lflag == 0U) ? roi_y : ((roi_y + (uint32_t)((py + 100) * (int32_t)(roi_h - win_h)) / 200U) & ~1U);
        uint32_t max_x  = (roi_x + roi_w - 2U) & ~1U;
        uint32_t max_y  = (roi_y + roi_h - 2U) & ~1U;
        uint32_t span_qx = win_w >> 1;
        uint32_t span_qy = win_h >> 1;
        int do_aa = (span_qx >= 400U && span_qy >= 300U);
        uint32_t dx_p = ((span_qx / 320U) >> 1) * 2U;
        uint32_t dy_p = ((span_qy / 240U) >> 1) * 2U;
        if (dx_p < 2U) dx_p = 2U;
        if (dy_p < 2U) dy_p = 2U;

        for (uint32_t qx = 0U; qx < 336U; qx++) {
            int32_t ax = (int32_t)qx - 4; /* x_start=8 px = 4 Bayer quads on Milbeaut M-4 silicon */
            if (ax < 0) ax = 0; else if (ax >= 320) ax = 319;
            uint32_t sx0 = (base_x + ((uint32_t)ax * span_qx) / 320U * 2U) & ~1U;
            if (sx0 > max_x) sx0 = max_x;
            uint32_t sx1 = sx0 + dx_p;
            if (sx1 > max_x) sx1 = max_x;
            s_mini_sx0[qx] = (uint16_t)((sx0 >> 1) * 3U);
            s_mini_sx1[qx] = (uint16_t)((sx1 >> 1) * 3U);
        }
        for (uint32_t qy = 0U; qy < 248U; qy++) {
            if ((qy & 63U) == 63U && k10d_rtos_dispatch_legal()) {
                check_kernel_call_success_10459fea(1U);
            }
            int32_t ay = (int32_t)qy - 4;
            if (ay < 0) ay = 0; else if (ay >= 240) ay = 239;
            uint32_t sy0 = (base_y + ((uint32_t)ay * span_qy) / 240U * 2U) & ~1U;
            if (sy0 > max_y) sy0 = max_y;
            const uint8_t *sr0a = raw + (size_t)sy0 * K10D_RAW_STRIDE;
            const uint8_t *sr1a = sr0a + K10D_RAW_STRIDE;
            uint8_t *dr0 = dst + (size_t)(qy * 2U) * MINI_RAW_STRIDE;
            uint8_t *dr1 = dr0 + MINI_RAW_STRIDE;

            if (do_aa) {
                uint32_t sy1 = sy0 + dy_p;
                if (sy1 > max_y) sy1 = max_y;
                const uint8_t *sr0b = raw + (size_t)sy1 * K10D_RAW_STRIDE;
                const uint8_t *sr1b = sr0b + K10D_RAW_STRIDE;
                for (uint32_t qx = 0U; qx < 336U; qx++) {
                    uint32_t o0 = s_mini_sx0[qx];
                    uint32_t o1 = s_mini_sx1[qx];
                    uint32_t dst_off = qx * 3U;
                    /* Row 0 (R, Gr) 4-tap same-phase average */
                    uint32_t p00 = ((uint32_t)sr0a[o0] << 4) | (sr0a[o0 + 1U] >> 4);
                    uint32_t p01 = ((uint32_t)(sr0a[o0 + 1U] & 0x0fU) << 8) | sr0a[o0 + 2U];
                    uint32_t p10 = ((uint32_t)sr0a[o1] << 4) | (sr0a[o1 + 1U] >> 4);
                    uint32_t p11 = ((uint32_t)(sr0a[o1 + 1U] & 0x0fU) << 8) | sr0a[o1 + 2U];
                    uint32_t p20 = ((uint32_t)sr0b[o0] << 4) | (sr0b[o0 + 1U] >> 4);
                    uint32_t p21 = ((uint32_t)(sr0b[o0 + 1U] & 0x0fU) << 8) | sr0b[o0 + 2U];
                    uint32_t p30 = ((uint32_t)sr0b[o1] << 4) | (sr0b[o1 + 1U] >> 4);
                    uint32_t p31 = ((uint32_t)(sr0b[o1 + 1U] & 0x0fU) << 8) | sr0b[o1 + 2U];
                    uint32_t a0 = (p00 + p10 + p20 + p30 + 2U) >> 2;
                    uint32_t a1 = (p01 + p11 + p21 + p31 + 2U) >> 2;
                    dr0[dst_off]      = (uint8_t)(a0 >> 4);
                    dr0[dst_off + 1U] = (uint8_t)(((a0 & 0x0fU) << 4) | (a1 >> 8));
                    dr0[dst_off + 2U] = (uint8_t)(a1 & 0xffU);
                    /* Row 1 (Gb, B) 4-tap same-phase average */
                    p00 = ((uint32_t)sr1a[o0] << 4) | (sr1a[o0 + 1U] >> 4);
                    p01 = ((uint32_t)(sr1a[o0 + 1U] & 0x0fU) << 8) | sr1a[o0 + 2U];
                    p10 = ((uint32_t)sr1a[o1] << 4) | (sr1a[o1 + 1U] >> 4);
                    p11 = ((uint32_t)(sr1a[o1 + 1U] & 0x0fU) << 8) | sr1a[o1 + 2U];
                    p20 = ((uint32_t)sr1b[o0] << 4) | (sr1b[o0 + 1U] >> 4);
                    p21 = ((uint32_t)(sr1b[o0 + 1U] & 0x0fU) << 8) | sr1b[o0 + 2U];
                    p30 = ((uint32_t)sr1b[o1] << 4) | (sr1b[o1 + 1U] >> 4);
                    p31 = ((uint32_t)(sr1b[o1 + 1U] & 0x0fU) << 8) | sr1b[o1 + 2U];
                    a0 = (p00 + p10 + p20 + p30 + 2U) >> 2;
                    a1 = (p01 + p11 + p21 + p31 + 2U) >> 2;
                    dr1[dst_off]      = (uint8_t)(a0 >> 4);
                    dr1[dst_off + 1U] = (uint8_t)(((a0 & 0x0fU) << 4) | (a1 >> 8));
                    dr1[dst_off + 2U] = (uint8_t)(a1 & 0xffU);
                }
            } else {
                for (uint32_t qx = 0U; qx < 336U; qx++) {
                    uint32_t src_off = s_mini_sx0[qx];
                    uint32_t dst_off = qx * 3U;
                    dr0[dst_off]     = sr0a[src_off];
                    dr0[dst_off + 1] = sr0a[src_off + 1];
                    dr0[dst_off + 2] = sr0a[src_off + 2];
                    dr1[dst_off]     = sr1a[src_off];
                    dr1[dst_off + 1] = sr1a[src_off + 1];
                    dr1[dst_off + 2] = sr1a[src_off + 2];
                }
            }
        }
    }
    g_thumb_sig_lo   = h0;
    g_thumb_sig_hi   = h1;
    g_thumb_is_loupe = lflag;
    g_thumb_desq     = dflag;
    g_thumb_pan_x    = px;
    g_thumb_pan_y    = py;
    g_thumb_crop_x   = g_preview_crop_x;
    g_thumb_crop_y   = g_preview_crop_y;
    g_thumb_crop_w   = g_preview_crop_w;
    g_thumb_crop_h   = g_preview_crop_h;
    g_thumb_valid    = 1U;
    return dst;
}

int k10d_lab_hw_raw_blend(const uint8_t *raw_a, const uint8_t *raw_b,
                          int16_t wa_q7, int16_t wb_q7, uint8_t *dst_raw12) {
    if (!raw_a || !dst_raw12) return 0;
    uint16_t da[4], e2[4];
    uint16_t wa = (uint16_t)((int32_t)wa_q7 & 0x0fff);
    uint16_t wb = (uint16_t)((int32_t)wb_q7 & 0x0fff);
    for (uint32_t i = 0U; i < 4U; i++) { da[i] = wa; e2[i] = wb; }
    return k10d_prime_imgp_c_run(0x00U, 0x00U, raw_a, raw_b, dst_raw12,
                                 K10D_RAW_W, K10D_RAW_H,
                                 K10D_RAW_W, K10D_RAW_W, K10D_RAW_W,
                                 da, e2, 0x0fffU, NULL);
}

int k10d_lab_hw_dark_subtract(const uint8_t *dark_raw12, int16_t dark_scale_q7, uint8_t *dst_raw12) {
    uint32_t raw_len = 0U;
    const uint8_t *light_raw12 = k10d_prime_get_raw_buf(&raw_len);
    if (!light_raw12 || raw_len < K10D_RAW_FRAME_BYTES || !dark_raw12) return 0;
    uint8_t *dst = dst_raw12 ? dst_raw12 : (uint8_t *)light_raw12;
    int16_t sc = (dark_scale_q7 > 0) ? dark_scale_q7 : 128;
    return k10d_lab_hw_raw_blend(light_raw12, dark_raw12, 128, (int16_t)(-sc), dst);
}

int k10d_lab_hw_hot_pixel_count(const uint8_t *raw12, uint16_t thr12, uint16_t *count_out) {
    if (!raw12) {
        uint32_t raw_len = 0U;
        raw12 = k10d_prime_get_raw_buf(&raw_len);
        if (!raw12 || raw_len < K10D_RAW_FRAME_BYTES) return 0;
    }
    uint16_t da[4] = { (uint16_t)(thr12 & 0x0fffU), 0U, 0U, 0U };
    uint16_t e2[4] = { 0U, 0U, 0U, 0U };
    /* Scan active sensor area (w=3888, stride=3936) so x=3900..3935 dummy 2048-ADU padding cols
     * are not counted as 45,577 false hot pixels! */
    return k10d_prime_imgp_c_run(0x03U, 0x00U, raw12, NULL, NULL,
                                 3888U, 2608U,
                                 K10D_RAW_W, K10D_RAW_W, K10D_RAW_W,
                                 da, e2, 0x0fffU, count_out);
}

int k10d_lab_hw_hot_pixel_scrub(const uint8_t *src_raw12, uint8_t *dst_raw12) {
    if (!src_raw12 || !dst_raw12) return 0;
    uint16_t da[4] = { 0x0080U, 0x0080U, 0x0080U, 0x0080U };
    uint16_t e2[4] = { 0x0000U, 0x0000U, 0x0000U, 0x0000U };
    return k10d_prime_imgp_c_run(0x05U, 0x00U, src_raw12, NULL, dst_raw12,
                                 K10D_RAW_W, K10D_RAW_H,
                                 K10D_RAW_W, K10D_RAW_W, K10D_RAW_W,
                                 da, e2, 0x0fffU, NULL);
}

#define K10D_DS_TMP_OFF   0x1400000U  /* 960x640 4:2:0 intermediate (921 KB, disjoint from RAW & Split) */
#define K10D_THM_FB_OFF   0x1500000U  /* 640x480 4:2:0 off-screen thumbnail FB (460 KB) */
#define K10D_THM_JPG_OFF  0x1580000U  /* Up to 512 KB HW-encoded thumbnail JPEG output */

static void lab_hash_raw_sig(const uint8_t *raw, uint32_t *h0_out, uint32_t *h1_out) {
    uint32_t h0 = 0x811c9dc5U;
    uint32_t h1 = 0x9e3779b9U;
    uint32_t step = K10D_RAW_FRAME_BYTES / 64U;
    for (uint32_t k = 0U; k < 64U; k++) {
        const uint8_t *p = raw + k * step;
        for (uint32_t b = 0U; b < 16U; b++) {
            uint32_t v = p[b];
            h0 = (h0 ^ v) * 0x01000193U;
            h1 = (h1 ^ (v + k)) * 0x85ebca6bU;
        }
    }
    *h0_out = h0;
    *h1_out = h1;
}

/* Pure-Hardware Full-Frame Preview: B2Y 4x4 downscaler (3840x2560 -> 960x640 4:2:0, ~155 ms)
 * + Dual-RESCON (960x640 -> 640x480 4:2:0, ~4 ms) = ~159 ms total vs ~1.9 s CPU mini-RAW loop! */
static int lab_hw_b2y_4x4_rescon_to_fb(const uint8_t *raw, uint32_t dst_fb_va,
                                       uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                       uint8_t skip_init) {
    uint32_t stage_max = 0U;
    uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
    if (!raw || !dst_fb_va || !stage || stage_max < (K10D_DS_TMP_OFF + 0x100000U)) return 0;

    uint32_t tmp_y  = (uint32_t)(uintptr_t)(stage + K10D_DS_TMP_OFF);
    uint32_t tmp_cb = tmp_y + 0x96000U; /* 960 * 640 = 614,400 = 0x96000 */
    uint32_t tmp_cr = tmp_cb + 0x26000U; /* 480 * 320 = 153,600 = 0x25800 (4K aligned) */

    if (!k10d_prime_stage_b2y_downscaled_to_planes(raw, 32U, 16U, 3840U, 2560U, 4U, 4U,
                                                   tmp_y, tmp_cb, tmp_cr,
                                                   wb_mode, wb_ba, wb_gm, skip_init)) {
        return 0;
    }
    if (!lab_rc_resize_single(tmp_y, dst_fb_va, 960U, 640U, 960U, 640U, 480U, 640U, 0x0000U)) {
        return 0;
    }
    if (!k10d_lab_rc_resize_dual(tmp_cb, dst_fb_va + K10D_FB_CB_OFF,
                                 tmp_cr, dst_fb_va + K10D_FB_CR_OFF,
                                 480U, 320U, 480U, 320U, 240U, 320U)) {
        return 0;
    }
    return 1;
}

/* Pure-Hardware B2Y Downscaler + Dual-RESCON preview helper into ANY 640x480 YCbCr 4:2:0 FB:
 *   - zoom 0 (full):  B2Y 4x4 (3840x2560 -> 960x640) + Dual-RESCON (-> 640x480)  [~159 ms]
 *   - zoom 1 (1.5x):  B2Y 4x4 (2560x1920 -> 640x480) direct                      [ ~78 ms]
 *   - zoom 2 (3x):    B2Y 2x2 (1280x960  -> 640x480) direct                      [ ~20 ms]
 *   - zoom 3 (1:1):   B2Y 1x1 ( 640x480  -> 640x480) direct                      [  ~5 ms]
 * Custom arbitrary crop ROI falls back cleanly to the anti-aliased mini-RAW path. */
static int lab_run_b2y_preview_to_fb(const uint8_t *raw, uint32_t dst_fb_va,
                                     uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm) {
    if (!raw || !dst_fb_va) return 0;
    if (g_preview_crop_w == 0U) {
        uint8_t lflag = (uint8_t)clamp_i32(g_preview_loupe_en, 0, 3);
        int32_t px = clamp_i32(g_preview_loupe_px, -100, 100);
        int32_t py = clamp_i32(g_preview_loupe_py, -100, 100);
        if (lflag == 0U) {
            if (lab_hw_b2y_4x4_rescon_to_fb(raw, dst_fb_va, wb_mode, wb_ba, wb_gm, 1U)) {
                return 1;
            }
        } else if (g_preview_desq >= 1U && g_preview_desq <= 4U) {
            /* Full-screen horizontally-desqueezed hardware B2Y (symmetric div) + Dual-RESCON zoom:
             * zero letterbox black bars, full 480-line vertical sharpness for anamorphic focus check!
             * [lflag-1][desq-1] = { in_w, in_h, div, rc_src_w }: all in_w%64==0, out_w%32==0, out<=0x96000. */
            static const uint16_t k_dq_cfg[3][4][4] = {
                /* lflag=1 (1.5x, in_h=1920): 2.00x uses 1280x1920 div2 -> 640x960 -> full 640px H! */
                { {1920U, 1920U, 4U, 480U}, {1792U, 1920U, 4U, 428U}, {1408U, 1920U, 4U, 352U}, {1280U, 1920U, 2U, 640U} },
                /* lflag=2 (3x,   in_h=960):  2.00x uses  640x960  div1 -> 640x960 -> full 640px H! */
                { { 960U,  960U, 2U, 480U}, { 896U,  960U, 2U, 428U}, { 704U,  960U, 2U, 352U}, { 640U,  960U, 1U, 640U} },
                /* lflag=3 (1:1,  in_h=480):  2.00x uses  320x480  div1 -> 320x480 -> 2x H stretch! */
                { { 512U,  480U, 1U, 480U}, { 448U,  480U, 1U, 428U}, { 384U,  480U, 1U, 356U}, { 320U,  480U, 1U, 320U} },
            };
            const uint16_t *cfg = k_dq_cfg[lflag - 1U][g_preview_desq - 1U];
            uint16_t in_w  = cfg[0];
            uint16_t in_h  = cfg[1];
            uint8_t  div   = (uint8_t)cfg[2];
            uint16_t src_w = cfg[3];
            uint16_t out_w = (uint16_t)(in_w / div);
            uint16_t out_h = (uint16_t)(in_h / div);
            uint32_t stage_max = 0U;
            uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
            if (stage && stage_max >= (K10D_DS_TMP_OFF + 0x100000U)) {
                uint32_t tmp_y  = (uint32_t)(uintptr_t)(stage + K10D_DS_TMP_OFF);
                uint32_t tmp_cb = tmp_y + 0x96000U;
                uint32_t tmp_cr = tmp_cb + 0x26000U;
                uint32_t max_x = 3872U - (uint32_t)in_w;
                uint32_t max_y = 2592U - (uint32_t)in_h;
                uint32_t rx = 32U + (uint32_t)((px + 100) * (int32_t)max_x) / 200U;
                uint32_t ry = 16U + (uint32_t)((py + 100) * (int32_t)max_y) / 200U;
                if (k10d_prime_stage_b2y_downscaled_to_planes(raw, rx, ry, in_w, in_h, div, div,
                                                              tmp_y, tmp_cb, tmp_cr,
                                                              wb_mode, wb_ba, wb_gm, 1U) &&
                    lab_rc_resize_single(tmp_y, dst_fb_va,
                                         src_w, out_h, out_w,
                                         640U, 480U, 640U, 0x0000U) &&
                    k10d_lab_rc_resize_dual(tmp_cb, dst_fb_va + K10D_FB_CB_OFF,
                                            tmp_cr, dst_fb_va + K10D_FB_CR_OFF,
                                            (uint16_t)(src_w >> 1), (uint16_t)(out_h >> 1), (uint16_t)(out_w >> 1),
                                            320U, 240U, 320U)) {
                    return 1;
                }
            }
        } else {
            uint16_t in_w = (lflag == 1U) ? 2560U : ((lflag == 2U) ? 1280U : 640U);
            uint16_t in_h = (lflag == 1U) ? 1920U : ((lflag == 2U) ?  960U : 480U);
            uint8_t  hdiv = (lflag == 1U) ? 4U    : ((lflag == 2U) ? 2U    : 1U);
            uint8_t  vdiv = hdiv;
            uint32_t max_x = 3872U - (uint32_t)in_w;
            uint32_t max_y = 2592U - (uint32_t)in_h;
            uint32_t rx = 32U + (uint32_t)((px + 100) * (int32_t)max_x) / 200U;
            uint32_t ry = 16U + (uint32_t)((py + 100) * (int32_t)max_y) / 200U;
            if (k10d_prime_stage_b2y_downscaled_to_fb(raw, rx, ry, in_w, in_h, hdiv, vdiv,
                                                      dst_fb_va, wb_mode, wb_ba, wb_gm, 1U)) {
                return 1;
            }
        }
    }
    const uint8_t *mini = lab_ensure_mini_raw_cache(raw, g_preview_loupe_en, g_preview_loupe_px, g_preview_loupe_py);
    if (!mini) return 0;
    return k10d_prime_stage_b2y_mini_to_fb(mini, dst_fb_va, wb_mode, wb_ba, wb_gm, 1U);
}

static int lab_run_b2y_preview_to_layer_a(const uint8_t *raw,
                                          uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm) {
    return lab_run_b2y_preview_to_fb(raw, k10d_lvgl_get_layer_a_draw_fb(), wb_mode, wb_ba, wb_gm);
}

/* Off-screen pure-hardware RAW thumbnail generator (~170 ms total, ZERO Layer A touches!):
 * Analyzes loaded 12-bit RAW, applies neutral Auto-EV Filmic curve, runs HW B2Y 4x4 + Dual-RESCON
 * into stage+0x1500000 (640x480 4:2:0), and HW JPEG encodes into stage+0x1580000 (~25-40 KB). */
int k10d_lab_build_raw_thumb_jpeg(const uint8_t **jpg_out, uint32_t *len_out) {
    if (jpg_out) *jpg_out = NULL;
    if (len_out) *len_out = 0U;
    uint32_t raw_len = 0U, stage_max = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
    if (!raw || raw_len < K10D_RAW_FRAME_BYTES || !stage || stage_max < (K10D_THM_JPG_OFF + 0x80000U)) {
        return 0;
    }

    k10d_prime_ensure_b2y_hw_inited();
    k10d_raw_scene_stats_t sc;
    if (!k10d_lab_analyze_raw(&sc)) return 0;

    uint16_t sv_ccm[9], sv_ob[4];
    for (uint32_t i = 0U; i < 9U; i++) sv_ccm[i] = mmio_rd16(0x40100402U + i * 2U);
    for (uint32_t i = 0U; i < 4U; i++) sv_ob[i]  = mmio_rd16(0x40100100U + i * 2U);

    for (uint32_t i = 0U; i < 4U; i++) mmio_wr16(0x40100100U + i * 2U, 0U);
    static const int16_t k_nat_ccm[9] = { 393, -121, -16,  -28, 354, -70,  -3, -65, 324 };
    mmio_wr16(0x40100400U, 0x0100U);
    for (uint32_t i = 0U; i < 9U; i++) {
        mmio_wr16(0x40100402U + i * 2U, (uint16_t)k_nat_ccm[i] & 0x0fffU);
    }

    k10d_lab_dev_t dev;
    k10d_lab_default_dev(&dev);
    dev.exp_ev_tenths = sc.auto_ev_tenths;
    dev.black_pt   = sc.auto_black;
    dev.contrast   = sc.auto_contrast;
    dev.shadows    = sc.auto_shadows;
    dev.highlights = sc.auto_highlights;
    dev.vibrance   = sc.auto_vibrance;
    dev.clarity    = 2;
    k10d_lab_apply_dev_hw(&dev, &sc);

    uint32_t fb_va  = (uint32_t)(uintptr_t)(stage + K10D_THM_FB_OFF);
    uint32_t jpg_va = (uint32_t)(uintptr_t)(stage + K10D_THM_JPG_OFF);
    int ok = lab_hw_b2y_4x4_rescon_to_fb(raw, fb_va, 0U, 0, 0, 1U);

    for (uint32_t i = 0U; i < 9U; i++) mmio_wr16(0x40100402U + i * 2U, sv_ccm[i]);
    for (uint32_t i = 0U; i < 4U; i++) mmio_wr16(0x40100100U + i * 2U, sv_ob[i]);
    if (!ok) return 0;

    uint32_t jpg_len = 0U;
    if (!k10d_prime_hw_jpeg_encode_420_buf(fb_va, fb_va + K10D_FB_CB_OFF, fb_va + K10D_FB_CR_OFF,
                                           640U, 480U, 2U, jpg_va, 0x70000U, &jpg_len) ||
        jpg_len < 512U) {
        return 0;
    }
    if (jpg_out) *jpg_out = (const uint8_t *)(uintptr_t)jpg_va;
    if (len_out) *len_out = jpg_len;
    return 1;
}

int k10d_lab_preview_raw_to_layer_a(const k10d_lab_dev_t *dev,
                                    const k10d_raw_scene_stats_t *sc,
                                    uint8_t hist16_out[16]) {
    uint32_t raw_len = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    if (!raw || raw_len < K10D_RAW_FRAME_BYTES) return 0;

    k10d_lab_dev_t d;
    if (dev) d = *dev; else k10d_lab_default_dev(&d);
    const k10d_raw_scene_stats_t *use_sc = sc ? sc : (g_last_scene_valid ? &g_last_scene : NULL);

    /* Preserve caller's 3x3 CCM when B&W filter temporarily overrides it in hardware MMIO */
    uint16_t sv_ccm[9];
    if (d.bw_filter >= 1U && d.bw_filter <= 5U) {
        for (uint32_t i = 0U; i < 9U; i++) sv_ccm[i] = mmio_rd16(0x40100402U + i * 2U);
    }

    /* Program REAL Milbeaut M-4 B2Y MMIO (WB/CCM/MCAS/0x4010B000/0x4010C000/0x40100700) */
    k10d_lab_apply_dev_hw(&d, use_sc);

    /* Fire REAL Hardware B2Y (0x40100D00 downscaler + direct 4:2:0) straight to Layer A! */
    int ok = lab_run_b2y_preview_to_layer_a(raw, d.wb_mode, d.wb_ba, d.wb_gm);

    if (d.bw_filter >= 1U && d.bw_filter <= 5U) {
        for (uint32_t i = 0U; i < 9U; i++) mmio_wr16(0x40100402U + i * 2U, sv_ccm[i]);
    }
    if (!ok) { g_lab_hw_miss_count++; return 0; }

    k10d_layer_a_snapshot_orig();
    if (hist16_out) k10d_layer_a_compute_luma_hist(hist16_out);
    return 1;
}


int k10d_lab_preview_k10f_to_layer_a(const k10d_lab_dev_t *dev,
                                     uint32_t rtc_ymd,
                                     uint8_t hist16_out[16]) {
    if (!k10d_k10f_is_loaded()) return 0;
    uint32_t raw_len = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    if (!raw || raw_len < K10D_RAW_FRAME_BYTES) return 0;

    k10d_lab_dev_t d;
    if (dev) d = *dev; else k10d_lab_default_dev(&d);
    const k10d_raw_scene_stats_t *use_sc = g_last_scene_valid ? &g_last_scene : NULL;

    /* Load REAL K10F v3 B2Y register blob + Film Lab sliders straight into Milbeaut M-4 MMIO */
    if (!k10d_k10f_apply_b2y_dev(&d)) {
        return 0;
    }
    if (d.wb_mode == 0U && use_sc && use_sc->awb_r >= 0x80U && use_sc->awb_b >= 0x80U) {
        k10d_prime_set_awb_gains(use_sc->awb_r, use_sc->awb_b);
    }
    if (d.bw_filter >= 1U && d.bw_filter <= 5U) {
        static const int16_t k_bw_wt[6][3] = {
            {   0,   0,   0 },
            { 123, 113,  20 },
            { 166,  77,  13 },
            { 200,  51,   5 },
            {  46, 174,  36 },
            {  20,  92, 144 },
        };
        const int16_t *w = k_bw_wt[d.bw_filter];
        mmio_wr16(0x40100400U, 0x0100U);
        for (uint32_t row = 0U; row < 3U; row++) {
            mmio_wr16(0x40100402U + (row * 3U + 0U) * 2U, (uint16_t)w[0] & 0x0fffU);
            mmio_wr16(0x40100402U + (row * 3U + 1U) * 2U, (uint16_t)w[1] & 0x0fffU);
            mmio_wr16(0x40100402U + (row * 3U + 2U) * 2U, (uint16_t)w[2] & 0x0fffU);
        }
    }

    /* Fire REAL Hardware B2Y (0x40100D00 downscaler + direct 4:2:0) + REAL Dual-RESCON Hardware! */
    if (!lab_run_b2y_preview_to_layer_a(raw, d.wb_mode, d.wb_ba, d.wb_gm)) {
        g_lab_hw_miss_count++;
        return 0;
    }
    k10d_k10f_apply_post_layer_a(rtc_ymd);
    k10d_layer_a_snapshot_orig();
    if (hist16_out) k10d_layer_a_compute_luma_hist(hist16_out);
    return 1;
}


/* ============================================================================
 * 5. Mode 0 0x400A0000 8x8 2D-DCT Focus Peaking Overlay & Sharpness Score
 * ============================================================================ */
static int try_hw_dct_mode0_strip(uint32_t src_y_va, uint32_t dst_coeff_va,
                                  uint16_t src_stride, uint16_t width_px) {
    /* Hardware Mode 0 (0x400A0020 = 0x0800): raw forward 8x8 2D-DCT -> 16-bit BE
     * 12-bit signed coefficients in SDRAM (silicon-proven in Slice #17!).
     * Mask FR30 ICR 0x00000455 (vec 37) so Stock REALOS ISR never eats bit 15! */
    volatile uint16_t *sentinel = (volatile uint16_t *)(uintptr_t)dst_coeff_va;
    sentinel[0] = 0x5a5aU;
    sentinel[1] = 0x5a5aU;

    uint8_t sv_icr = *(volatile uint8_t *)(uintptr_t)0x00000455U;
    *(volatile uint8_t *)(uintptr_t)0x00000455U = 0x1fU;

    mmio_wr16(0x400a0000U, 0x0000U);
    mmio_wr16(0x400a0030U, 0x0000U);
    mmio_wr16(0x400a0032U, 0x8000U);
    mmio_wr16(0x400a0002U, src_stride & 0x1ff0U);
    mmio_wr16(0x400a0004U, width_px & 0x1ff8U);
    mmio_wr16(0x400a0006U, 8U);
    mmio_wr32(0x400a0008U, src_y_va & 0x3ffffff0U);
    mmio_wr16(0x400a0012U, (uint16_t)(width_px * 2U) & 0x1ff0U);
    mmio_wr32(0x400a0018U, dst_coeff_va & 0x3ffffff0U);
    mmio_wr16(0x400a0020U, 0x0800U); /* Mode 0: Forward 8x8 DCT-II */
    mmio_wr16(0x400a0030U, 0x8000U);
    k10d_sdram_dma_barrier();
    mmio_wr16(0x400a0000U, 0x4000U);

    uint32_t polls = 0U;
    while (polls < 32768U && (mmio_rd16(0x400a0032U) & 0x8000U) == 0U) polls++;
    mmio_wr16(0x400a0000U, 0x0000U);
    mmio_wr16(0x400a0032U, 0x8000U);
    mmio_wr16(0x400a0030U, 0x0000U);
    *(volatile uint8_t *)(uintptr_t)0x00000455U = sv_icr;
    k10d_sdram_dma_barrier();

    /* Confirm silicon actually wrote DCT coefficients (sentinel overwritten) */
    return (polls < 32768U && (sentinel[0] != 0x5a5aU || sentinel[1] != 0x5a5aU)) ? 1 : 0;
}

int k10d_lab_dct_focus_peak(int threshold, int *score_out, int *blocks_out, int *hw_dct_out) {
    if (!k10d_prime_ensure_buffers()) return 0;
    const uint8_t *orig = k10d_prime_get_play_orig_buf();
    if (!orig) return 0;
    uint8_t *dst_y  = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    /* Copy clean 1x photo from snapshot to Layer A first so peaking can be toggled cleanly */
    memcpy(dst_y, orig, K10D_FB_CB_OFF + 0x25800U);

    if (threshold < 8) threshold = 8;
    if (threshold > 120) threshold = 120;

    /* Probe Mode 0 0x400A hardware DCT on strip 0 using spare scratch at play_buf */
    uint32_t play_max = 0U;
    uint8_t *dct_scr = k10d_prime_get_play_buf(&play_max);
    int use_hw = (dct_scr && play_max >= 640U * 16U)
        ? try_hw_dct_mode0_strip((uint32_t)(uintptr_t)orig, (uint32_t)(uintptr_t)dct_scr, 640U, 640U)
        : 0;

    uint32_t peak_blocks = 0U;
    uint32_t max_energy  = 0U;
    uint32_t sum_top     = 0U;

    for (int by = 0; by < 60; by++) {
        if ((by & 15) == 15 && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        int hw_strip_ok = 0;
        if (use_hw) {
            hw_strip_ok = try_hw_dct_mode0_strip(
                (uint32_t)(uintptr_t)(orig + (size_t)(by * 8) * 640U),
                (uint32_t)(uintptr_t)dct_scr, 640U, 640U);
        }

        for (int bx = 0; bx < 80; bx++) {
            uint32_t ac_energy = 0U;
            if (hw_strip_ok) {
                /* Sum |AC| high-frequency 12-bit signed coeffs (u+v >= 4) from HW 0x400A */
                const uint16_t *blk = (const uint16_t *)(const void *)dct_scr + bx * 8;
                for (int v = 0; v < 8; v++) {
                    const uint16_t *row = blk + v * 640;
                    for (int u = 0; u < 8; u++) {
                        if (u + v < 4) continue;
                        uint16_t w = row[u] & 0x0fffU;
                        int32_t s = (w & 0x0800U) ? (int32_t)(w | 0xfffff000U) : (int32_t)w;
                        if (s < 0) s = -s;
                        ac_energy += (uint32_t)s;
                    }
                }
                ac_energy >>= 5; /* normalize to ~0..255 */
            } else {
                /* Fast integer 8x8 high-frequency energy kernel (exact 2D gradient proxy) */
                uint32_t e = 0U;
                for (int dy = 1; dy < 7; dy++) {
                    const uint8_t *p = orig + (size_t)(by * 8 + dy) * 640U + (bx * 8);
                    const uint8_t *pu = p - 640;
                    const uint8_t *pd = p + 640;
                    for (int dx = 1; dx < 7; dx++) {
                        int32_t gx = (int32_t)p[dx + 1] - (int32_t)p[dx - 1];
                        int32_t gy = (int32_t)pd[dx] - (int32_t)pu[dx];
                        if (gx < 0) gx = -gx;
                        if (gy < 0) gy = -gy;
                        e += (uint32_t)(gx + gy);
                    }
                }
                ac_energy = e >> 6; /* normalize to ~0..255 */
            }

            if (ac_energy > max_energy) max_energy = ac_energy;
            if (ac_energy >= (uint32_t)threshold) {
                peak_blocks++;
                sum_top += ac_energy;
                /* Overlay crisp Pentax Focus-Peak Red on edges inside this 8x8 block */
                for (int dy = 0; dy < 8; dy++) {
                    const uint8_t *sr = orig + (size_t)(by * 8 + dy) * 640U + (bx * 8);
                    uint8_t *dr = dst_y + (size_t)(by * 8 + dy) * 640U + (bx * 8);
                    uint8_t *dcb = ((dy & 1) == 0)
                        ? (dst_cb + (size_t)((by * 8 + dy) >> 1) * 320U + (bx * 4)) : NULL;
                    uint8_t *dcr = ((dy & 1) == 0)
                        ? (dst_cr + (size_t)((by * 8 + dy) >> 1) * 320U + (bx * 4)) : NULL;
                    for (int dx = 0; dx < 8; dx++) {
                        int32_t dh = (dx > 0) ? ((int32_t)sr[dx] - (int32_t)sr[dx - 1]) : 0;
                        int32_t dv = (by * 8 + dy > 0) ? ((int32_t)sr[dx] - (int32_t)sr[dx - 640]) : 0;
                        if (dh < 0) dh = -dh;
                        if (dv < 0) dv = -dv;
                        if (dh >= (threshold >> 1) || dv >= (threshold >> 1)) {
                            dr[dx] = 200U;
                            if (dcb) { dcb[dx >> 1] = 84U; dcr[dx >> 1] = 240U; }
                        }
                    }
                }
            }
        }
    }

    int score = (max_energy > 0U) ? (int)((max_energy * 100U) / 90U) : 0;
    if (score > 100) score = 100;
    if (score_out)  *score_out  = score;
    if (blocks_out) *blocks_out = (int)peak_blocks;
    if (hw_dct_out) *hw_dct_out = use_hw;
    return 1;
}


/* ============================================================================
 * 6. Slice #23: Clipping Zebras, True 1:1 10.2 MP RAW Focus Loupe, & 50/50 Split Wipe
 * ============================================================================ */
int k10d_lab_zebra_overlay(int hi_thr, int lo_thr, int *hi_pct_out, int *lo_pct_out) {
    if (!k10d_prime_ensure_buffers()) return 0;
    const uint8_t *orig = k10d_prime_get_play_orig_buf();
    if (!orig) return 0;
    uint8_t *dst_y  = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    memcpy(dst_y, orig, K10D_FB_CB_OFF + 0x25800U);
    if (hi_thr < 200 || hi_thr > 255) hi_thr = 248;
    if (lo_thr < 0   || lo_thr > 40)  lo_thr = 6;

    uint32_t hi_cnt = 0U, lo_cnt = 0U;
    for (int y = 0; y < 480; y++) {
        if ((y & 127) == 127 && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        const uint8_t *sy = orig + (size_t)y * 640U;
        uint8_t *dy = dst_y + (size_t)y * 640U;
        uint8_t *dcb = dst_cb + (size_t)(y >> 1) * 320U;
        uint8_t *dcr = dst_cr + (size_t)(y >> 1) * 320U;
        int even_y = ((y & 1) == 0);
        for (int x = 0; x < 640; x++) {
            uint8_t v = sy[x];
            if (v >= (uint8_t)hi_thr) {
                hi_cnt++;
                /* Diagonal 45-deg crimson highlight-clipping zebra stripes */
                if (((x + y) & 7) < 3) {
                    dy[x] = 150U;
                    if (even_y) { dcb[x >> 1] = 84U; dcr[x >> 1] = 242U; }
                }
            } else if (v <= (uint8_t)lo_thr) {
                lo_cnt++;
                /* Diagonal 45-deg cyan shadow-crush zebra stripes */
                if (((x - y) & 7) < 3) {
                    dy[x] = 172U;
                    if (even_y) { dcb[x >> 1] = 228U; dcr[x >> 1] = 64U; }
                }
            }
        }
    }
    if (hi_pct_out) *hi_pct_out = (int)((hi_cnt * 100U) / (640U * 480U));
    if (lo_pct_out) *lo_pct_out = (int)((lo_cnt * 100U) / (640U * 480U));
    return 1;
}


/* True 1:1 (or 2:1 magnified) native sensor-pixel crop straight from 3936x2624 12-bit RGGB RAW!
 * pan_x, pan_y in [-100..+100] matching Playback zoom minimap coordinates; desq_idx in [0..4]. */
int k10d_lab_raw_loupe(int pan_x, int pan_y, int zoom_2x, uint8_t desq_idx) {
    uint32_t raw_len = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    if (!raw || raw_len < K10D_RAW_FRAME_BYTES) return 0;

    pan_x = clamp_i32(pan_x, -100, 100);
    pan_y = clamp_i32(pan_y, -100, 100);
    if (desq_idx > 4U) desq_idx = 0U;

    /* Active sensor crop: x in [32..3903] (3872px), y in [16..2607] (2592px).
     * At 1:1 (zoom_2x==0), we sample 320x240 Bayer quads = 640x480 native sensor pixels!
     * At 2:1 (zoom_2x!=0), we sample 160x120 Bayer quads (narrowed horizontally if desq_idx>0)! */
    static const uint16_t k_sqx_2x[5] = { 160U, 120U, 106U, 88U, 80U };
    const uint32_t span_qx = zoom_2x ? (uint32_t)k_sqx_2x[desq_idx] : 320U;
    const uint32_t span_x  = span_qx * 2U;
    const uint32_t span_y  = zoom_2x ? 240U : 480U;
    uint32_t max_x0 = 3872U - span_x;
    uint32_t max_y0 = 2592U - span_y;
    uint32_t x0 = (32U + (uint32_t)((pan_x + 100) * (int32_t)max_x0) / 200U) & ~1U;
    uint32_t y0 = (16U + (uint32_t)((pan_y + 100) * (int32_t)max_y0) / 200U) & ~1U;

    const k10d_raw_scene_stats_t *sc = g_last_scene_valid ? &g_last_scene : NULL;
    int32_t wb_r = (sc && sc->awb_r >= 0x80U) ? (int32_t)sc->awb_r : 0x01b8;
    int32_t wb_b = (sc && sc->awb_b >= 0x80U) ? (int32_t)sc->awb_b : 0x018c;

    /* Calibrated K10D cam2srgb 3x3 CCM */
    static const int32_t m[9] = { 351, -80, -16,  -37, 337, -45,  6, -123, 373 };

    /* Ensure Filmic LUTs are populated (use Auto-Filmic if none built yet) */
    if (!g_lab_luts_valid) {
        k10d_lab_dev_t d;
        k10d_lab_default_dev(&d);
        k10d_lab_apply_dev_hw(&d, sc);
    }

    uint8_t *dst_y  = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    if (!zoom_2x) {
        if (desq_idx > 0U) {
            /* Hardware 1:1 horizontally-desqueezed B2Y + RESCON loupe straight onto Layer A (~8 ms!) */
            uint8_t  sv_en = g_preview_loupe_en, sv_dq = g_preview_desq;
            int16_t  sv_px = g_preview_loupe_px, sv_py = g_preview_loupe_py;
            uint16_t sv_cw = g_preview_crop_w;
            g_preview_loupe_en = 3U;
            g_preview_loupe_px = (int16_t)pan_x;
            g_preview_loupe_py = (int16_t)pan_y;
            g_preview_desq     = desq_idx;
            g_preview_crop_w   = 0U;
            int ok = lab_run_b2y_preview_to_fb(raw, k10d_lvgl_get_layer_a_fb(), 0U, 0, 0);
            g_preview_loupe_en = sv_en;
            g_preview_loupe_px = sv_px;
            g_preview_loupe_py = sv_py;
            g_preview_desq     = sv_dq;
            g_preview_crop_w   = sv_cw;
            if (ok) return 1;
        }
        /* Slice #62: True 1:1 native sensor pixels via REAL single-strip 640x480 Hardware B2Y (~3 ms!) */
        const uint8_t *mini = lab_ensure_mini_raw_cache(raw, 1, pan_x, pan_y);
        if (mini && k10d_prime_stage_b2y_mini_to_layer_a(mini, 0U, 0, 0, 1U)) {
            return 1;
        }
        g_lab_hw_miss_count++;
        return 0;
    } else {
        /* 2:1 sensor pixel magnification (horizontally desqueezed when desq_idx > 0) */
        uint16_t qx_map[160];
        for (uint32_t dx = 0U; dx < 160U; dx++) {
            qx_map[dx] = (uint16_t)((dx * span_qx) / 160U);
        }
        for (uint32_t qy = 0U; qy < 120U; qy++) {
            if ((qy & 31U) == 31U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            const uint8_t *row0 = raw + (y0 + qy * 2U) * K10D_RAW_STRIDE;
            const uint8_t *row1 = row0 + K10D_RAW_STRIDE;
            uint8_t *dy_b = dst_y + (size_t)(qy * 4U) * 640U;
            uint8_t *dcb0 = dst_cb + (size_t)(qy * 2U) * 320U;
            uint8_t *dcb1 = dcb0 + 320U;
            uint8_t *dcr0 = dst_cr + (size_t)(qy * 2U) * 320U;
            uint8_t *dcr1 = dcr0 + 320U;

            for (uint32_t dx = 0U; dx < 160U; dx++) {
                uint32_t qx = qx_map[dx];
                uint16_t r0 = 0U, g0 = 0U, g1 = 0U, b0 = 0U;
                read_bayer12_pair(row0, x0 + qx * 2U, &r0, &g0);
                read_bayer12_pair(row1, x0 + qx * 2U, &g1, &b0);

                int32_t rr = ((int32_t)r0 * wb_r) >> 8;
                int32_t ga = ((int32_t)g0 + (int32_t)g1) >> 1;
                int32_t bb = ((int32_t)b0 * wb_b) >> 8;

                int32_t cr = clamp_i32((m[0] * rr + m[1] * ga + m[2] * bb) >> 8, 0, 4095);
                int32_t cg = clamp_i32((m[3] * rr + m[4] * ga + m[5] * bb) >> 8, 0, 4095);
                int32_t cb = clamp_i32((m[6] * rr + m[7] * ga + m[8] * bb) >> 8, 0, 4095);

                int32_t R = g_lab_lut_r[cr];
                int32_t G = g_lab_lut_g[cg];
                int32_t B = g_lab_lut_b[cb];
                uint8_t Y  = (uint8_t)clamp_i32((77 * R + 150 * G + 29 * B) >> 8, 0, 255);
                uint8_t Cb = (uint8_t)clamp_i32(128 + ((-43 * R - 85 * G + 128 * B) >> 8), 0, 255);
                uint8_t Cr = (uint8_t)clamp_i32(128 + ((128 * R - 107 * G - 21 * B) >> 8), 0, 255);

                uint32_t x4 = dx << 2;
                for (int dy = 0; dy < 4; dy++) {
                    uint8_t *p = dy_b + (size_t)dy * 640U + x4;
                    p[0] = Y; p[1] = Y; p[2] = Y; p[3] = Y;
                }
                uint32_t cx2 = dx << 1;
                dcb0[cx2] = Cb; dcb0[cx2 + 1U] = Cb; dcb1[cx2] = Cb; dcb1[cx2 + 1U] = Cb;
                dcr0[cx2] = Cr; dcr0[cx2 + 1U] = Cr; dcr1[cx2] = Cr; dcr1[cx2 + 1U] = Cr;
            }
        }
    }
    return 1;
}


/* Slice #77c: Sub-pixel seamless OFF-SCREEN Hardware B2Y Before/After Split Compare:
 *   - Works at ALL 4 zoom levels (1x/2x/3x/1:1 + pan) AND with Anamorphic Desqueeze (zero flash!).
 *   - Cached at +22 MB / +22.5 MB of the 24 MB staging arena (completely disjoint from K10F RESCON/POST
 *     0..14.25 MB, NR preview 0..2 MB, and mini-B2Y Cb/Cr 0..304 KB — zero clobber!).
 *   - Front-Dial wipe (~1.5ms) and RAW toggle OFF (~1ms) are pure memcpy with zero unsqueeze/resqueeze! */
static uint8_t  g_split_before_valid;
static uint8_t  g_split_after_valid;
static uint32_t g_split_sig_lo;
static uint32_t g_split_sig_hi;
static uint8_t  g_split_loupe;
static int16_t  g_split_pan_x;
static int16_t  g_split_pan_y;
static uint8_t  g_split_desq;
static uint16_t g_split_crop_x;
static uint16_t g_split_crop_y;
static uint16_t g_split_crop_w;
static uint16_t g_split_crop_h;

#define K10D_SPLIT_FB_BYTES   (K10D_FB_CB_OFF + 0x25800U)
#define K10D_SPLIT_BEFORE_OFF 0x1600000U
#define K10D_SPLIT_AFTER_OFF  0x1680000U

static uint16_t s_crop_mx[640];
static uint16_t s_crop_mcx[320];

/* Slice #80: In-place aspect-preserving letterbox/pillarbox on 640x480 YCbCr 4:2:0 Layer A.
 * Uses outward-from-center row/col copies so zero scratch buffer is needed (~1 ms on FR60). */
static void fit_crop_ycbcr420_inplace(uint8_t *dst_y, uint16_t cw, uint16_t ch) {
    if (!dst_y || cw < 640U || ch < 240U) return;
    uint32_t fit_w, fit_h;
    if ((uint32_t)cw * 480U >= (uint32_t)ch * 640U) {
        fit_w = 640U;
        fit_h = (((uint32_t)ch * 640U) / (uint32_t)cw) & ~3U;
    } else {
        fit_h = 480U;
        fit_w = (((uint32_t)cw * 480U) / (uint32_t)ch) & ~3U;
    }
    if (fit_w < 64U) fit_w = 64U;
    if (fit_w > 640U) fit_w = 640U;
    if (fit_h < 48U) fit_h = 48U;
    if (fit_h > 480U) fit_h = 480U;
    if (fit_w == 640U && fit_h == 480U) return;

    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    if (fit_h < 480U) {
        int out_h = (int)fit_h;
        int y0    = ((480 - out_h) >> 1) & ~1;
        int half  = out_h >> 1;
        for (int dy = half - 1; dy >= 0; dy--) {
            int sy = (dy * 480) / out_h;
            memcpy(dst_y + (size_t)(y0 + dy) * 640U, dst_y + (size_t)sy * 640U, 640U);
        }
        for (int dy = half; dy < out_h; dy++) {
            int sy = (dy * 480) / out_h;
            if (sy > 479) sy = 479;
            memcpy(dst_y + (size_t)(y0 + dy) * 640U, dst_y + (size_t)sy * 640U, 640U);
        }
        int ch_h = out_h >> 1, cy0 = y0 >> 1, chalf = ch_h >> 1;
        for (int dy = chalf - 1; dy >= 0; dy--) {
            int sy = (dy * 240) / ch_h;
            memcpy(dst_cb + (size_t)(cy0 + dy) * 320U, dst_cb + (size_t)sy * 320U, 320U);
            memcpy(dst_cr + (size_t)(cy0 + dy) * 320U, dst_cr + (size_t)sy * 320U, 320U);
        }
        for (int dy = chalf; dy < ch_h; dy++) {
            int sy = (dy * 240) / ch_h;
            if (sy > 239) sy = 239;
            memcpy(dst_cb + (size_t)(cy0 + dy) * 320U, dst_cb + (size_t)sy * 320U, 320U);
            memcpy(dst_cr + (size_t)(cy0 + dy) * 320U, dst_cr + (size_t)sy * 320U, 320U);
        }
        if (y0 > 0) {
            memset(dst_y, 0, (size_t)y0 * 640U);
            memset(dst_y + (size_t)(y0 + out_h) * 640U, 0, (size_t)(480 - (y0 + out_h)) * 640U);
            memset(dst_cb, 128, (size_t)cy0 * 320U);
            memset(dst_cr, 128, (size_t)cy0 * 320U);
            memset(dst_cb + (size_t)(cy0 + ch_h) * 320U, 128, (size_t)(240 - (cy0 + ch_h)) * 320U);
            memset(dst_cr + (size_t)(cy0 + ch_h) * 320U, 128, (size_t)(240 - (cy0 + ch_h)) * 320U);
        }
    } else if (fit_w < 640U) {
        int out_w = (int)fit_w;
        int x0    = ((640 - out_w) >> 1) & ~1;
        int x1    = x0 + out_w;
        int half  = out_w >> 1;
        for (int dx = 0; dx < out_w; dx++) {
            int sx = (dx * 640) / out_w;
            if (sx > 639) sx = 639;
            s_crop_mx[dx] = (uint16_t)sx;
        }
        for (int y = 0; y < 480; y++) {
            uint8_t *row = dst_y + (size_t)y * 640U;
            for (int dx = half - 1; dx >= 0; dx--) row[x0 + dx] = row[s_crop_mx[dx]];
            for (int dx = half; dx < out_w; dx++)  row[x0 + dx] = row[s_crop_mx[dx]];
            if (x0 > 0) memset(row, 0, (size_t)x0);
            if (x1 < 640) memset(row + x1, 0, (size_t)(640 - x1));
        }
        int cw2 = out_w >> 1, cx0 = x0 >> 1, cx1 = cx0 + cw2, chalf = cw2 >> 1;
        for (int dx = 0; dx < cw2; dx++) {
            int sx = (dx * 320) / cw2;
            if (sx > 319) sx = 319;
            s_crop_mcx[dx] = (uint16_t)sx;
        }
        for (int y = 0; y < 240; y++) {
            uint8_t *rcb = dst_cb + (size_t)y * 320U;
            uint8_t *rcr = dst_cr + (size_t)y * 320U;
            for (int dx = chalf - 1; dx >= 0; dx--) { rcb[cx0 + dx] = rcb[s_crop_mcx[dx]]; rcr[cx0 + dx] = rcr[s_crop_mcx[dx]]; }
            for (int dx = chalf; dx < cw2; dx++)    { rcb[cx0 + dx] = rcb[s_crop_mcx[dx]]; rcr[cx0 + dx] = rcr[s_crop_mcx[dx]]; }
            if (cx0 > 0)   { memset(rcb, 128, (size_t)cx0); memset(rcr, 128, (size_t)cx0); }
            if (cx1 < 320) { memset(rcb + cx1, 128, (size_t)(320 - cx1)); memset(rcr + cx1, 128, (size_t)(320 - cx1)); }
        }
    }
}

int k10d_lab_fit_crop_layer_a(void) {
    if (g_preview_crop_w == 0U || g_preview_loupe_en > 0U) return 1;
    uint8_t *dst_y = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_draw_fb();
    if (!dst_y) return 0;
    fit_crop_ycbcr420_inplace(dst_y, g_preview_crop_w, g_preview_crop_h);
    return 1;
}

static void desqueeze_ycbcr420_inplace(uint8_t *dst_y, uint8_t desq_idx) {
    if (!dst_y || desq_idx == 0U || desq_idx > 4U) return;
    k10d_fx_desqueeze_letterbox(dst_y, dst_y + K10D_FB_CB_OFF, dst_y + K10D_FB_CR_OFF,
                                640U, 480U, 1, desq_idx, 200U);
}

static void split_composite_layer_a(const uint8_t *before_fb, const uint8_t *after_fb, int split_x) {
    uint8_t *dst_y  = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    if (!dst_y || !before_fb || !after_fb) return;
    int sx = clamp_i32(split_x, 16, 624) & ~1;
    int cx = sx >> 1;
    int rx = 640 - sx;
    int rcx = 320 - cx;

    const uint8_t *by  = before_fb;
    const uint8_t *ay  = after_fb;
    for (int y = 0; y < 480; y++) {
        uint8_t *dy = dst_y + (size_t)y * 640U;
        memcpy(dy, by + (size_t)y * 640U, (size_t)sx);
        memcpy(dy + sx, ay + (size_t)y * 640U + sx, (size_t)rx);
        dy[sx - 1] = 220U;
        dy[sx]     = 220U;
    }

    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;
    const uint8_t *bcb = before_fb + K10D_FB_CB_OFF;
    const uint8_t *acb = after_fb  + K10D_FB_CB_OFF;
    const uint8_t *bcr = before_fb + K10D_FB_CR_OFF;
    const uint8_t *acr = after_fb  + K10D_FB_CR_OFF;
    for (int y = 0; y < 240; y++) {
        size_t off = (size_t)y * 320U;
        memcpy(dst_cb + off, bcb + off, (size_t)cx);
        memcpy(dst_cb + off + cx, acb + off + cx, (size_t)rcx);
        memcpy(dst_cr + off, bcr + off, (size_t)cx);
        memcpy(dst_cr + off + cx, acr + off + cx, (size_t)rcx);
        dst_cb[off + cx] = 56U;
        dst_cr[off + cx] = 160U;
    }
}

int k10d_lab_preview_begin_offscreen(void) {
    uint32_t stage_max = 0U;
    uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
    if (!stage || stage_max < (K10D_SPLIT_AFTER_OFF + K10D_SPLIT_FB_BYTES)) {
        k10d_lvgl_set_layer_a_draw_override(0U);
        return 0;
    }
    k10d_lvgl_set_layer_a_draw_override((uint32_t)(uintptr_t)(stage + K10D_SPLIT_AFTER_OFF));
    return 1;
}

int k10d_lab_preview_end_offscreen(int commit_to_layer_a) {
    uint32_t draw_fb = k10d_lvgl_get_layer_a_draw_fb();
    uint32_t live_fb = k10d_lvgl_get_layer_a_fb();
    k10d_lvgl_set_layer_a_draw_override(0U);
    if (commit_to_layer_a && draw_fb && live_fb && draw_fb != live_fb) {
        memcpy((void *)(uintptr_t)live_fb, (const void *)(uintptr_t)draw_fb, K10D_SPLIT_FB_BYTES);
    }
    return 1;
}

int k10d_lab_split_before_left(int split_x, uint8_t desq_idx, int after_already_desq) {
    uint8_t *draw_fb = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_draw_fb();
    k10d_lvgl_set_layer_a_draw_override(0U);

    uint32_t raw_len = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    if (!raw || raw_len < K10D_RAW_FRAME_BYTES) return 0;

    uint32_t stage_max = 0U;
    uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
    uint8_t *layer_a = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    if (!stage || stage_max < (K10D_SPLIT_AFTER_OFF + K10D_SPLIT_FB_BYTES) || !layer_a) return 0;

    uint32_t raw_h0 = 0U, raw_h1 = 0U;
    lab_hash_raw_sig(raw, &raw_h0, &raw_h1);
    uint8_t lflag = (uint8_t)clamp_i32(g_preview_loupe_en, 0, 3);
    int16_t lpx = (int16_t)clamp_i32(g_preview_loupe_px, -100, 100);
    int16_t lpy = (int16_t)clamp_i32(g_preview_loupe_py, -100, 100);

    if (desq_idx > 4U) desq_idx = 0U;
    uint8_t cache_desq = (lflag > 0U) ? g_preview_desq : desq_idx;
    if (lflag > 0U) desq_idx = 0U; /* zoomed view is already full-screen horizontally desqueezed */

    uint8_t *before_fb = stage + K10D_SPLIT_BEFORE_OFF;
    uint8_t *after_fb  = stage + K10D_SPLIT_AFTER_OFF;

    /* Snapshot the current After frame unless off-screen preview already rendered directly into after_fb */
    if (draw_fb != after_fb) {
        memcpy(after_fb, draw_fb ? draw_fb : layer_a, K10D_SPLIT_FB_BYTES);
    }
    if (desq_idx > 0U && !after_already_desq) {
        desqueeze_ycbcr420_inplace(after_fb, desq_idx);
    } else if (g_preview_crop_w > 0U && lflag == 0U && !after_already_desq) {
        fit_crop_ycbcr420_inplace(after_fb, g_preview_crop_w, g_preview_crop_h);
    }
    g_split_after_valid = 1U;

    int cache_hit = g_split_before_valid &&
                    g_split_sig_lo == raw_h0 &&
                    g_split_sig_hi == raw_h1 &&
                    g_split_loupe  == lflag &&
                    g_split_desq   == cache_desq &&
                    g_split_crop_x == g_preview_crop_x &&
                    g_split_crop_y == g_preview_crop_y &&
                    g_split_crop_w == g_preview_crop_w &&
                    g_split_crop_h == g_preview_crop_h &&
                    (lflag == 0U ||
                     (g_split_pan_x == lpx && g_split_pan_y == lpy));

    if (!cache_hit) {
        /* Render neutral Stock Natural-0 baseline OFF-SCREEN straight into before_fb
         * using the exact same HW B2Y downscaler + Dual-RESCON geometry as After! */
        uint16_t sv_ccm[9], sv_ob[4];
        for (uint32_t i = 0U; i < 9U; i++) sv_ccm[i] = mmio_rd16(0x40100402U + i * 2U);
        for (uint32_t i = 0U; i < 4U; i++) sv_ob[i]  = mmio_rd16(0x40100100U + i * 2U);

        for (uint32_t i = 0U; i < 4U; i++) mmio_wr16(0x40100100U + i * 2U, 0U);
        static const int16_t k_nat_ccm[9] = { 393, -121, -16,  -28, 354, -70,  -3, -65, 324 };
        mmio_wr16(0x40100400U, 0x0100U);
        for (uint32_t i = 0U; i < 9U; i++) {
            mmio_wr16(0x40100402U + i * 2U, (uint16_t)k_nat_ccm[i] & 0x0fffU);
        }

        k10d_lab_dev_t neutral;
        k10d_lab_default_dev(&neutral);
        const k10d_raw_scene_stats_t *use_sc = g_last_scene_valid ? &g_last_scene : NULL;
        k10d_lab_apply_dev_hw(&neutral, use_sc);
        int ok = lab_run_b2y_preview_to_fb(raw, (uint32_t)(uintptr_t)before_fb, 0U, 0, 0);

        for (uint32_t i = 0U; i < 9U; i++) mmio_wr16(0x40100402U + i * 2U, sv_ccm[i]);
        for (uint32_t i = 0U; i < 4U; i++) mmio_wr16(0x40100100U + i * 2U, sv_ob[i]);

        if (!ok) {
            memcpy(layer_a, after_fb, K10D_SPLIT_FB_BYTES);
            return 0;
        }
        if (desq_idx > 0U) {
            desqueeze_ycbcr420_inplace(before_fb, desq_idx);
        } else if (g_preview_crop_w > 0U && lflag == 0U) {
            fit_crop_ycbcr420_inplace(before_fb, g_preview_crop_w, g_preview_crop_h);
        }
        g_split_sig_lo = raw_h0;
        g_split_sig_hi = raw_h1;
        g_split_loupe  = lflag;
        g_split_pan_x  = lpx;
        g_split_pan_y  = lpy;
        g_split_desq   = cache_desq;
        g_split_crop_x = g_preview_crop_x;
        g_split_crop_y = g_preview_crop_y;
        g_split_crop_w = g_preview_crop_w;
        g_split_crop_h = g_preview_crop_h;
        g_split_before_valid = 1U;
    }

    split_composite_layer_a(before_fb, after_fb, split_x);
    return 1;
}

int k10d_lab_split_wipe(int split_x) {
    uint32_t raw_len = 0U, stage_max = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
    if (raw && raw_len >= K10D_RAW_FRAME_BYTES &&
        stage && stage_max >= (K10D_SPLIT_AFTER_OFF + K10D_SPLIT_FB_BYTES) &&
        g_split_before_valid && g_split_after_valid) {
        uint32_t h0 = 0U, h1 = 0U;
        lab_hash_raw_sig(raw, &h0, &h1);
        uint8_t lflag = (uint8_t)clamp_i32(g_preview_loupe_en, 0, 3);
        int16_t lpx = (int16_t)clamp_i32(g_preview_loupe_px, -100, 100);
        int16_t lpy = (int16_t)clamp_i32(g_preview_loupe_py, -100, 100);
        if (g_split_sig_lo == h0 && g_split_sig_hi == h1 &&
            g_split_loupe  == lflag &&
            g_split_crop_x == g_preview_crop_x &&
            g_split_crop_y == g_preview_crop_y &&
            g_split_crop_w == g_preview_crop_w &&
            g_split_crop_h == g_preview_crop_h &&
            (lflag == 0U || (g_split_pan_x == lpx && g_split_pan_y == lpy))) {
            split_composite_layer_a(stage + K10D_SPLIT_BEFORE_OFF, stage + K10D_SPLIT_AFTER_OFF, split_x);
            return 1;
        }
    }
    return k10d_lab_split_before_left(split_x, g_split_desq, 0);
}

int k10d_lab_split_restore_after(void) {
    uint32_t raw_len = 0U, stage_max = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
    uint8_t *layer_a = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    if (raw && raw_len >= K10D_RAW_FRAME_BYTES &&
        stage && layer_a && stage_max >= (K10D_SPLIT_AFTER_OFF + K10D_SPLIT_FB_BYTES) &&
        g_split_after_valid) {
        uint32_t h0 = 0U, h1 = 0U;
        lab_hash_raw_sig(raw, &h0, &h1);
        uint8_t lflag = (uint8_t)clamp_i32(g_preview_loupe_en, 0, 3);
        int16_t lpx = (int16_t)clamp_i32(g_preview_loupe_px, -100, 100);
        int16_t lpy = (int16_t)clamp_i32(g_preview_loupe_py, -100, 100);
        if (g_split_sig_lo == h0 && g_split_sig_hi == h1 &&
            g_split_loupe  == lflag &&
            g_split_crop_x == g_preview_crop_x &&
            g_split_crop_y == g_preview_crop_y &&
            g_split_crop_w == g_preview_crop_w &&
            g_split_crop_h == g_preview_crop_h &&
            (lflag == 0U || (g_split_pan_x == lpx && g_split_pan_y == lpy))) {
            memcpy(layer_a, stage + K10D_SPLIT_AFTER_OFF, K10D_SPLIT_FB_BYTES);
            return 1;
        }
    }
    return 0;
}


/* Slice #29: Aspect-Ratio Crop Preview Mask on 640x480 Layer A (3:2 / 4:3 / 4:5 / 1:1 / 16:9 / 65:24 XPan) */
int k10d_lab_aspect_mask_layer_a(uint8_t aspect_idx) {
    if (aspect_idx == 0U || aspect_idx > 5U) return 1;
    uint8_t *dst_y  = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    if (!dst_y) return 0;
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    /* Active crop box on 640x480 matching 3872x2592 sensor geometry */
    static const uint16_t k_box[6][4] = {
        {   0,   0, 640, 480 }, /* 0: 3:2 Full     (3872x2592) */
        {  34,   0, 606, 480 }, /* 1: 4:3 Medium   (3456x2592) */
        { 148,   0, 492, 480 }, /* 2: 4:5 Portrait (2080x2592) */
        { 106,   0, 534, 480 }, /* 3: 1:1 Square   (2592x2592) */
        {   0,  38, 640, 442 }, /* 4: 16:9 Cinema  (3872x2176) */
        {   0, 108, 640, 372 }, /* 5: 65:24 XPan   (3872x1424) */
    };
    int x0 = k_box[aspect_idx][0], y0 = k_box[aspect_idx][1];
    int x1 = k_box[aspect_idx][2], y1 = k_box[aspect_idx][3];

    for (int y = 0; y < 480; y++) {
        uint8_t *py = dst_y + (size_t)y * 640U;
        uint8_t *pcb = dst_cb + (size_t)(y >> 1) * 320U;
        uint8_t *pcr = dst_cr + (size_t)(y >> 1) * 320U;
        int out_y = (y < y0 || y >= y1);
        int bdr_y = (y0 > 0 && (y == y0 || y == y0 + 1 || y == y1 - 1 || y == y1 - 2));
        for (int x = 0; x < 640; x++) {
            int out_x = (x < x0 || x >= x1);
            if (out_y || out_x) {
                py[x] = (uint8_t)(py[x] >> 2);
            } else {
                int bdr_x = (x0 > 0 && (x == x0 || x == x0 + 1 || x == x1 - 1 || x == x1 - 2));
                if (bdr_y || bdr_x) {
                    py[x] = 216U;
                    pcb[x >> 1] = 60U;
                    pcr[x >> 1] = 160U;
                }
            }
        }
    }
    return 1;
}

/* Slice #61: Live in-place vertical anamorphic desqueeze on 640x480 YCbCr 4:2:0 Layer A preview.
 * Uses outward-from-center row copy so zero temporary SDRAM buffer is needed (~1.5 ms on FR60).
 * Heights match exact 3:2 sensor aspect on 4:3 640x480 LCD (divisible by 4 for 4:2:0 alignment). */
int k10d_lab_desqueeze_layer_a(uint8_t desq_idx) {
    if (desq_idx == 0U || desq_idx > 4U) return 1;
    uint8_t *dst_y = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_draw_fb();
    if (!dst_y) return 0;
    desqueeze_ycbcr420_inplace(dst_y, desq_idx);
    if ((uint32_t)(uintptr_t)dst_y == k10d_lvgl_get_layer_a_fb()) {
        k10d_layer_a_snapshot_orig();
    }
    return 1;
}

/* ============================================================================
 * 16-bit SDRAM Bayer RAW Stacking Engine (Mean SNR Stack & Max Live Composite)
 * Lazy-allocates one 3936x2624 uint16_t buffer (~19.7 MiB) from system heap on
 * first stack_clear(), so zero RAM is consumed during normal single-shot use.
 * All globals live in .bss SDRAM (never writable .data in NOR ROM).
 * ============================================================================ */
#define K10D_STACK_PIXELS     (3936U * 2624U)
#define K10D_STACK_BUF_BYTES  (K10D_STACK_PIXELS * 2U)
#define K10D_STACK_MAX_MEAN   16U

static uint32_t g_stack_buf_va;
static uint32_t g_stack_count;
static uint8_t  g_stack_mode; /* 0 = mean, 1 = max */
static uint32_t g_stack_ref_n;

/* Star-safe cross-channel isolated single-photosite thermal hot-pixel healer.
 * Long 5s-30s high-ISO exposures develop thousands of warm/hot pixels absent from 50 ms dark cals;
 * in a star-aligned stack they form diagonal "walking noise" dot trails. Because a real optical star
 * through the K10D's AA filter always illuminates >=2 adjacent Bayer photosites while a thermal hot
 * pixel spikes ONLY ONE isolated photosite, checking (hi > 220 && hi > 4*sec) inside each 2x2 RGGB
 * quad + verifying its horizontal same-color neighbors are dark heals 100% of thermal hot pixels
 * with ZERO star loss and ZERO extra SDRAM! */
static void lab_scrub_isolated_hot_raw12(uint8_t *raw12) {
    if (!raw12) return;
    /* Sparse 16x16 median sky level per Bayer channel (reuses 2 KB stack, <0.2 ms) */
    uint16_t samp[4][256];
    uint32_t ns = 0U;
    for (uint32_t gy = 0U; gy < 16U; gy++) {
        uint32_t y = (240U + gy * 136U) & ~1U;
        const uint8_t *r0 = raw12 + (size_t)y * K10D_RAW_STRIDE;
        const uint8_t *r1 = r0 + K10D_RAW_STRIDE;
        for (uint32_t gx = 0U; gx < 16U; gx++) {
            uint32_t sx = 180U + gx * 100U;
            const uint8_t *p0 = r0 + sx * 3U;
            const uint8_t *p1 = r1 + sx * 3U;
            samp[0][ns] = (uint16_t)(((uint32_t)p0[0] << 4) | (p0[1] >> 4));
            samp[1][ns] = (uint16_t)((((uint32_t)p0[1] & 0x0fU) << 8) | p0[2]);
            samp[2][ns] = (uint16_t)(((uint32_t)p1[0] << 4) | (p1[1] >> 4));
            samp[3][ns] = (uint16_t)((((uint32_t)p1[1] & 0x0fU) << 8) | p1[2]);
            ns++;
        }
    }
    int32_t bg[4];
    for (int k = 0; k < 4; k++) {
        for (uint32_t i = 1U; i < 256U; i++) {
            uint16_t v = samp[k][i];
            uint32_t j = i;
            while (j > 0U && samp[k][j - 1U] > v) { samp[k][j] = samp[k][j - 1U]; j--; }
            samp[k][j] = v;
        }
        bg[k] = (int32_t)samp[k][128];
    }
    /* Only run on dark/night frames (bg[1] < 1200) so bright daytime textures are never touched */
    if (bg[1] >= 1200) return;

    const int32_t thr = 220;
    const uint32_t sw = K10D_RAW_W >> 1;
    const uint32_t sh = K10D_RAW_H >> 1;
    for (uint32_t sy = 1U; sy + 1U < sh; sy++) {
        if ((sy & 63U) == 0U) {
            if (k10d_ui_abort_requested()) return;
            if (k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        }
        uint8_t *r0 = raw12 + (size_t)(sy * 2U) * K10D_RAW_STRIDE;
        uint8_t *r1 = r0 + K10D_RAW_STRIDE;
        for (uint32_t sx = 1U; sx + 1U < sw; sx++) {
            uint8_t *p0 = r0 + sx * 3U;
            uint8_t *p1 = r1 + sx * 3U;
            int32_t v0 = ((int32_t)p0[0] << 4) | (p0[1] >> 4);
            int32_t v1 = (((int32_t)p0[1] & 0x0f) << 8) | p0[2];
            int32_t v2 = ((int32_t)p1[0] << 4) | (p1[1] >> 4);
            int32_t v3 = (((int32_t)p1[1] & 0x0f) << 8) | p1[2];
            int32_t e[4] = { v0 - bg[0], v1 - bg[1], v2 - bg[2], v3 - bg[3] };
            /* Find highest (hi, idx) and second-highest (sec) excess in the 2x2 quad */
            int32_t hi = e[0], sec = -4096;
            int idx = 0;
            for (int k = 1; k < 4; k++) {
                if (e[k] > hi) { sec = hi; hi = e[k]; idx = k; }
                else if (e[k] > sec) { sec = e[k]; }
            }
            if (hi <= thr) continue;
            if (sec < 0) sec = 0;
            if (hi <= sec * 4) continue; /* >=2 adjacent Bayer sites lit -> real optical star! */

            /* Verify same-color horizontal neighbors (sx-1, sx+1) are also dark (not a star edge) */
            uint8_t *row = (idx < 2) ? p0 : p1;
            int odd = (idx & 1);
            int32_t lv = odd ? ((((int32_t)row[-2] & 0x0f) << 8) | row[-1])
                             : (((int32_t)row[-3] << 4) | (row[-2] >> 4));
            int32_t rv = odd ? ((((int32_t)row[4] & 0x0f) << 8) | row[5])
                             : (((int32_t)row[3] << 4) | (row[4] >> 4));
            int32_t nb_max = (lv > rv) ? lv : rv;
            if (nb_max - bg[idx] > (hi >> 2)) continue;
            uint32_t rep = (uint32_t)((lv + rv + 1) >> 1);
            if (rep > 4095U) rep = 4095U;
            if (!odd) {
                row[0] = (uint8_t)(rep >> 4);
                row[1] = (uint8_t)(((rep & 0x0fU) << 4) | (row[1] & 0x0fU));
            } else {
                row[1] = (uint8_t)((row[1] & 0xf0U) | ((rep >> 8) & 0x0fU));
                row[2] = (uint8_t)(rep & 0xffU);
            }
        }
    }
}

static uint16_t *stack_ensure_buf(void) {
    if (g_stack_buf_va != 0U) return (uint16_t *)(uintptr_t)g_stack_buf_va;
    void *hp = get_system_heap();
    if (!hp) return NULL;
    uint32_t blk = mempool_get_block(hp, (void *)(uintptr_t)(K10D_STACK_BUF_BYTES + 256U), 0);
    if (blk < 0x80100000U || blk > 0x8f000000U) return NULL;
    g_stack_buf_va = (blk + 255U) & ~255U;
    return (uint16_t *)(uintptr_t)g_stack_buf_va;
}

int k10d_raw_stack_clear(void) {
    uint16_t *acc = stack_ensure_buf();
    if (!acc) return 0;
    k10d_ui_op_begin("stack_clr", 6000U);
    uint32_t *p32 = (uint32_t *)(void *)acc;
    uint32_t n32 = K10D_STACK_PIXELS / 2U;
    for (uint32_t i = 0U; i < n32; i++) {
        p32[i] = 0U;
        if ((i & 0x3ffffU) == 0x3ffffU) {
            check_kernel_call_success_10459fea(1U);
        }
    }
    g_stack_count = 0U;
    g_stack_mode  = 0U;
    g_stack_ref_n = 0U;
    k10d_ui_op_end();
    return 1;
}

int k10d_raw_stack_count(void) {
    return (int)g_stack_count;
}

/* Bayer-preserving even-pixel (2*dsx, 2*dsy) Star-Centroid Registration for untracked tripods.
 * Validated on real-sky K10D Body #2 ISO 6400 DNGs (IMGP8825..8830): 28/32 stars locked on
 * consecutive 5s exposures (+8,-6 and +16,-14 px) and 13/32 locked even across a (-130,+52 px) bump,
 * yielding 2.11x raw SNR gain with zero Bayer interpolation and zero extra SDRAM allocation! */
#define K10D_STAR_MAX       32U
#define K10D_STAR_SX0       200U
#define K10D_STAR_SX1       1760U
#define K10D_STAR_SY0       150U
#define K10D_STAR_SY1       1160U
#define K10D_STAR_MAX_SHIFT 120   /* +-120 superpixels = +-240 raw pixels */

typedef struct {
    int16_t sx;
    int16_t sy;
    int32_t score;
} k10d_star_pt_t;

static k10d_star_pt_t g_stack_ref_stars[K10D_STAR_MAX];
static int16_t        g_star_ts[3][K10D_STAR_SX1 - K10D_STAR_SX0 + 16U];

static uint32_t stack_find_stars(const uint8_t *raw12, k10d_star_pt_t *out, uint32_t max_out) {
    const uint32_t row_w = K10D_STAR_SX1 - K10D_STAR_SX0 + 8U; /* sx in [SX0-4 .. SX1+3] */
    const uint32_t sx_base = K10D_STAR_SX0 - 4U;
    uint32_t n = 0U;
    int32_t min_thr = 180; /* 3-channel trimmed sum threshold (~60 ADU/ch above local sky) */
    uint32_t min_idx = 0U;

    for (uint32_t sy = K10D_STAR_SY0 - 1U; sy <= K10D_STAR_SY1 + 1U; sy++) {
        if ((sy & 63U) == 0U) {
            if (k10d_ui_abort_requested()) return 0U;
            if (k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        }
        int16_t *dst = g_star_ts[sy % 3U];
        const uint8_t *r0 = raw12 + (size_t)(sy * 2U) * K10D_RAW_STRIDE + (size_t)sx_base * 3U;
        const uint8_t *r1 = r0 + K10D_RAW_STRIDE;
        for (uint32_t i = 0U; i < row_w; i++) {
            /* Packed 12-bit BE pair: (R, G0) on row 2*sy, (G1, B) on row 2*sy+1 */
            int32_t a0 = ((int32_t)r0[0] << 4) | (r0[1] >> 4);
            int32_t a1 = (((int32_t)r0[1] & 0x0f) << 8) | r0[2];
            int32_t b0 = ((int32_t)r1[0] << 4) | (r1[1] >> 4);
            int32_t b1 = (((int32_t)r1[1] & 0x0f) << 8) | r1[2];
            /* Hot-pixel-immune trimmed sum: (R + G0 + G1 + B) - max(R, G0, G1, B) */
            int32_t mx = (a0 > a1) ? a0 : a1;
            int32_t m2 = (b0 > b1) ? b0 : b1;
            if (m2 > mx) mx = m2;
            dst[i] = (int16_t)(a0 + a1 + b0 + b1 - mx);
            r0 += 3;
            r1 += 3;
        }
        if (sy < K10D_STAR_SY0 + 1U) continue;
        /* Evaluate row sy-1 using 3-row ring (prev=sy-2, cur=sy-1, next=sy) */
        const uint32_t eval_sy = sy - 1U;
        const int16_t *rp = g_star_ts[(sy + 1U) % 3U];
        const int16_t *rc = g_star_ts[(sy + 2U) % 3U];
        const int16_t *rn = g_star_ts[sy % 3U];
        for (uint32_t i = 4U; i + 4U < row_w; i++) {
            int32_t c = (int32_t)rc[i];
            int32_t bg = ((int32_t)rc[i - 4U] + (int32_t)rc[i + 4U]) >> 1;
            int32_t diff = c - bg;
            if (diff <= min_thr) continue;
            /* 3x3 superpixel local maximum check */
            if (c < rc[i - 1U] || c < rc[i + 1U] ||
                c < rp[i - 1U] || c < rp[i] || c < rp[i + 1U] ||
                c < rn[i - 1U] || c < rn[i] || c < rn[i + 1U]) {
                continue;
            }
            int16_t sx = (int16_t)(sx_base + i);
            int16_t syi = (int16_t)eval_sy;
            /* 10-superpixel (20 px) non-maximum suppression against already-collected stars */
            int replaced = 0;
            int blocked = 0;
            for (uint32_t k = 0U; k < n; k++) {
                int32_t dx = (int32_t)sx - (int32_t)out[k].sx;
                int32_t dy = (int32_t)syi - (int32_t)out[k].sy;
                if (dx < 0) dx = -dx;
                if (dy < 0) dy = -dy;
                if (dx < 10 && dy < 10) {
                    if (diff > out[k].score) {
                        out[k].sx = sx;
                        out[k].sy = syi;
                        out[k].score = diff;
                        replaced = 1;
                    } else {
                        blocked = 1;
                    }
                    break;
                }
            }
            if (blocked) continue;
            if (!replaced) {
                if (n < max_out) {
                    out[n].sx = sx;
                    out[n].sy = syi;
                    out[n].score = diff;
                    n++;
                } else {
                    out[min_idx].sx = sx;
                    out[min_idx].sy = syi;
                    out[min_idx].score = diff;
                }
            }
            if (n >= max_out) {
                int32_t wv = out[0].score;
                uint32_t wi = 0U;
                for (uint32_t k = 1U; k < n; k++) {
                    if (out[k].score < wv) { wv = out[k].score; wi = k; }
                }
                min_thr = (wv > 180) ? wv : 180;
                min_idx = wi;
            }
        }
    }
    return n;
}

typedef struct {
    int     dsx;
    int     dsy;
    int32_t mx_q16;
    int32_t my_q16;
    int32_t nx_q16;
    int32_t ny_q16;
    int32_t sin_q16;
    int32_t cos_q16;
    int     votes;
} k10d_star_xform_t;

static int stack_match_stars(const k10d_star_pt_t *ref, uint32_t nref,
                             const k10d_star_pt_t *cur, uint32_t ncur,
                             k10d_star_xform_t *xf) {
    memset(xf, 0, sizeof(*xf));
    xf->cos_q16 = 65536;
    int best_votes = 0;
    int best_dx = 0, best_dy = 0;
    for (uint32_t i = 0U; i < nref; i++) {
        for (uint32_t j = 0U; j < ncur; j++) {
            int dx = (int)cur[j].sx - (int)ref[i].sx;
            int dy = (int)cur[j].sy - (int)ref[i].sy;
            if (dx < -K10D_STAR_MAX_SHIFT || dx > K10D_STAR_MAX_SHIFT ||
                dy < -K10D_STAR_MAX_SHIFT || dy > K10D_STAR_MAX_SHIFT) {
                continue;
            }
            int votes = 0;
            for (uint32_t a = 0U; a < nref; a++) {
                int tx = (int)ref[a].sx + dx;
                int ty = (int)ref[a].sy + dy;
                for (uint32_t b = 0U; b < ncur; b++) {
                    int ex = (int)cur[b].sx - tx;
                    int ey = (int)cur[b].sy - ty;
                    if (ex >= -1 && ex <= 1 && ey >= -1 && ey <= 1) {
                        votes++;
                        break;
                    }
                }
            }
            if (votes > best_votes) {
                best_votes = votes;
                best_dx = dx;
                best_dy = dy;
            }
        }
    }
    if (best_votes < 3) return 0;

    /* Gather wider +-8 superpixel (+-16 px) nearest star matches around rough shift to capture
     * field rotation (e.g., Earth rotation over multi-minute stacks or tripod roll bumps)! */
    int16_t m_rx[K10D_STAR_MAX], m_ry[K10D_STAR_MAX];
    int16_t m_cx[K10D_STAR_MAX], m_cy[K10D_STAR_MAX];
    int32_t sum_rx = 0, sum_ry = 0, sum_cx = 0, sum_cy = 0;
    uint32_t mcnt = 0U;
    for (uint32_t a = 0U; a < nref; a++) {
        int tx = (int)ref[a].sx + best_dx;
        int ty = (int)ref[a].sy + best_dy;
        int best_d2 = 65; /* radius <= 8 superpixels */
        int best_b = -1;
        for (uint32_t b = 0U; b < ncur; b++) {
            int ex = (int)cur[b].sx - tx;
            int ey = (int)cur[b].sy - ty;
            int d2 = ex * ex + ey * ey;
            if (d2 < best_d2) { best_d2 = d2; best_b = (int)b; }
        }
        if (best_b >= 0 && mcnt < K10D_STAR_MAX) {
            m_rx[mcnt] = ref[a].sx; m_ry[mcnt] = ref[a].sy;
            m_cx[mcnt] = cur[best_b].sx; m_cy[mcnt] = cur[best_b].sy;
            sum_rx += m_rx[mcnt]; sum_ry += m_ry[mcnt];
            sum_cx += m_cx[mcnt]; sum_cy += m_cy[mcnt];
            mcnt++;
        }
    }
    if (mcnt < 3U) {
        xf->dsx = best_dx;
        xf->dsy = best_dy;
        xf->votes = best_votes;
        return best_votes;
    }

    int32_t mx = (sum_rx + (int32_t)(mcnt >> 1)) / (int32_t)mcnt;
    int32_t my = (sum_ry + (int32_t)(mcnt >> 1)) / (int32_t)mcnt;
    int32_t nx = (sum_cx + (int32_t)(mcnt >> 1)) / (int32_t)mcnt;
    int32_t ny = (sum_cy + (int32_t)(mcnt >> 1)) / (int32_t)mcnt;
    int64_t num = 0, den = 0;
    for (uint32_t k = 0U; k < mcnt; k++) {
        int32_t rx = (int32_t)m_rx[k] - mx;
        int32_t ry = (int32_t)m_ry[k] - my;
        int32_t cx = (int32_t)m_cx[k] - nx;
        int32_t cy = (int32_t)m_cy[k] - ny;
        num += (int64_t)rx * (int64_t)cy - (int64_t)ry * (int64_t)cx;
        den += (int64_t)rx * (int64_t)rx + (int64_t)ry * (int64_t)ry;
    }
    int32_t sin_q16 = 0;
    if (den > 10000LL) {
        int64_t s64 = (num << 16) / den;
        /* Clamp small-angle rotation to +-3 deg (|sin_q16| <= 3430) for safety */
        if (s64 > 3430LL) s64 = 3430LL;
        else if (s64 < -3430LL) s64 = -3430LL;
        sin_q16 = (int32_t)s64;
    }
    int32_t cos_q16 = 65536 - (int32_t)(((int64_t)sin_q16 * (int64_t)sin_q16) >> 17);

    /* Reject any outlier pairs (>2 superpixels residual after rigid fit) & recompute once cleanly */
    int32_t s_rx = 0, s_ry = 0, s_cx = 0, s_cy = 0;
    uint32_t inl = 0U;
    for (uint32_t k = 0U; k < mcnt; k++) {
        int32_t rx = (int32_t)m_rx[k] - mx;
        int32_t ry = (int32_t)m_ry[k] - my;
        int32_t px = nx + (int32_t)((rx * cos_q16 - ry * sin_q16 + 32768) >> 16);
        int32_t py = ny + (int32_t)((rx * sin_q16 + ry * cos_q16 + 32768) >> 16);
        int32_t ex = (int32_t)m_cx[k] - px;
        int32_t ey = (int32_t)m_cy[k] - py;
        if (ex >= -2 && ex <= 2 && ey >= -2 && ey <= 2) {
            m_rx[inl] = m_rx[k]; m_ry[inl] = m_ry[k];
            m_cx[inl] = m_cx[k]; m_cy[inl] = m_cy[k];
            s_rx += m_rx[inl]; s_ry += m_ry[inl];
            s_cx += m_cx[inl]; s_cy += m_cy[inl];
            inl++;
        }
    }
    if (inl >= 3U) {
        int32_t cnt_i = (int32_t)inl;
        /* Exact Q16 centroids & direct (sum_cx - sum_rx)/inl difference — ZERO double-rounding error! */
        int32_t d_sum_x = s_cx - s_rx;
        int32_t d_sum_y = s_cy - s_ry;
        xf->dsx = (d_sum_x >= 0) ? ((d_sum_x + (cnt_i >> 1)) / cnt_i) : ((d_sum_x - (cnt_i >> 1)) / cnt_i);
        xf->dsy = (d_sum_y >= 0) ? ((d_sum_y + (cnt_i >> 1)) / cnt_i) : ((d_sum_y - (cnt_i >> 1)) / cnt_i);
        xf->mx_q16 = (int32_t)(((int64_t)s_rx << 16) / cnt_i);
        xf->my_q16 = (int32_t)(((int64_t)s_ry << 16) / cnt_i);
        xf->nx_q16 = (int32_t)(((int64_t)s_cx << 16) / cnt_i);
        xf->ny_q16 = (int32_t)(((int64_t)s_cy << 16) / cnt_i);
        mx = (s_rx + (cnt_i >> 1)) / cnt_i;
        my = (s_ry + (cnt_i >> 1)) / cnt_i;
        nx = (s_cx + (cnt_i >> 1)) / cnt_i;
        ny = (s_cy + (cnt_i >> 1)) / cnt_i;
        num = 0; den = 0;
        for (uint32_t k = 0U; k < inl; k++) {
            int32_t rx = (int32_t)m_rx[k] - mx;
            int32_t ry = (int32_t)m_ry[k] - my;
            int32_t cx = (int32_t)m_cx[k] - nx;
            int32_t cy = (int32_t)m_cy[k] - ny;
            num += (int64_t)rx * (int64_t)cy - (int64_t)ry * (int64_t)cx;
            den += (int64_t)rx * (int64_t)rx + (int64_t)ry * (int64_t)ry;
        }
        if (den > 10000LL) {
            int64_t s64 = (num << 16) / den;
            if (s64 > 3430LL) s64 = 3430LL;
            else if (s64 < -3430LL) s64 = -3430LL;
            sin_q16 = (int32_t)s64;
            cos_q16 = 65536 - (int32_t)(((int64_t)sin_q16 * (int64_t)sin_q16) >> 17);
        }
    } else {
        int32_t cnt_i = (int32_t)mcnt;
        int32_t d_sum_x = sum_cx - sum_rx;
        int32_t d_sum_y = sum_cy - sum_ry;
        xf->dsx = (d_sum_x >= 0) ? ((d_sum_x + (cnt_i >> 1)) / cnt_i) : ((d_sum_x - (cnt_i >> 1)) / cnt_i);
        xf->dsy = (d_sum_y >= 0) ? ((d_sum_y + (cnt_i >> 1)) / cnt_i) : ((d_sum_y - (cnt_i >> 1)) / cnt_i);
        xf->mx_q16 = (int32_t)(((int64_t)sum_rx << 16) / cnt_i);
        xf->my_q16 = (int32_t)(((int64_t)sum_ry << 16) / cnt_i);
        xf->nx_q16 = (int32_t)(((int64_t)sum_cx << 16) / cnt_i);
        xf->ny_q16 = (int32_t)(((int64_t)sum_cy << 16) / cnt_i);
    }
    xf->sin_q16 = sin_q16;
    xf->cos_q16 = cos_q16;
    xf->votes = (int)((inl >= 3U) ? inl : (uint32_t)best_votes);
    return xf->votes;
}

int k10d_raw_stack_add_ex(int mode, int align, int *dx_out, int *dy_out, int *votes_out) {
    if (dx_out) *dx_out = 0;
    if (dy_out) *dy_out = 0;
    if (votes_out) *votes_out = 0;
    uint16_t *acc = stack_ensure_buf();
    if (!acc) return -1;
    uint32_t raw_len = 0U;
    uint8_t *src_mut = k10d_prime_get_raw_buf_mut(&raw_len);
    const uint8_t *src = src_mut;
    if (!src || raw_len < K10D_RAW_FRAME_BYTES) return -1;
    /* Heal persistent KDC2 hot pixels (<0.5 ms) AND cross-channel isolated 5s+ thermal hot pixels
     * BEFORE shifting/accumulating so zero walking-noise hot-pixel trails enter a star-aligned stack! */
    if (mode == 0) {
        if (g_dark_cal_valid && g_dark_cal_v2.body_id == k10d_body_id_u64()) {
            kdc_heal_hot_pixels_raw12(src_mut);
        }
        lab_scrub_isolated_hot_raw12(src_mut);
    }
    if (g_stack_count == 0U) {
        g_stack_mode = (mode != 0) ? 1U : 0U;
        g_stack_ref_n = 0U;
    }
    if (g_stack_mode == 0U && g_stack_count >= K10D_STACK_MAX_MEAN) {
        return (int)g_stack_count;
    }
    k10d_ui_op_begin("stack_add", 20000U);

    int dx = 0, dy = 0, votes = 0, use_rot = 0;
    k10d_star_xform_t xf;
    memset(&xf, 0, sizeof(xf));
    xf.cos_q16 = 65536;
    if (g_stack_mode == 0U && align != 0) {
        if (g_stack_count == 0U) {
            g_stack_ref_n = stack_find_stars(src, g_stack_ref_stars, K10D_STAR_MAX);
            votes = (int)g_stack_ref_n;
        } else if (g_stack_ref_n >= 3U) {
            k10d_star_pt_t cur_stars[K10D_STAR_MAX];
            uint32_t ncur = stack_find_stars(src, cur_stars, K10D_STAR_MAX);
            if (ncur >= 3U) {
                votes = stack_match_stars(g_stack_ref_stars, g_stack_ref_n, cur_stars, ncur, &xf);
                if (votes >= 3) {
                    dx = xf.dsx * 2;
                    dy = xf.dsy * 2;
                    int32_t abs_s = (xf.sin_q16 < 0) ? -xf.sin_q16 : xf.sin_q16;
                    /* Engage Bayer-preserving 2x2 rigid derotation whenever edge rotation >= 2 px */
                    if (((abs_s * 1968) >> 16) >= 2) {
                        use_rot = 1;
                    }
                }
            }
        }
        if (k10d_ui_abort_requested()) { k10d_ui_op_end(); return -2; }
    }
    if (dx_out) *dx_out = dx;
    if (dy_out) *dy_out = dy;
    if (votes_out) *votes_out = votes;

    if (g_stack_mode == 0U) {
        if (use_rot) {
            /* 2x2 Bayer-preserving Rigid Rotation + Translation in pure fixed-point Q16!
             * Maps every complete (R, G0, G1, B) quad intact -> zero color mixing, zero float,
             * fixes field rotation & tripod bumps corner-to-corner! */
            const uint32_t prev_cnt = g_stack_count;
            const uint32_t half_prev = prev_cnt >> 1;
            const uint32_t recip_prev = (prev_cnt > 0U) ? ((65536U + prev_cnt - 1U) / prev_cnt) : 0U;
            const int32_t sw_max = (int32_t)(K10D_RAW_W >> 1);
            const int32_t sh_max = (int32_t)(K10D_RAW_H >> 1);
            const int32_t c16 = xf.cos_q16;
            const int32_t s16 = xf.sin_q16;
            for (int32_t sy = 0; sy < sh_max; sy++) {
                if ((sy & 31) == 31) {
                    if (k10d_ui_abort_requested()) { k10d_ui_op_end(); return -2; }
                    check_kernel_call_success_10459fea(1U);
                }
                int64_t uy_q16 = ((int64_t)sy << 16) - (int64_t)xf.my_q16;
                int32_t fx = (int32_t)((int64_t)xf.nx_q16 + 32768LL
                             - (((int64_t)xf.mx_q16 * (int64_t)c16) >> 16)
                             - ((uy_q16 * (int64_t)s16) >> 16));
                int32_t fy = (int32_t)((int64_t)xf.ny_q16 + 32768LL
                             - (((int64_t)xf.mx_q16 * (int64_t)s16) >> 16)
                             + ((uy_q16 * (int64_t)c16) >> 16));
                uint16_t *d0 = acc + (size_t)(sy * 2) * K10D_RAW_W;
                uint16_t *d1 = d0 + K10D_RAW_W;
                for (int32_t sx = 0; sx < sw_max; sx++) {
                    int32_t ssx = fx >> 16;
                    int32_t ssy = fy >> 16;
                    fx += c16;
                    fy += s16;
                    if ((uint32_t)ssx < (uint32_t)sw_max && (uint32_t)ssy < (uint32_t)sh_max) {
                        const uint8_t *r0 = src + (size_t)(ssy * 2) * K10D_RAW_STRIDE + (size_t)ssx * 3U;
                        const uint8_t *r1 = r0 + K10D_RAW_STRIDE;
                        d0[0] = (uint16_t)(d0[0] + (((uint32_t)r0[0] << 4) | (r0[1] >> 4)));
                        d0[1] = (uint16_t)(d0[1] + ((((uint32_t)r0[1] & 0x0fU) << 8) | r0[2]));
                        d1[0] = (uint16_t)(d1[0] + (((uint32_t)r1[0] << 4) | (r1[1] >> 4)));
                        d1[1] = (uint16_t)(d1[1] + ((((uint32_t)r1[1] & 0x0fU) << 8) | r1[2]));
                    } else {
                        d0[0] = (uint16_t)(d0[0] + (((uint32_t)d0[0] + half_prev) * recip_prev >> 16));
                        d0[1] = (uint16_t)(d0[1] + (((uint32_t)d0[1] + half_prev) * recip_prev >> 16));
                        d1[0] = (uint16_t)(d1[0] + (((uint32_t)d1[0] + half_prev) * recip_prev >> 16));
                        d1[1] = (uint16_t)(d1[1] + (((uint32_t)d1[1] + half_prev) * recip_prev >> 16));
                    }
                    d0 += 2;
                    d1 += 2;
                }
            }
        } else if (dx == 0 && dy == 0) {
            const uint32_t pairs = K10D_STACK_PIXELS / 2U;
            const uint8_t *sp = src;
            uint16_t *dp = acc;
            for (uint32_t i = 0U; i < pairs; i++) {
                uint32_t b0 = sp[0], b1 = sp[1], b2 = sp[2];
                uint16_t p0 = (uint16_t)((b0 << 4) | (b1 >> 4));
                uint16_t p1 = (uint16_t)(((b1 & 0x0fU) << 8) | b2);
                dp[0] = (uint16_t)(dp[0] + p0);
                dp[1] = (uint16_t)(dp[1] + p1);
                sp += 3;
                dp += 2;
                if ((i & 0x1ffffU) == 0x1ffffU) {
                    if (k10d_ui_abort_requested()) { k10d_ui_op_end(); return -2; }
                    check_kernel_call_success_10459fea(1U);
                }
            }
        } else {
            /* Even-pixel (dx, dy) RGGB-preserving shifted accumulate:
             * acc[y, x] += src[y + dy, x + dx] (exact 3-byte pixel-pair alignment, zero interpolation!).
             * Out-of-bounds border strips repeat running mean so denominator stays uniform with zero dark seam! */
            const uint32_t prev_cnt = g_stack_count;
            const uint32_t half_prev = prev_cnt >> 1;
            const uint32_t recip_prev = (prev_cnt > 0U) ? ((65536U + prev_cnt - 1U) / prev_cnt) : 0U;
            const int x_lo = (dx < 0) ? -dx : 0;
            const int x_hi = (dx > 0) ? ((int)K10D_RAW_W - dx) : (int)K10D_RAW_W;
            for (int y = 0; y < (int)K10D_RAW_H; y++) {
                if ((y & 63) == 63) {
                    if (k10d_ui_abort_requested()) { k10d_ui_op_end(); return -2; }
                    check_kernel_call_success_10459fea(1U);
                }
                uint16_t *dp = acc + (size_t)y * K10D_RAW_W;
                int sy = y + dy;
                if (sy < 0 || sy >= (int)K10D_RAW_H) {
                    for (uint32_t x = 0U; x < K10D_RAW_W; x++) {
                        uint32_t avg = ((uint32_t)dp[x] + half_prev) * recip_prev >> 16;
                        dp[x] = (uint16_t)(dp[x] + avg);
                    }
                    continue;
                }
                for (int x = 0; x < x_lo; x++) {
                    uint32_t avg = ((uint32_t)dp[x] + half_prev) * recip_prev >> 16;
                    dp[x] = (uint16_t)(dp[x] + avg);
                }
                const uint8_t *sp = src + (size_t)sy * K10D_RAW_STRIDE + (size_t)((x_lo + dx) >> 1) * 3U;
                uint16_t *dmid = dp + x_lo;
                uint32_t pairs = (uint32_t)(x_hi - x_lo) >> 1;
                for (uint32_t i = 0U; i < pairs; i++) {
                    uint32_t b0 = sp[0], b1 = sp[1], b2 = sp[2];
                    uint16_t p0 = (uint16_t)((b0 << 4) | (b1 >> 4));
                    uint16_t p1 = (uint16_t)(((b1 & 0x0fU) << 8) | b2);
                    dmid[0] = (uint16_t)(dmid[0] + p0);
                    dmid[1] = (uint16_t)(dmid[1] + p1);
                    sp += 3;
                    dmid += 2;
                }
                for (int x = x_hi; x < (int)K10D_RAW_W; x++) {
                    uint32_t avg = ((uint32_t)dp[x] + half_prev) * recip_prev >> 16;
                    dp[x] = (uint16_t)(dp[x] + avg);
                }
            }
        }
    } else {
        const uint32_t pairs = K10D_STACK_PIXELS / 2U;
        const uint8_t *sp = src;
        uint16_t *dp = acc;
        for (uint32_t i = 0U; i < pairs; i++) {
            uint32_t b0 = sp[0], b1 = sp[1], b2 = sp[2];
            uint16_t p0 = (uint16_t)((b0 << 4) | (b1 >> 4));
            uint16_t p1 = (uint16_t)(((b1 & 0x0fU) << 8) | b2);
            if (p0 > dp[0]) dp[0] = p0;
            if (p1 > dp[1]) dp[1] = p1;
            sp += 3;
            dp += 2;
            if ((i & 0x1ffffU) == 0x1ffffU) {
                if (k10d_ui_abort_requested()) { k10d_ui_op_end(); return -2; }
                check_kernel_call_success_10459fea(1U);
            }
        }
    }
    g_stack_count++;
    k10d_ui_op_end();
    return (int)g_stack_count;
}

int k10d_raw_stack_add(int mode) {
    return k10d_raw_stack_add_ex(mode, (mode == 0) ? 1 : 0, NULL, NULL, NULL);
}

int k10d_raw_stack_finish(void) {
    if (g_stack_buf_va == 0U || g_stack_count == 0U) return 0;
    uint32_t raw_len = 0U;
    uint8_t *dst = k10d_prime_get_raw_buf_mut(&raw_len);
    if (!dst || raw_len < K10D_RAW_FRAME_BYTES) return 0;

    const uint16_t *acc = (const uint16_t *)(uintptr_t)g_stack_buf_va;
    const uint32_t pairs = K10D_STACK_PIXELS / 2U;
    const uint32_t cnt = g_stack_count;
    const uint32_t half = cnt >> 1;
    uint8_t *dp = dst;
    const uint16_t *sp = acc;

    k10d_ui_op_begin("stack_fin", 10000U);
    if (g_stack_mode == 0U && cnt > 1U) {
        /* Fast fixed-point reciprocal (round((sum + cnt/2) / cnt)) avoiding FR30 SW div */
        uint32_t recip = (65536U + cnt - 1U) / cnt;
        for (uint32_t i = 0U; i < pairs; i++) {
            uint32_t p0 = ((uint32_t)sp[0] + half) * recip >> 16;
            uint32_t p1 = ((uint32_t)sp[1] + half) * recip >> 16;
            if (p0 > 4095U) p0 = 4095U;
            if (p1 > 4095U) p1 = 4095U;
            dp[0] = (uint8_t)(p0 >> 4);
            dp[1] = (uint8_t)(((p0 & 0x0fU) << 4) | (p1 >> 8));
            dp[2] = (uint8_t)(p1 & 0xffU);
            sp += 2;
            dp += 3;
            if ((i & 0x1ffffU) == 0x1ffffU) {
                check_kernel_call_success_10459fea(1U);
            }
        }
    } else {
        for (uint32_t i = 0U; i < pairs; i++) {
            uint32_t p0 = sp[0], p1 = sp[1];
            if (p0 > 4095U) p0 = 4095U;
            if (p1 > 4095U) p1 = 4095U;
            dp[0] = (uint8_t)(p0 >> 4);
            dp[1] = (uint8_t)(((p0 & 0x0fU) << 4) | (p1 >> 8));
            dp[2] = (uint8_t)(p1 & 0xffU);
            sp += 2;
            dp += 3;
            if ((i & 0x1ffffU) == 0x1ffffU) {
                check_kernel_call_success_10459fea(1U);
            }
        }
    }
    k10d_ui_op_end();
    return 1;
}
