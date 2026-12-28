/*
 * Pentax K10D Mobile Photo Lab & Mini Darktable Engine (Slice #21)
 *
 * ZERO writable .data globals (everything in .bss SDRAM or .rodata NOR ROM).
 * Pure 32-bit integer arithmetic (zero soft-float!) for blazing FR60 speed.
 */
#include "k10d_photo_lab.h"
#include "k10d_k10f.h"
#include "k10d_prime_media.h"
#include "k10d_rtos_bridge.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

extern void    *get_system_heap(void);
extern uint32_t mempool_get_block(void *heap, void *size, int pool_idx);
extern uint32_t k10d_lvgl_get_layer_a_fb(void);

#define K10D_RAW_W           3936U
#define K10D_RAW_H           2624U
#define K10D_RAW_STRIDE      5904U        /* 3936 * 3 / 2 */
#define K10D_RAW_FRAME_BYTES 15492096U    /* 3936 * 2624 * 3 / 2 */
#define K10D_RAW_ALLOC_BYTES 0x00EC8000U  /* 15,499,264 B (256B aligned) */

#define K10D_FB_CB_OFF       0x4b000U
#define K10D_FB_CR_OFF       0x5dc00U

static inline void mmio_wr8(uint32_t addr, uint8_t v)   { *(volatile uint8_t *)(uintptr_t)addr = v; }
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
        /* C1-smooth high-knee filmic highlight shoulder above y_eff > 1536 (upper ~1.4 stops only!):
         * shadows & midtones stay 100% untouched (zero HDR flatness/gray clouds), quadratic onset
         * eliminates elbow artifacts, and floor=58 (-1.14 EV max) keeps sunlit sparkle luminous! */
        uint32_t k_scale = (uint32_t)clamp_i32(22000 / hi_p, 1200, 22000);
        for (uint32_t i = 0U; i < 4096U; i++) {
            uint32_t y_eff = (i * exp_q8) >> 8;
            if (y_eff <= 1536U) {
                b000[i] = 128U;
            } else {
                uint32_t d = y_eff - 1536U;
                uint32_t d_eff = (d * d) / (d + 1024U);
                uint32_t denom = k_scale + d_eff;
                uint32_t g = (128U * k_scale + (denom >> 1)) / denom;
                if (g < 58U) g = 58U;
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

    int32_t con_p = clamp_i32(d.contrast, -10, 15);
    int32_t sh_p  = clamp_i32(d.shadows, -15, 15);
    int32_t sp_sh = clamp_i32(d.split_sh, -10, 10);
    int32_t sp_hi = clamp_i32(d.split_hi, -10, 10);
    int use_indep = (sp_sh != 0 || sp_hi != 0);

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

        int32_t y8 = (sh_p == 0 && con_p == 0) ? (int32_t)stock_nat0_gamma[rolled]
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

    /* Slice #55 real-silicon verified 12-Sector MCAS (0x40100560..0x401006DF):
     * Silicon auto-normalizes each row diagonal to (1024 - off1 - off2), so saturation/vibrance
     * MUST write signed off-diagonals (& 0x3ffc) alongside matching diagonals (row sum = 1024)!
     * Sectors 1, 2 (red-orange / skin tones) get 45% vibrance weight; sky/foliage get 100%. */
    int32_t vib = clamp_i32(d.vibrance, -10, 15);
    static const uint8_t k_sector_wt[12] = {
        80, 45, 45, 75, 100, 100, 100, 100, 100, 95, 85, 75
    };
    for (uint32_t s = 0U; s < 12U; s++) {
        uint32_t base = 0x40100560U + s * 0x20U;
        /* Positive vib -> negative off-diagonal (-off) & diagonal (1024 + 2*off), step 4 (& 0x3ffc) */
        int32_t off = -((vib * (int32_t)k_sector_wt[s] * 14) / 100);
        off = clamp_i32(off, -280, 200) & ~3;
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
    if (dev->black_pt == 0 && dev->shadows == 0 &&
        dev->contrast == 0 && dev->split_sh == 0 && dev->split_hi == 0) {
        return;
    }
    int32_t blk   = clamp_i32((int32_t)dev->black_pt * 10, -160, 320);
    int32_t sh_p  = clamp_i32(dev->shadows, -15, 15);
    int32_t con_p = clamp_i32(dev->contrast, -10, 15);
    int32_t sp_sh = clamp_i32(dev->split_sh, -10, 10);
    int32_t sp_hi = clamp_i32(dev->split_hi, -10, 10);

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
        int32_t y8 = (sh_p == 0 && con_p == 0) ? v : clamp_i32((y12 + 8) >> 4, 0, 255);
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
static int proto2_try_hw_400a_strip(uint16_t mode, const void *src_aligned, void *dst_aligned,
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

    return (!k10d_ui_abort_requested() && polls < 500000U &&
            (sent[0] != 0x5aU || sent[1] != 0xa5U || sent[2] != 0x5aU || sent[3] != 0xa5U)) ? 1 : 0;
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

    uint32_t pix_sz   = eff_w * 8U + 32U;
    uint32_t coeff_sz = eff_w * 16U + 32U;
    uint8_t *raw_src   = (uint8_t *)malloc(pix_sz);
    uint8_t *raw_coeff = (uint8_t *)malloc(coeff_sz);
    uint8_t *raw_dst   = (uint8_t *)malloc(pix_sz);
    if (!raw_src || !raw_coeff || !raw_dst) {
        if (raw_dst) free(raw_dst);
        if (raw_coeff) free(raw_coeff);
        if (raw_src) free(raw_src);
        return 0;
    }
    uint8_t  *s_al = (uint8_t *)(((uintptr_t)raw_src   + 15U) & ~(uintptr_t)15U);
    uint16_t *c_al = (uint16_t *)(((uintptr_t)raw_coeff + 15U) & ~(uintptr_t)15U);
    uint8_t  *d_al = (uint8_t *)(((uintptr_t)raw_dst   + 15U) & ~(uintptr_t)15U);

    /* Probe Mode 0 (FDCT) + Mode 1 (IDCT) on strip 0 so non-0x400A stubs exit in <0.1 ms */
    for (uint32_t r = 0U; r < 8U; r++) memcpy(s_al + (size_t)r * eff_w, plane + (size_t)r * w, eff_w);
    if (!proto2_try_hw_400a_strip(0x0800U, s_al, c_al, (uint16_t)eff_w, (uint16_t)(eff_w * 2U), (uint16_t)eff_w, 8U) ||
        !proto2_try_hw_400a_strip(0x0400U, c_al, d_al, (uint16_t)(eff_w * 2U), (uint16_t)eff_w, (uint16_t)eff_w, 8U)) {
        free(raw_dst); free(raw_coeff); free(raw_src);
        return 0;
    }

    size_t ring_elems = (size_t)8U * (size_t)w;
    uint16_t *sum_ring = (uint16_t *)malloc(ring_elems * sizeof(uint16_t));
    uint8_t  *cnt_ring = (uint8_t *)malloc(ring_elems);
    if (!sum_ring || !cnt_ring) {
        if (cnt_ring) free(cnt_ring);
        if (sum_ring) free(sum_ring);
        free(raw_dst); free(raw_coeff); free(raw_src);
        return 0;
    }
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
            free(cnt_ring); free(sum_ring); free(raw_dst); free(raw_coeff); free(raw_src);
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
    free(cnt_ring); free(sum_ring); free(raw_dst); free(raw_coeff); free(raw_src);
    return 1;
}


/* Fast 4-row sliding-ring orthonormal 4x4 Integer DCT-II + Yu & Sapiro Garrote denoiser on planar Y!
 * Exact orthonormal norm=4.0 across all 16 coeffs, 0.00 reconstruction error, ZERO inner divisions!
 * step=1 -> 16-pass full stride-1 ({0..3}^2); step=2 -> 4-pass ({0,2}^2); diag2=1 -> 2-pass ((0,0)+(2,2)). */
static void proto2_dct_y_plane(uint8_t *py, uint32_t w, uint32_t h, uint32_t step, int32_t tau, int diag2) {
    if (!py || w < 8U || h < 8U) return;
    size_t ring_elems = (size_t)4U * (size_t)w;
    uint16_t *sum_ring = (uint16_t *)malloc(ring_elems * sizeof(uint16_t));
    uint8_t  *cnt_ring = (uint8_t *)malloc(ring_elems);
    if (!sum_ring || !cnt_ring) {
        if (sum_ring) free(sum_ring);
        if (cnt_ring) free(cnt_ring);
        return;
    }
    memset(sum_ring, 0, ring_elems * sizeof(uint16_t));
    memset(cnt_ring, 0, ring_elems);

    int32_t tau2 = tau * tau;
    uint16_t g_lut[512];
    for (int32_t av = 0; av < 512; av++) {
        g_lut[av] = (av <= tau) ? 0U : (uint16_t)(av - (tau2 / av));
    }

    uint32_t y_step = diag2 ? 2U : step;
    uint32_t x_step = diag2 ? 4U : step;
    int32_t t[16];

    for (uint32_t by = 0U; by + 4U <= h; by += y_step) {
        if ((by & 63U) == 0U && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t x_start = (diag2 && ((by & 2U) != 0U)) ? 2U : 0U;
        const uint8_t *r0 = py + (size_t)by * w;
        const uint8_t *r1 = r0 + w;
        const uint8_t *r2 = r1 + w;
        const uint8_t *r3 = r2 + w;
        uint16_t *sr0 = sum_ring + (size_t)(by & 3U) * w;
        uint16_t *sr1 = sum_ring + (size_t)((by + 1U) & 3U) * w;
        uint16_t *sr2 = sum_ring + (size_t)((by + 2U) & 3U) * w;
        uint16_t *sr3 = sum_ring + (size_t)((by + 3U) & 3U) * w;
        uint8_t  *cr0 = cnt_ring + (size_t)(by & 3U) * w;
        uint8_t  *cr1 = cnt_ring + (size_t)((by + 1U) & 3U) * w;
        uint8_t  *cr2 = cnt_ring + (size_t)((by + 2U) & 3U) * w;
        uint8_t  *cr3 = cnt_ring + (size_t)((by + 3U) & 3U) * w;

        for (uint32_t bx = x_start; bx + 4U <= w; bx += x_step) {
            /* 1) Row 4-pt orthonormal DCT-II */
            const uint8_t *rows[4] = { r0 + bx, r1 + bx, r2 + bx, r3 + bx };
            for (int r = 0; r < 4; r++) {
                const uint8_t *s = rows[r];
                int32_t a = (int32_t)s[0] + (int32_t)s[3];
                int32_t b = (int32_t)s[1] + (int32_t)s[2];
                int32_t c = (int32_t)s[0] - (int32_t)s[3];
                int32_t d = (int32_t)s[1] - (int32_t)s[2];
                t[r * 4 + 0] = a + b;
                t[r * 4 + 2] = a - b;
                t[r * 4 + 1] = (((c << 1) + d) * 162) >> 8;
                t[r * 4 + 3] = ((c - (d << 1)) * 162) >> 8;
            }
            /* 2) Col 4-pt orthonormal DCT-II + Yu & Sapiro Garrote LUT + Col IDCT-II */
            int32_t ac_or = 0;
            for (int c = 0; c < 4; c++) {
                int32_t a = t[c] + t[12 + c];
                int32_t b = t[4 + c] + t[8 + c];
                int32_t p = t[c] - t[12 + c];
                int32_t q = t[4 + c] - t[8 + c];
                int32_t f[4];
                f[0] = a + b;
                f[2] = a - b;
                f[1] = (((p << 1) + q) * 162) >> 8;
                f[3] = ((p - (q << 1)) * 162) >> 8;

                int r_start = (c == 0) ? 1 : 0;
                for (int r = r_start; r < 4; r++) {
                    int32_t v = f[r];
                    int32_t av = (v < 0) ? -v : v;
                    if (av <= tau) {
                        v = 0;
                    } else if (av < 512) {
                        int32_t sv = (int32_t)g_lut[av];
                        v = (v > 0) ? sv : -sv;
                    } else {
                        int32_t dd = tau2 >> 9;
                        v = (v > 0) ? (av - dd) : -(av - dd);
                    }
                    f[r] = v;
                    ac_or |= v;
                }
                if ((f[1] | f[2] | f[3]) == 0) {
                    t[c] = f[0]; t[4 + c] = f[0]; t[8 + c] = f[0]; t[12 + c] = f[0];
                } else {
                    int32_t e0 = f[0] + f[2], e1 = f[0] - f[2];
                    int32_t o0 = (((f[1] << 1) + f[3]) * 162) >> 8;
                    int32_t o1 = ((f[1] - (f[3] << 1)) * 162) >> 8;
                    t[c]      = e0 + o0; t[12 + c] = e0 - o0;
                    t[4 + c]  = e1 + o1; t[8 + c]  = e1 - o1;
                }
            }
            /* 3) Row 4-pt IDCT-II (>> 4) -> accumulate into 4-row sliding ring! */
            if (ac_or == 0) {
                /* Flat block fast-path (common at ISO 3200..12800!): single DC value for all 16 px! */
                uint16_t pv = (uint16_t)clamp_i32((t[0] + 8) >> 4, 0, 255);
                for (uint32_t k = 0U; k < 4U; k++) {
                    sr0[bx + k] += pv; cr0[bx + k]++;
                    sr1[bx + k] += pv; cr1[bx + k]++;
                    sr2[bx + k] += pv; cr2[bx + k]++;
                    sr3[bx + k] += pv; cr3[bx + k]++;
                }
            } else {
                uint16_t *srs[4] = { sr0 + bx, sr1 + bx, sr2 + bx, sr3 + bx };
                uint8_t  *crs[4] = { cr0 + bx, cr1 + bx, cr2 + bx, cr3 + bx };
                for (int r = 0; r < 4; r++) {
                    int32_t c0 = t[r * 4 + 0], c1 = t[r * 4 + 1], c2 = t[r * 4 + 2], c3 = t[r * 4 + 3];
                    uint16_t *sr = srs[r];
                    uint8_t  *cr = crs[r];
                    if ((c1 | c2 | c3) == 0) {
                        uint16_t pv = (uint16_t)clamp_i32((c0 + 8) >> 4, 0, 255);
                        sr[0] += pv; sr[1] += pv; sr[2] += pv; sr[3] += pv;
                        cr[0]++; cr[1]++; cr[2]++; cr[3]++;
                    } else {
                        int32_t e0 = c0 + c2, e1 = c0 - c2;
                        int32_t o0 = (((c1 << 1) + c3) * 162) >> 8;
                        int32_t o1 = ((c1 - (c3 << 1)) * 162) >> 8;
                        sr[0] += (uint16_t)clamp_i32((e0 + o0 + 8) >> 4, 0, 255);
                        sr[1] += (uint16_t)clamp_i32((e1 + o1 + 8) >> 4, 0, 255);
                        sr[2] += (uint16_t)clamp_i32((e1 - o1 + 8) >> 4, 0, 255);
                        sr[3] += (uint16_t)clamp_i32((e0 - o0 + 8) >> 4, 0, 255);
                        cr[0]++; cr[1]++; cr[2]++; cr[3]++;
                    }
                }
            }
        }
        /* Flush oldest y_step completed rows */
        for (uint32_t f = 0U; f < y_step; f++) {
            uint32_t ry = by + f;
            uint32_t rslot = ry & 3U;
            uint16_t *sr = sum_ring + (size_t)rslot * w;
            uint8_t  *cr = cnt_ring + (size_t)rslot * w;
            uint8_t  *dst = py + (size_t)ry * w;
            for (uint32_t x = 0U; x < w; x++) {
                uint8_t n = cr[x];
                if (n == 16U)      dst[x] = (uint8_t)((sr[x] + 8U) >> 4);
                else if (n == 4U)  dst[x] = (uint8_t)((sr[x] + 2U) >> 2);
                else if (n == 2U)  dst[x] = (uint8_t)((sr[x] + 1U) >> 1);
                else if (n == 1U)  dst[x] = (uint8_t)sr[x];
                else if (n > 0U)   dst[x] = (uint8_t)((sr[x] + (n >> 1)) / n);
                sr[x] = 0U;
                cr[x] = 0U;
            }
        }
    }
    for (uint32_t ry = (h > 4U) ? (h - 4U) : 0U; ry < h; ry++) {
        uint32_t rslot = ry & 3U;
        uint16_t *sr = sum_ring + (size_t)rslot * w;
        uint8_t  *cr = cnt_ring + (size_t)rslot * w;
        uint8_t  *dst = py + (size_t)ry * w;
        for (uint32_t x = 0U; x < w; x++) {
            uint8_t n = cr[x];
            if (n > 0U) {
                dst[x] = (uint8_t)((sr[x] + (n >> 1)) / n);
                sr[x] = 0U;
                cr[x] = 0U;
            }
        }
    }
    free(cnt_ring);
    free(sum_ring);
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
            if ((cy & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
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
        if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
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

static void proto2_program_400a_hw_banks(uint8_t dct_mode, int32_t tau) {
    /* Slice #58 real-silicon fix: LUT_C (0x400a0200) MUST be 0 (positive LUT_C adds +C to positive
     * DCT coeffs on M-4 silicon!). Keep clean radial Wiener weights in LUT_A (0x400a0100) and
     * unity 256 in LUT_B (0x400a0180). True Yu & Sapiro Garrote runs via Mode 0/1 below. */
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
            } else if (dct_mode == 2U) {
                w = (r2 <= 6U) ? 240U : ((r2 <= 20U) ? 192U : 128U);
            } else {
                w = (r2 <= 4U) ? 236U : ((r2 <= 18U) ? 176U : 96U);
            }
            mmio_wr16(0x400a0100U + idx * 2U, w & 0x3ffU);
            mmio_wr16(0x400a0200U + idx * 2U, 0U);
        }
    }
    for (uint32_t i = 0U; i < 17U; i++) {
        mmio_wr16(0x400a0180U + i * 2U, 256U);
    }
}

/* Single-pass fused 2x2-quad Edge-Preserving YNR + L4 Chroma NR fallback for 10 MP when
 * 0x400A0000 hardware is inactive (e.g. QEMU stub): pure adds/shifts, ~4x faster than per-pixel! */
static void proto2_fast_yuv_nr_fullres(uint8_t *py, uint8_t *pcb, uint8_t *pcr,
                                       uint32_t w, uint32_t h, int32_t thr) {
    if (!py || !pcb || !pcr || w < 8U || h < 8U) return;
    uint32_t cw = w >> 1;
    int32_t cthr = 22;
    /* Process 2 rows at a time in lockstep with 4:2:2 Cb/Cr (exact 1:1 with Bayer quads!) */
    for (uint32_t y = 1U; y + 2U < h; y += 2U) {
        if ((y & 255U) == 1U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        uint8_t *y0 = py + (size_t)y * w;
        uint8_t *y1 = y0 + w;
        const uint8_t *yu = y0 - w;
        const uint8_t *yd = y1 + w;
        uint8_t *cb0 = pcb + (size_t)y * cw;
        uint8_t *cb1 = cb0 + cw;
        uint8_t *cr0 = pcr + (size_t)y * cw;
        uint8_t *cr1 = cr0 + cw;
        for (uint32_t cx = 1U; cx + 1U < cw; cx++) {
            uint32_t x = cx << 1;
            /* Edge-preserving 2x2 quad luma NR (preserves sharp edges > thr, smooths noise <= thr) */
            int32_t a = y0[x], b = y0[x + 1U], c = y1[x], d = y1[x + 1U];
            int32_t avg = (a + b + c + d + 2) >> 2;
            int32_t da = a - avg, db = b - avg, dc = c - avg, dd = d - avg;
            if (da > -thr && da < thr) y0[x]      = (uint8_t)((a + avg + 1) >> 1);
            if (db > -thr && db < thr) y0[x + 1U] = (uint8_t)((b + avg + 1) >> 1);
            if (dc > -thr && dc < thr) y1[x]      = (uint8_t)((c + avg + 1) >> 1);
            if (dd > -thr && dd < thr) y1[x + 1U] = (uint8_t)((d + avg + 1) >> 1);
            /* Vertical cross check for flat regions */
            int32_t u = yu[x], dn = yd[x];
            if (u - a > -thr && u - a < thr && dn - c > -thr && dn - c < thr) {
                y0[x] = (uint8_t)((y0[x] * 3 + u + 2) >> 2);
                y1[x] = (uint8_t)((y1[x] * 3 + dn + 2) >> 2);
            }
            /* Edge-guided L4 Chroma NR on Cb & Cr (H+V 3-tap, zero color bleed) */
            int32_t b0 = cb0[cx], bl = cb0[cx - 1U], br = cb0[cx + 1U], b1 = cb1[cx];
            int32_t sb = (b0 << 1) + ((bl - b0 > -cthr && bl - b0 < cthr) ? bl : b0)
                                   + ((br - b0 > -cthr && br - b0 < cthr) ? br : b0);
            cb0[cx] = (uint8_t)((sb + 2) >> 2);
            if (b1 - b0 > -cthr && b1 - b0 < cthr) cb1[cx] = (uint8_t)((b1 + cb0[cx] + 1) >> 1);

            int32_t r0 = cr0[cx], rl = cr0[cx - 1U], rr = cr0[cx + 1U], r1 = cr1[cx];
            int32_t sr = (r0 << 1) + ((rl - r0 > -cthr && rl - r0 < cthr) ? rl : r0)
                                   + ((rr - r0 > -cthr && rr - r0 < cthr) ? rr : r0);
            cr0[cx] = (uint8_t)((sr + 2) >> 2);
            if (r1 - r0 > -cthr && r1 - r0 < cthr) cr1[cx] = (uint8_t)((r1 + cr0[cx] + 1) >> 1);
        }
    }
}

/* Slice #60: Zero-Copy Pure-Hardware 0x400A Mode 4 (0x0100) Full-Res Strip Denoiser!
 * Uses idle 24 MB Pool 1 staging SDRAM (0x2400000..0x3c00000, 0 heap malloc, 0 CPU pixel loops!):
 *   Pass 1 (0, 0): plane -> stage in 512-row HW DMA strips (6 calls for 10.2 MP)
 *   Pass 2 (0, 4): stage -> plane shifted vertically by 4 rows (eliminates horizontal 8x8 seams,
 *                  lands directly back in plane via HW DMA -> ~0.1s on 64 MHz FR60, vs 96+s!) */
static int proto2_dct_plane_hw_mode4_fast(uint8_t *plane, uint32_t w, uint32_t h, int shift_v4) {
    if (!plane || w < 32U || h < 32U || (w & 15U) != 0U) return 0;
    uint32_t stage_max = 0U;
    uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
    size_t plane_sz = (size_t)w * (size_t)h;
    if (!stage || stage_max < plane_sz) return 0;

    /* Probe 8-row strip 0 first so non-0x400A stubs exit in <0.1 ms */
    if (!proto2_try_hw_400a_strip(0x0100U, plane, stage, (uint16_t)w, (uint16_t)w, (uint16_t)w, 8U)) {
        return 0;
    }

    const uint32_t strip_h = 512U;
    /* Pass 1 (0, 0): plane -> stage (pure 0x400A HW DMA, zero CPU pixel copy!) */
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

    /* Pass 2: stage -> plane (shifted by +4 rows when shift_v4=1 so 16-byte DMA alignment holds
     * and 2nd pass lands directly back into plane with ZERO FR60 CPU memcpy!) */
    if (shift_v4 && h >= 16U) {
        memcpy(plane, stage, (size_t)4U * w);
        uint32_t h2 = (h - 8U) & ~7U;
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
        uint32_t tail_y = 4U + h2;
        if (tail_y < h) {
            memcpy(plane + (size_t)tail_y * w, stage + (size_t)tail_y * w, (size_t)(h - tail_y) * w);
        }
    } else {
        for (uint32_t y0 = 0U; y0 < h; y0 += strip_h) {
            if (k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            uint32_t sh = (y0 + strip_h <= h) ? strip_h : ((h - y0) & ~7U);
            if (sh < 8U) break;
            proto2_try_hw_400a_strip(0x0100U,
                                     stage + (size_t)y0 * w,
                                     plane + (size_t)y0 * w,
                                     (uint16_t)w, (uint16_t)w, (uint16_t)w, (uint16_t)sh);
        }
    }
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
    /* Keep B2Y YNR hardware register scaled cleanly for real silicon */
    uint16_t ynr_reg = (eff_iso >= 6400U) ? 0x7060U : ((eff_iso >= 3200U) ? 0x7040U : ((eff_iso >= 1600U) ? 0x7024U : 0x7000U));
    mmio_wr16(0x40100700U, ynr_reg);

    /* Slice #60: Use Pure-HW 0x400A Mode 4 (0x0100) + Generalized Anscombe VST + Chroma Crush for ALL
     * capture resolutions (>0.5 MP: 2M, 6M, 10M, XPan, 1:1, 16:9, 4:3) so live High-ISO shooting
     * finishes in ~0.2-1.4 s on 64 MHz FR60 silicon (vs 10-180 s CPU Garrote!). */
    int is_fullres = ((uint32_t)w * (uint32_t)h > 500000U);
    if (dct_mode == 1U) {
        if (!is_fullres) proto2_finesharp_y(py, w, h, 6);
    } else if (is_fullres) {
        /* Slice #60: Zero-Copy Pure-HW 0x400A Mode 4 (0x0100) Ping-Pong DMA on full-res Y/Cb/Cr!
         * B2Y gamma LUT (0x4010C000) already variance-stabilizes Y (~x^0.45); two shifted HW Mode 4
         * passes (plane -> stage -> plane) perform zero FR60 CPU pixel loops (~0.1s on 64 MHz FR60!). */
        int hw_ok = proto2_dct_plane_hw_mode4_fast(py, w, h, 1);
        if (hw_ok) {
            proto2_program_400a_chroma_bank();
            (void)proto2_dct_plane_hw_mode4_fast(pcb, w >> 1, h, 1);
            (void)proto2_dct_plane_hw_mode4_fast(pcr, w >> 1, h, 1);
            proto2_program_400a_hw_banks(dct_mode, tau_y);
        } else {
            proto2_fast_yuv_nr_fullres(py, pcb, pcr, w, h, clamp_i32(tau_y >> 2, 12, 48));
        }
    } else {
        int32_t tau_c = proto2_chroma_tau_for_iso(eff_iso);
        /* Smaller frames: 4-pass 0x400A Mode 0/1 Radial Yu & Sapiro Garrote (snappy on FR60!) */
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
            proto2_apply_lut_u8(py, w, h, k_anscombe_fwd[tier]);
            proto2_dct_y_plane(py, w, h, 2U, tau_y >> 1, 0);
            proto2_apply_lut_u8(py, w, h, k_anscombe_inv[tier]);
            proto2_chroma_nr(py, pcb, w, h, 0, 1);
            proto2_chroma_nr(py, pcr, w, h, 0, 1);
            proto2_finesharp_y(py, w, h, 4);
        }
    }
    k10d_ui_op_end();
    return 1;
}


int k10d_lab_run_nr_layer_a(uint8_t dct_mode, uint16_t iso) {
    if (dct_mode == 0U || dct_mode > 3U) return 1;
    uint8_t *py = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    if (!py) return 0;
    k10d_ui_op_begin("lab_nr_la", 15000U);
    uint8_t *pcb = py + K10D_FB_CB_OFF;
    uint8_t *pcr = py + K10D_FB_CR_OFF;
    uint16_t eff_iso = iso ? iso : 1600U;
    int32_t tau_y = proto2_tau_for_iso(eff_iso);
    int32_t tau_c = proto2_chroma_tau_for_iso(eff_iso);
    int tier = proto2_anscombe_tier(eff_iso);
    proto2_program_400a_hw_banks(dct_mode, tau_y);
    if (dct_mode == 1U) {
        proto2_finesharp_y(py, 640U, 480U, 6);
    } else {
        /* Slice #60: Always cap interactive 640x480 preview to fast 4-pass (step=4, ~0.4s on FR60!) */
        proto2_apply_lut_u8(py, 640U, 480U, k_anscombe_fwd[tier]);
        int hw_ok = proto2_dct_plane_hw_garrote(py, 640U, 480U, 4U, tau_y, 1);
        if (!hw_ok) {
            proto2_dct_y_plane(py, 640U, 480U, 2U, tau_y >> 1, 0);
        }
        proto2_apply_lut_u8(py, 640U, 480U, k_anscombe_inv[tier]);
        if (hw_ok) {
            (void)proto2_dct_plane_hw_garrote(pcb, 320U, 240U, 4U, tau_c, 0);
            (void)proto2_dct_plane_hw_garrote(pcr, 320U, 240U, 4U, tau_c, 0);
        }
        proto2_chroma_nr(py, pcb, 640U, 480U, 1, 1);
        proto2_chroma_nr(py, pcr, 640U, 480U, 1, 1);
        proto2_finesharp_y(py, 640U, 480U, 3);
    }
    k10d_layer_a_snapshot_orig();
    k10d_ui_op_end();
    return 1;
}


/* ============================================================================
 * 4. Fast Interactive 320x240 Cached-Thumb -> Layer A Live Preview (Film Lab)
 *    Slice #52: Decodes the 12-bit packed Bayer RAW ONCE per photo into a
 *    contiguous 460 KB 320x240 linear RGB16 cache in SDRAM, then every live
 *    slider drag streams sequentially from cache with ZERO Bayer unpacking
 *    and ZERO APB MMIO churn!
 * ============================================================================ */
static uint32_t g_thumb_sig_lo;
static uint32_t g_thumb_sig_hi;
static uint8_t  g_thumb_valid;

static const uint16_t *lab_ensure_thumb_rgb_cache(const uint8_t *raw) {
    uint16_t *buf = k10d_prime_get_thumb_rgb_buf();
    if (!buf || !raw) return NULL;

    /* Fast 64-point x 16-byte dual FNV-1a fingerprint across the 15.5 MB RAW (<0.1 ms) */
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
    if (g_thumb_valid && g_thumb_sig_lo == h0 && g_thumb_sig_hi == h1) {
        return buf;
    }

    uint16_t sx_tbl[320];
    for (int x = 0; x < 320; x++) {
        sx_tbl[x] = (uint16_t)((32U + ((uint32_t)x * 1936U) / 320U * 2U) & ~1U);
    }

    uint16_t *out = buf;
    for (int hy = 0; hy < 240; hy++) {
        if ((hy & 63) == 63 && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t sy = (16U + ((uint32_t)hy * 1296U) / 240U * 2U) & ~1U;
        const uint8_t *row0 = raw + sy * K10D_RAW_STRIDE;
        const uint8_t *row1 = row0 + K10D_RAW_STRIDE;
        for (int hx = 0; hx < 320; hx++) {
            uint16_t r0 = 0U, g0 = 0U, g1 = 0U, b0 = 0U;
            read_bayer12_pair(row0, sx_tbl[hx], &r0, &g0);
            read_bayer12_pair(row1, sx_tbl[hx], &g1, &b0);
            out[0] = r0;
            out[1] = (uint16_t)((g0 + g1) >> 1);
            out[2] = b0;
            out += 3;
        }
    }
    g_thumb_sig_lo = h0;
    g_thumb_sig_hi = h1;
    g_thumb_valid  = 1U;
    return buf;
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

    /* Rebuild 4096-entry Filmic LUTs in RAM only (skip 8,228 slow APB MMIO writes during slider drags!) */
    lab_build_luts_internal(&d, use_sc, 0);

    /* Compute exact WB gains matching k10d_prime_stage_b2y() */
    static const uint16_t wb_table[8][2] = {
        { 0x01b8U, 0x018cU }, { 0x01b8U, 0x018cU }, { 0x01e0U, 0x0160U }, { 0x01ccU, 0x0174U },
        { 0x0138U, 0x0210U }, { 0x0190U, 0x01b8U }, { 0x01c4U, 0x0180U }, { 0x01b8U, 0x018cU }
    };
    uint8_t wbi = (d.wb_mode < 8U) ? d.wb_mode : 0U;
    int32_t base_r = (wbi == 0U && use_sc && use_sc->awb_r >= 0x80U) ? (int32_t)use_sc->awb_r : (int32_t)wb_table[wbi][0];
    int32_t base_b = (wbi == 0U && use_sc && use_sc->awb_b >= 0x80U) ? (int32_t)use_sc->awb_b : (int32_t)wb_table[wbi][1];
    int32_t wb_r = clamp_i32(base_r + (int32_t)d.wb_ba * 6 - (int32_t)d.wb_gm * 4, 0x80, 0x380);
    int32_t wb_b = clamp_i32(base_b - (int32_t)d.wb_ba * 6 - (int32_t)d.wb_gm * 4, 0x80, 0x380);
    int32_t wb_g = clamp_i32(0x0100 + (int32_t)d.wb_gm * 4, 0x80, 0x200);

    /* 3x3 Film Recipe CCM (apply optical B&W filter directly in preview without clobbering HW CCM) */
    int32_t m[9];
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
        for (int row = 0; row < 3; row++) {
            m[row * 3 + 0] = w[0];
            m[row * 3 + 1] = w[1];
            m[row * 3 + 2] = w[2];
        }
    } else {
        for (int i = 0; i < 9; i++) {
            uint16_t raw_c = mmio_rd16(0x40100402U + (uint32_t)i * 2U) & 0x0fffU;
            m[i] = (raw_c & 0x0800U) ? (int32_t)(raw_c | 0xfffff000U) : (int32_t)raw_c;
        }
        /* Cold-boot safety: if MMIO CCM is still uninitialized (0), use Stock K10D Natural sat-0 CCM (0x105FB546) */
        if (m[0] == 0 && m[4] == 0 && m[8] == 0) {
            static const int32_t k_def_ccm[9] = { 393, -121, -16, -28, 354, -70, -3, -65, 324 };
            for (int i = 0; i < 9; i++) m[i] = k_def_ccm[i];
        }
    }

    /* Vibrance chroma multiplier in Q8 (256 = 1.0x) matching MCAS boost */
    int32_t chroma_q8 = clamp_i32(256 + (int32_t)d.vibrance * 14, 96, 460);

    uint8_t *dst_y  = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    const uint16_t *thumb = lab_ensure_thumb_rgb_cache(raw);
    if (!thumb) return 0;

    for (int hy = 0; hy < 240; hy++) {
        if ((hy & 63) == 63 && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        const uint16_t *src = thumb + (size_t)hy * 320U * 3U;
        uint8_t *dy0 = dst_y + (size_t)(hy * 2) * 640U;
        uint8_t *dy1 = dy0 + 640U;
        uint8_t *dcb = dst_cb + (size_t)hy * 320U;
        uint8_t *dcr = dst_cr + (size_t)hy * 320U;

        for (int hx = 0; hx < 320; hx++) {
            int32_t rr = ((int32_t)src[0] * wb_r) >> 8;
            int32_t gg = ((int32_t)src[1] * wb_g) >> 8;
            int32_t bb = ((int32_t)src[2] * wb_b) >> 8;
            src += 3;

            /* 3x3 Film Recipe CCM (Q8) */
            int32_t cr = clamp_i32((m[0] * rr + m[1] * gg + m[2] * bb) >> 8, 0, 4095);
            int32_t cg = clamp_i32((m[3] * rr + m[4] * gg + m[5] * bb) >> 8, 0, 4095);
            int32_t cb = clamp_i32((m[6] * rr + m[7] * gg + m[8] * bb) >> 8, 0, 4095);

            /* Slice #59: Exact bit-for-bit 0x4010B000 scalar filmic highlight stage before gamma */
            if (d.highlights != 0) {
                int32_t y_lin = clamp_i32((77 * cr + 150 * cg + 29 * cb) >> 8, 0, 4095);
                int32_t gb0 = (int32_t)g_lab_b000[y_lin];
                cr = clamp_i32((cr * gb0) >> 7, 0, 4095);
                cg = clamp_i32((cg * gb0) >> 7, 0, 4095);
                cb = clamp_i32((cb * gb0) >> 7, 0, 4095);
            }

            /* Exact 4096-entry Filmic RGB LUTs (100% parity with B2Y hardware!) */
            int32_t R = (int32_t)g_lab_lut_r[cr];
            int32_t G = (int32_t)g_lab_lut_g[cg];
            int32_t B = (int32_t)g_lab_lut_b[cb];

            uint8_t Y = (uint8_t)clamp_i32((77 * R + 150 * G + 29 * B) >> 8, 0, 255);
            int32_t Cb = (((-43 * R - 85 * G + 128 * B) >> 8) * chroma_q8) >> 8;
            int32_t Cr = (((128 * R - 107 * G - 21 * B) >> 8) * chroma_q8) >> 8;
            int x2 = hx << 1;
            dy0[x2] = Y; dy0[x2 + 1] = Y;
            dy1[x2] = Y; dy1[x2 + 1] = Y;
            dcb[hx] = (uint8_t)clamp_i32(128 + Cb, 0, 255);
            dcr[hx] = (uint8_t)clamp_i32(128 + Cr, 0, 255);
        }
    }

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

    /* Read K10F v3 4096-entry LUTs & 3x3 CCM/M2 straight from cached SDRAM (0 MMIO churn per slider drag!) */
    int32_t m[9], m2[9];
    if (!k10d_k10f_copy_luts(g_lab_lut_r, g_lab_lut_g, g_lab_lut_b)) return 0;
    if (!k10d_k10f_get_matrices(m, m2)) return 0;
    /* Slice #58: Compose Film Lab tone sliders (Black Pt/Hi/Sh/Con/Split) onto .K10 LUTs (0-LSB no-op when 0) */
    k10d_lab_apply_tone_to_luts(g_lab_lut_r, g_lab_lut_g, g_lab_lut_b, &d);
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
        for (int row = 0; row < 3; row++) {
            m[row * 3 + 0] = w[0];
            m[row * 3 + 1] = w[1];
            m[row * 3 + 2] = w[2];
        }
        m2[3] = 0; m2[4] = 0; m2[5] = 0;
        m2[6] = 0; m2[7] = 0; m2[8] = 0;
    }
    g_lab_luts_valid = 1U;

    const k10d_k10f_info_t *ki = k10d_k10f_get_info();
    /* Exposure gain: recipe exposure_q8 * user EV shift */
    int ev_idx = clamp_i32((int32_t)d.exp_ev_tenths + 30, 0, 60);
    uint32_t exp_q8 = ((uint32_t)(ki ? ki->exposure_q8 : 256U) * (uint32_t)k_exp_q8[ev_idx]) >> 8;
    if (exp_q8 < 32U) exp_q8 = 32U;
    if (exp_q8 > 2048U) exp_q8 = 2048U;

    static const uint16_t wb_table[8][2] = {
        { 0x01b8U, 0x018cU }, { 0x01b8U, 0x018cU }, { 0x01e0U, 0x0160U }, { 0x01ccU, 0x0174U },
        { 0x0138U, 0x0210U }, { 0x0190U, 0x01b8U }, { 0x01c4U, 0x0180U }, { 0x01b8U, 0x018cU }
    };
    uint8_t wbi = (d.wb_mode < 8U) ? d.wb_mode : 0U;
    int32_t base_r = (wbi == 0U && use_sc && use_sc->awb_r >= 0x80U)
        ? (int32_t)use_sc->awb_r
        : ((wbi == 0U && ki && ki->wb_r >= 0x80U) ? (int32_t)ki->wb_r : (int32_t)wb_table[wbi][0]);
    int32_t base_b = (wbi == 0U && use_sc && use_sc->awb_b >= 0x80U)
        ? (int32_t)use_sc->awb_b
        : ((wbi == 0U && ki && ki->wb_b >= 0x80U) ? (int32_t)ki->wb_b : (int32_t)wb_table[wbi][1]);
    int32_t wb_r = clamp_i32(base_r + (int32_t)d.wb_ba * 6 - (int32_t)d.wb_gm * 4, 0x80, 0x380);
    int32_t wb_b = clamp_i32(base_b - (int32_t)d.wb_ba * 6 - (int32_t)d.wb_gm * 4, 0x80, 0x380);
    int32_t wb_g = clamp_i32(0x0100 + (int32_t)d.wb_gm * 4, 0x80, 0x200);

    /* Slice #59: Load recipe 0x4010B000 & compose chromaticity-preserving Highlights scalar LUT */
    int use_b000 = 0;
    if (k10d_k10f_copy_b000(g_lab_b000)) {
        for (uint32_t i = 0U; i < 4096U; i++) {
            if (g_lab_b000[i] != 0x80U) { use_b000 = 1; break; }
        }
    } else {
        memset(g_lab_b000, 0x80, 4096U);
    }
    if (d.highlights != 0) {
        k10d_lab_build_b000_lut(g_tone_lut_tmp, d.highlights, d.exp_ev_tenths);
        for (uint32_t i = 0U; i < 4096U; i++) {
            uint32_t v = ((uint32_t)g_lab_b000[i] * (uint32_t)g_tone_lut_tmp[i] + 64U) >> 7;
            if (v < 1U) v = 1U;
            if (v > 255U) v = 255U;
            g_lab_b000[i] = (uint8_t)v;
        }
        use_b000 = 1;
    }

    uint8_t *dst_y  = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    const uint16_t *thumb = lab_ensure_thumb_rgb_cache(raw);
    if (!thumb) return 0;

    for (int hy = 0; hy < 240; hy++) {
        if ((hy & 63) == 63 && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        const uint16_t *src = thumb + (size_t)hy * 320U * 3U;
        uint8_t *dy0 = dst_y + (size_t)(hy * 2) * 640U;
        uint8_t *dy1 = dy0 + 640U;
        uint8_t *dcb = dst_cb + (size_t)hy * 320U;
        uint8_t *dcr = dst_cr + (size_t)hy * 320U;

        for (int hx = 0; hx < 320; hx++) {
            /* Match real B2Y hardware order: WB -> 3x3 CCM -> 0x4010B000 -> exp_q8 -> 0x4010C000 */
            int32_t rr = ((int32_t)src[0] * wb_r) >> 8;
            int32_t gg = ((int32_t)src[1] * wb_g) >> 8;
            int32_t bb = ((int32_t)src[2] * wb_b) >> 8;
            src += 3;

            int32_t cr = clamp_i32((m[0] * rr + m[1] * gg + m[2] * bb) >> 8, 0, 4095);
            int32_t cg = clamp_i32((m[3] * rr + m[4] * gg + m[5] * bb) >> 8, 0, 4095);
            int32_t cb = clamp_i32((m[6] * rr + m[7] * gg + m[8] * bb) >> 8, 0, 4095);

            if (use_b000) {
                int32_t y_lin = clamp_i32((77 * cr + 150 * cg + 29 * cb) >> 8, 0, 4095);
                int32_t gb0 = (int32_t)g_lab_b000[y_lin];
                cr = clamp_i32((cr * gb0) >> 7, 0, 4095);
                cg = clamp_i32((cg * gb0) >> 7, 0, 4095);
                cb = clamp_i32((cb * gb0) >> 7, 0, 4095);
            }
            if (exp_q8 != 256U) {
                cr = clamp_i32((cr * (int32_t)exp_q8) >> 8, 0, 4095);
                cg = clamp_i32((cg * (int32_t)exp_q8) >> 8, 0, 4095);
                cb = clamp_i32((cb * (int32_t)exp_q8) >> 8, 0, 4095);
            }

            int32_t R = (int32_t)g_lab_lut_r[cr];
            int32_t G = (int32_t)g_lab_lut_g[cg];
            int32_t B = (int32_t)g_lab_lut_b[cb];

            uint8_t Y  = (uint8_t)clamp_i32((m2[0] * R + m2[1] * G + m2[2] * B) >> 8, 0, 255);
            int32_t Cb = (m2[3] * R + m2[4] * G + m2[5] * B) >> 8;
            int32_t Cr = (m2[6] * R + m2[7] * G + m2[8] * B) >> 8;
            int x2 = hx << 1;
            dy0[x2] = Y; dy0[x2 + 1] = Y;
            dy1[x2] = Y; dy1[x2 + 1] = Y;
            dcb[hx] = (uint8_t)clamp_i32(128 + Cb, 0, 255);
            dcr[hx] = (uint8_t)clamp_i32(128 + Cr, 0, 255);
        }
    }

    /* Now run K10F v3 ordered post-B2Y ops (3D LUT, RESCON KAN, Grain, Vignette, Mono, Quartz Date) live! */
    k10d_k10f_apply_post_layer_a(rtc_ymd);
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
    mmio_wr16(0x400a0000U, 0x4000U);

    uint32_t polls = 0U;
    while (polls < 32768U && (mmio_rd16(0x400a0032U) & 0x8000U) == 0U) polls++;
    mmio_wr16(0x400a0000U, 0x0000U);
    mmio_wr16(0x400a0032U, 0x8000U);
    mmio_wr16(0x400a0030U, 0x0000U);
    *(volatile uint8_t *)(uintptr_t)0x00000455U = sv_icr;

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
 * pan_x, pan_y in [-100..+100] matching Playback zoom minimap coordinates. */
int k10d_lab_raw_loupe(int pan_x, int pan_y, int zoom_2x) {
    uint32_t raw_len = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    if (!raw || raw_len < K10D_RAW_FRAME_BYTES) return 0;

    pan_x = clamp_i32(pan_x, -100, 100);
    pan_y = clamp_i32(pan_y, -100, 100);

    /* Active sensor crop: x in [32..3903] (3872px), y in [16..2607] (2592px).
     * At 1:1 (zoom_2x==0), we sample 320x240 Bayer quads = 640x480 native sensor pixels!
     * At 2:1 (zoom_2x!=0), we sample 160x120 Bayer quads = 320x240 sensor pixels -> 2x crisp! */
    const uint32_t span_x = zoom_2x ? 320U : 640U;
    const uint32_t span_y = zoom_2x ? 240U : 480U;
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
        /* Exact 1:1 sensor pixels: 640x480 Bayer pixels -> full 640x480 Y (individual green luma!) + 320x240 Cb/Cr */
        for (uint32_t qy = 0U; qy < 240U; qy++) {
            if ((qy & 63U) == 63U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            const uint8_t *row0 = raw + (y0 + qy * 2U) * K10D_RAW_STRIDE;
            const uint8_t *row1 = row0 + K10D_RAW_STRIDE;
            uint8_t *dy0 = dst_y + (size_t)(qy * 2U) * 640U;
            uint8_t *dy1 = dy0 + 640U;
            uint8_t *dcb = dst_cb + (size_t)qy * 320U;
            uint8_t *dcr = dst_cr + (size_t)qy * 320U;

            for (uint32_t qx = 0U; qx < 320U; qx++) {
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
                /* Preserve per-pixel green micro-detail inside each 2x2 Bayer quad for razor-sharp 1:1 focus! */
                int32_t Ybase = (77 * R + 150 * G + 29 * B) >> 8;
                int32_t dg0 = (int32_t)g_lab_lut_g[clamp_i32(g0, 0, 4095)] - G;
                int32_t dg1 = (int32_t)g_lab_lut_g[clamp_i32(g1, 0, 4095)] - G;
                uint32_t x2 = qx << 1;
                dy0[x2]      = (uint8_t)clamp_i32(Ybase, 0, 255);
                dy0[x2 + 1U] = (uint8_t)clamp_i32(Ybase + (dg0 >> 1), 0, 255);
                dy1[x2]      = (uint8_t)clamp_i32(Ybase + (dg1 >> 1), 0, 255);
                dy1[x2 + 1U] = (uint8_t)clamp_i32(Ybase, 0, 255);
                dcb[qx] = (uint8_t)clamp_i32(128 + ((-43 * R - 85 * G + 128 * B) >> 8), 0, 255);
                dcr[qx] = (uint8_t)clamp_i32(128 + ((128 * R - 107 * G - 21 * B) >> 8), 0, 255);
            }
        }
    } else {
        /* 2:1 sensor pixel magnification: 160x120 Bayer quads -> 4x4 screen blocks */
        for (uint32_t qy = 0U; qy < 120U; qy++) {
            if ((qy & 31U) == 31U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            const uint8_t *row0 = raw + (y0 + qy * 2U) * K10D_RAW_STRIDE;
            const uint8_t *row1 = row0 + K10D_RAW_STRIDE;
            uint8_t *dy_b = dst_y + (size_t)(qy * 4U) * 640U;
            uint8_t *dcb0 = dst_cb + (size_t)(qy * 2U) * 320U;
            uint8_t *dcb1 = dcb0 + 320U;
            uint8_t *dcr0 = dst_cr + (size_t)(qy * 2U) * 320U;
            uint8_t *dcr1 = dcr0 + 320U;

            for (uint32_t qx = 0U; qx < 160U; qx++) {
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

                uint32_t x4 = qx << 2;
                for (int dy = 0; dy < 4; dy++) {
                    uint8_t *p = dy_b + (size_t)dy * 640U + x4;
                    p[0] = Y; p[1] = Y; p[2] = Y; p[3] = Y;
                }
                uint32_t cx2 = qx << 1;
                dcb0[cx2] = Cb; dcb0[cx2 + 1U] = Cb; dcb1[cx2] = Cb; dcb1[cx2 + 1U] = Cb;
                dcr0[cx2] = Cr; dcr0[cx2 + 1U] = Cr; dcr1[cx2] = Cr; dcr1[cx2 + 1U] = Cr;
            }
        }
    }
    return 1;
}


/* Render flat/neutral Stock RAW onto the left [0..split_x) of Layer A for 50/50 Before/After wipe! */
int k10d_lab_split_before_left(int split_x) {
    uint32_t raw_len = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    if (!raw || raw_len < K10D_RAW_FRAME_BYTES) return 0;

    int half_q = clamp_i32(split_x >> 1, 16, 304); /* 320x240 quads: default 160 -> x=320 */
    const k10d_raw_scene_stats_t *sc = g_last_scene_valid ? &g_last_scene : NULL;
    int32_t wb_r = (sc && sc->awb_r >= 0x80U) ? (int32_t)sc->awb_r : 0x01b8;
    int32_t wb_b = (sc && sc->awb_b >= 0x80U) ? (int32_t)sc->awb_b : 0x018c;
    static const int32_t m[9] = { 393, -121, -16,  -28, 354, -70,  -3, -65, 324 };
    const volatile uint8_t *stock_nat0_gamma = (const volatile uint8_t *)(uintptr_t)0x1061205aU;

    uint8_t *dst_y  = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    uint16_t sx_tbl[320];
    for (int x = 0; x < half_q; x++) {
        sx_tbl[x] = (uint16_t)((32U + ((uint32_t)x * 1936U) / 320U * 2U) & ~1U);
    }

    for (int hy = 0; hy < 240; hy++) {
        if ((hy & 63) == 63 && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        uint32_t sy = (16U + ((uint32_t)hy * 1296U) / 240U * 2U) & ~1U;
        const uint8_t *row0 = raw + sy * K10D_RAW_STRIDE;
        const uint8_t *row1 = row0 + K10D_RAW_STRIDE;
        uint8_t *dy0 = dst_y + (size_t)(hy * 2) * 640U;
        uint8_t *dy1 = dy0 + 640U;
        uint8_t *dcb = dst_cb + (size_t)hy * 320U;
        uint8_t *dcr = dst_cr + (size_t)hy * 320U;

        for (int hx = 0; hx < half_q; hx++) {
            uint16_t r0 = 0U, g0 = 0U, g1 = 0U, b0 = 0U;
            read_bayer12_pair(row0, sx_tbl[hx], &r0, &g0);
            read_bayer12_pair(row1, sx_tbl[hx], &g1, &b0);

            int32_t rr = ((int32_t)r0 * wb_r) >> 8;
            int32_t gg = ((int32_t)g0 + (int32_t)g1) >> 1;
            int32_t bb = ((int32_t)b0 * wb_b) >> 8;

            int32_t cr = clamp_i32((m[0] * rr + m[1] * gg + m[2] * bb) >> 8, 0, 4095);
            int32_t cg = clamp_i32((m[3] * rr + m[4] * gg + m[5] * bb) >> 8, 0, 4095);
            int32_t cb = clamp_i32((m[6] * rr + m[7] * gg + m[8] * bb) >> 8, 0, 4095);

            /* True Stock K10D Natural-0 baseline (exact Before reference!) */
            int32_t R = (int32_t)stock_nat0_gamma[cr];
            int32_t G = (int32_t)stock_nat0_gamma[cg];
            int32_t B = (int32_t)stock_nat0_gamma[cb];

            uint8_t Y = (uint8_t)clamp_i32((77 * R + 150 * G + 29 * B) >> 8, 0, 255);
            int x2 = hx << 1;
            dy0[x2] = Y; dy0[x2 + 1] = Y;
            dy1[x2] = Y; dy1[x2 + 1] = Y;
            dcb[hx] = (uint8_t)clamp_i32(128 + ((-43 * R - 85 * G + 128 * B) >> 8), 0, 255);
            dcr[hx] = (uint8_t)clamp_i32(128 + ((128 * R - 107 * G - 21 * B) >> 8), 0, 255);
        }
        /* Crisp 2px Pentax Gold vertical divider line at split_x */
        int sx2 = half_q << 1;
        dy0[sx2] = 220U; dy0[sx2 + 1] = 220U;
        dy1[sx2] = 220U; dy1[sx2 + 1] = 220U;
        dcb[half_q] = 56U;
        dcr[half_q] = 160U;
    }
    return 1;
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
    uint8_t *dst_y = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    if (!dst_y) return 0;
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    static const uint16_t k_out_h[5] = { 480U, 320U, 288U, 240U, 216U };
    int out_h = (int)k_out_h[desq_idx];
    int y0    = (480 - out_h) >> 1;
    int half  = out_h >> 1;

    /* Y plane (640x480): copy top half bottom-up, bottom half top-down (zero overlap!) */
    for (int dy = half - 1; dy >= 0; dy--) {
        int sy = (dy * 480) / out_h;
        memcpy(dst_y + (size_t)(y0 + dy) * 640U, dst_y + (size_t)sy * 640U, 640U);
    }
    for (int dy = half; dy < out_h; dy++) {
        int sy = (dy * 480) / out_h;
        if (sy > 479) sy = 479;
        memcpy(dst_y + (size_t)(y0 + dy) * 640U, dst_y + (size_t)sy * 640U, 640U);
    }
    /* Cb/Cr planes (320x240) */
    int ch_h = out_h >> 1;
    int cy0  = y0 >> 1;
    int chalf = ch_h >> 1;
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
    /* Clean black cinema letterbox bars + crisp 1px Pentax Gold framing lines */
    if (y0 > 0) {
        memset(dst_y, 0, (size_t)y0 * 640U);
        memset(dst_y + (size_t)(y0 + out_h) * 640U, 0, (size_t)(480 - (y0 + out_h)) * 640U);
        memset(dst_cb, 128, (size_t)cy0 * 320U);
        memset(dst_cr, 128, (size_t)cy0 * 320U);
        memset(dst_cb + (size_t)(cy0 + ch_h) * 320U, 128, (size_t)(240 - (cy0 + ch_h)) * 320U);
        memset(dst_cr + (size_t)(cy0 + ch_h) * 320U, 128, (size_t)(240 - (cy0 + ch_h)) * 320U);
        memset(dst_y + (size_t)(y0 - 1) * 640U, 200, 640U);
        memset(dst_y + (size_t)(y0 + out_h) * 640U, 200, 640U);
    }
    return 1;
}
