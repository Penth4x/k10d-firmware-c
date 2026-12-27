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
static k10d_raw_ring_slot_t g_raw_ring[K10D_RAW_RING_MAX];
static uint32_t g_ring_next_idx;
static uint32_t g_ring_seq_ctr;
static uint8_t  g_ring_alloc_capped;
static uint8_t  g_ring_alloc_count;

/* Exact cached 4096-entry Filmic RGB LUTs (12 KB in SDRAM .bss) shared between
 * 10.2 MP hardware B2Y (0x4010C000 / D000-F000) and fast 640x480 live preview. */
static uint8_t  g_lab_lut_r[4096];
static uint8_t  g_lab_lut_g[4096];
static uint8_t  g_lab_lut_b[4096];
static uint8_t  g_lab_luts_valid;

/* Last analyzed scene stats cached in .bss */
static k10d_raw_scene_stats_t g_last_scene;
static uint8_t  g_last_scene_valid;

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

            /* Grey-world AWB accumulator excluding deep black & near-clipped pixels */
            if (r > 64U && r < 3700U && g > 64U && g < 3700U && b > 64U && b < 3700U) {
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

    /* Conservative Grey-World AWB blended 50/50 toward calibrated K10D Daylight
     * (AsShotNeutral from real ICX493AQA DNGs: R=0x1b8 ~1.72x, B=0x18c ~1.55x)
     * so skies stay rich Pentax blue and daylight foliage pops instead of turning grey! */
    uint16_t awb_r = 0x01b8U;
    uint16_t awb_b = 0x018cU;
    if (wb_cnt >= 128U && r_sum > 0U && b_sum > 0U) {
        uint32_t gw_r = (g_sum * 256U) / r_sum;
        uint32_t gw_b = (g_sum * 256U) / b_sum;
        if (gw_r < 0x0130U) gw_r = 0x0130U; else if (gw_r > 0x0260U) gw_r = 0x0260U;
        if (gw_b < 0x0110U) gw_b = 0x0110U; else if (gw_b > 0x0240U) gw_b = 0x0240U;
        awb_r = (uint16_t)((gw_r * 5U + 0x01b8U * 5U) / 10U);
        awb_b = (uint16_t)((gw_b * 5U + 0x018cU * 5U) / 10U);
    }

    /* Auto-Filmic exposure & tone derivation:
     * Target 18% linear mid-grey (~740/4095) with highlight protection (never blow p99). */
    int32_t span = (int32_t)p99 - (int32_t)p01;
    int32_t mid  = (int32_t)p50 - (int32_t)p01;
    if (mid < 32) mid = 32;
    int32_t target_mid = 740;
    /* Desired ratio Q8 = target_mid * 256 / mid, capped so p99*ratio <= 3850 */
    int32_t ratio_q8 = (target_mid * 256) / mid;
    if (p99 > 256U) {
        int32_t max_hi_q8 = (3850 * 256) / (int32_t)p99;
        if (ratio_q8 > max_hi_q8) ratio_q8 = max_hi_q8;
    }
    ratio_q8 = clamp_i32(ratio_q8, 96, 640); /* -1.4 EV .. +1.3 EV auto safety range */

    /* Map ratio_q8 to nearest tenth-EV in k_exp_q8 */
    int8_t best_ev = 0;
    int32_t best_err = 99999;
    for (int i = 16; i <= 44; i++) {
        int32_t err = (int32_t)k_exp_q8[i] - ratio_q8;
        if (err < 0) err = -err;
        if (err < best_err) { best_err = err; best_ev = (int8_t)(i - 30); }
    }

    k10d_raw_scene_stats_t sc;
    sc.p01 = p01;
    sc.p50 = p50;
    sc.p99 = p99;
    sc.awb_r = awb_r;
    sc.awb_b = awb_b;
    sc.auto_ev_tenths = best_ev;
    /* Crisp black anchor to eliminate hazy lifted shadows on RAWs */
    sc.auto_black = (p01 > 160U) ? 4 : ((p01 > 64U) ? 2 : 1);
    /* Punchy Filmic S-curve contrast */
    sc.auto_contrast = (span < 1800) ? 8 : ((span > 3300) ? 5 : 6);
    /* Only lift shadows on truly dark backlit scenes — keep normal shadows deep & velvety */
    sc.auto_shadows = (p50 < 400U && p99 > 2600U) ? 5 : 0;
    /* Stronger Filmic shoulder roll-off when bright speculars/skies are present */
    sc.auto_highlights = (p99 > 3000U) ? 6 : 3;
    sc.auto_vibrance = 7; /* Rich, skin-protected modern Pentax CCD color */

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
    /* Refresh scene cache for this slot */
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
    out->contrast      = 5;
    out->shadows       = 3;
    out->highlights    = 4;
    out->black_pt      = 0;
    out->vibrance      = 5;
    out->clarity       = 2;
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

/* Build 4096-entry Filmic RGB LUTs + 0x4010B000 Highlight Desat + 12-Sector MCAS + 5x5 EE */
void k10d_lab_apply_dev_hw(const k10d_lab_dev_t *dev, const k10d_raw_scene_stats_t *sc) {
    k10d_lab_dev_t d;
    if (dev) d = *dev; else k10d_lab_default_dev(&d);

    /* Ensure baseline B2Y init has already run so it won't clobber our LUTs later! */
    k10d_prime_ensure_b2y_hw_inited();

    int32_t ev_i = clamp_i32(d.exp_ev_tenths, -30, 30) + 30;
    uint32_t exp_q8 = k_exp_q8[ev_i];

    /* Scene black floor + user black point anchor (0..480 ADU in 12-bit) */
    int32_t base_blk = (sc && sc->p01 < 420U) ? (int32_t)(sc->p01 * 85U / 100U) : 0;
    int32_t blk = clamp_i32(base_blk + (int32_t)d.black_pt * 18, 0, 480);

    /* Filmic shoulder parameter: higher highlights param -> softer highlight compression */
    int32_t hi_p = clamp_i32(d.highlights, -15, 15);
    /* Reinhard/Filmic rational shoulder knee: shoulder_k in [3600..16000] */
    uint32_t shoulder_k = (uint32_t)clamp_i32(9600 - hi_p * 360, 3600, 16000);
    uint32_t norm_num = 4095U + shoulder_k;

    int32_t con_p = clamp_i32(d.contrast, -10, 15);
    int32_t sh_p  = clamp_i32(d.shadows, -15, 15);
    int32_t sp_sh = clamp_i32(d.split_sh, -10, 10);
    int32_t sp_hi = clamp_i32(d.split_hi, -10, 10);
    int use_indep = (sp_sh != 0 || sp_hi != 0);

    /* Program AWB override if measured scene stats are available */
    if (sc && sc->awb_r >= 0x0080U && sc->awb_b >= 0x0080U) {
        k10d_prime_set_awb_gains(sc->awb_r, sc->awb_b);
    }

    for (uint32_t i = 0U; i < 4096U; i++) {
        /* 1. Linear black subtraction + exposure EV gain */
        int32_t lin = (int32_t)i - blk;
        if (lin < 0) lin = 0;
        uint32_t scaled = ((uint32_t)lin * exp_q8) >> 8;
        if (scaled > 16384U) scaled = 16384U;

        /* 2. Smooth monotonic Filmic shoulder roll-off (protects speculars & skies!) */
        uint32_t rolled = (scaled * norm_num) / (scaled + shoulder_k);
        if (rolled > 4095U) rolled = 4095U;

        /* 3. Exact perceptual sRGB OETF (0..4095 -> 0..4095) */
        int32_t y12 = (int32_t)srgb_u12_to_u12(rolled);

        /* 4. Smooth shadow lift/crush (peaks in lower-midtones, zero at 0 and 4095) */
        if (sh_p != 0) {
            /* w_sh = y * (4095 - y)^2 / 4095^3 -> peaks at y ~ 1365 (33%) */
            int32_t inv = 4095 - y12;
            int32_t w_sh = (int32_t)((((uint32_t)y12 * (uint32_t)inv) >> 12) * (uint32_t)inv >> 12);
            y12 += (sh_p * w_sh * 3) >> 4;
        }

        /* 5. Filmic S-curve contrast around 50% display mid-grey (y = 2048):
         *    delta = sin-like cubic y*(4095-y)*(y-2048) -> strictly smooth, zero at 0, 2048, 4095 */
        if (con_p != 0) {
            int32_t env = (int32_t)(((uint32_t)y12 * (uint32_t)(4095 - y12)) >> 12); /* 0..1024 */
            int32_t centered = y12 - 2048; /* -2048..+2047 */
            int32_t s_delta = (env * centered) >> 11; /* -1024..+1024 */
            y12 = clamp_i32(y12 + (con_p * s_delta) / 10, 0, 4095);
        }

        int32_t y8 = clamp_i32((y12 + 8) >> 4, 0, 255);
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

        /* Write real B2Y hardware SRAM LUTs */
        mmio_wr8(0x4010c000U + i, (uint8_t)y8);
        if (use_indep) {
            mmio_wr8(0x4010d000U + i, (uint8_t)r8);
            mmio_wr8(0x4010e000U + i, (uint8_t)g8);
            mmio_wr8(0x4010f000U + i, (uint8_t)b8);
        }

        /* 0x4010B000 Highlight-Neutralization LUT: full chroma (0x80) up to 3072,
         * gentle roll-off to 0x24 at 4095 so bright clouds/skin roll cleanly to white! */
        uint8_t hn = 0x80U;
        if (i > 3072U) {
            uint32_t t = i - 3072U; /* 0..1023 */
            hn = (uint8_t)(0x80U - ((t * 92U) >> 10));
        }
        mmio_wr8(0x4010b000U + i, hn);
    }
    g_lab_luts_valid = 1U;

    /* GMACTL 0x40100A00: bit15=gamma en, bit11=shared C000 (0=indep D/E/F000), bit10=HN B000 */
    mmio_wr16(0x40100a00U, use_indep ? 0x8400U : 0x8c00U);

    /* Skin-Protected 12-Sector MCAS (0x40100560..0x401006DF):
     * Sectors 1, 2 (red-orange / skin tones) get 45% vibrance weight;
     * Sky/foliage/cyan/blue sectors get 100% vibrance weight! */
    int32_t vib = clamp_i32(d.vibrance, -10, 15);
    static const uint8_t k_sector_wt[12] = {
        80, 45, 45, 75, 100, 100, 100, 100, 100, 95, 85, 75
    };
    for (uint32_t s = 0U; s < 12U; s++) {
        uint32_t base = 0x40100560U + s * 0x20U;
        int32_t gain = 1024 + (vib * (int32_t)k_sector_wt[s] * 38) / 100;
        gain = clamp_i32(gain, 400, 1800);
        mmio_wr16(base + 0x00U, (uint16_t)gain);
        mmio_wr16(base + 0x08U, (uint16_t)gain);
        mmio_wr16(base + 0x10U, (uint16_t)gain);
    }

    /* Clarity -> B2Y 5x5 Edge Enhancement (0x4010080E) + YNR (0x40100700) */
    int32_t cl = clamp_i32(d.clarity, -5, 10);
    uint16_t ee_gain = (uint16_t)clamp_i32(0x0110 + cl * 0x24, 0x0040, 0x0340);
    uint16_t ynr_ctl = (cl < 0) ? 0x7020U : 0x7000U;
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

/* Optional 0x400A0000 8x8 2D-DCT post-B2Y micro-contrast / Pushed-HP5 NR pass on Y/Cb/Cr.
 * Safe on both real silicon and QEMU (no-ops cleanly if timeout). */
int k10d_lab_run_dct_post(uint8_t dct_mode) {
    if (dct_mode == 0U || dct_mode > 3U) return 1;
    if (!k10d_prime_ensure_buffers()) return 0;

    /* Bank 0 weights (u10: 256=1.0x):
     *   mode 1 (Crisp Micro+): gentle mid-freq boost (296) + fine high-freq preserve (272)
     *   mode 2 (Fine NR):      mild high-freq Garrote damping (192..140)
     *   mode 3 (Pushed HP5):   isotropic radial Garrote mask (kills low blotches, preserves silver grain) */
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
            } else { /* Pushed HP5 radial Garrote profile */
                w = (r2 <= 7U) ? 160U : ((r2 <= 29U) ? 236U : 112U);
            }
            mmio_wr16(0x400a0100U + idx * 2U, w);
            mmio_wr16(0x400a0200U + idx * 2U, 0U);
        }
    }
    return 1;
}

/* ============================================================================
 * 4. Fast Interactive 640x480 RAW -> Layer A Live Preview (WYSIWYG Mini Darktable)
 * ============================================================================ */
int k10d_lab_preview_raw_to_layer_a(const k10d_lab_dev_t *dev,
                                    const k10d_raw_scene_stats_t *sc,
                                    uint8_t hist16_out[16]) {
    uint32_t raw_len = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    if (!raw || raw_len < K10D_RAW_FRAME_BYTES) return 0;

    k10d_lab_dev_t d;
    if (dev) d = *dev; else k10d_lab_default_dev(&d);
    const k10d_raw_scene_stats_t *use_sc = sc ? sc : (g_last_scene_valid ? &g_last_scene : NULL);

    /* Rebuild exact 4096-entry Filmic LUTs and program hardware registers */
    k10d_lab_apply_dev_hw(&d, use_sc);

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

    /* Read live 3x3 Film Recipe CCM (12-bit signed Q8 at 0x40100402..412) */
    int32_t m[9];
    for (int i = 0; i < 9; i++) {
        uint16_t raw_c = mmio_rd16(0x40100402U + (uint32_t)i * 2U) & 0x0fffU;
        m[i] = (raw_c & 0x0800U) ? (int32_t)(raw_c | 0xfffff000U) : (int32_t)raw_c;
    }

    /* Vibrance chroma multiplier in Q8 (256 = 1.0x) matching MCAS boost */
    int32_t chroma_q8 = clamp_i32(256 + (int32_t)d.vibrance * 14, 96, 460);

    uint8_t *dst_y  = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    /* Fast 320x240 Bayer-quad -> 2x2 Layer A 640x480 YCbCr420 preview:
     * Matches the physical 2.5-inch K10D TFT dot resolution (230k dots = 320x240 RGB)
     * with 4x fewer Bayer unpacks + 3x3 CCM multiplies -> ~35 ms live slider updates on FR60! */
    uint16_t sx_tbl[320];
    for (int x = 0; x < 320; x++) {
        sx_tbl[x] = (uint16_t)((32U + ((uint32_t)x * 1936U) / 320U * 2U) & ~1U);
    }

    for (int hy = 0; hy < 240; hy++) {
        if ((hy & 63) == 63 && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t sy = (16U + ((uint32_t)hy * 1296U) / 240U * 2U) & ~1U;
        const uint8_t *row0 = raw + sy * K10D_RAW_STRIDE;
        const uint8_t *row1 = row0 + K10D_RAW_STRIDE;
        uint8_t *dy0 = dst_y + (size_t)(hy * 2) * 640U;
        uint8_t *dy1 = dy0 + 640U;
        uint8_t *dcb = dst_cb + (size_t)hy * 320U;
        uint8_t *dcr = dst_cr + (size_t)hy * 320U;

        for (int hx = 0; hx < 320; hx++) {
            uint16_t r0 = 0U, g0 = 0U, g1 = 0U, b0 = 0U;
            read_bayer12_pair(row0, sx_tbl[hx], &r0, &g0);
            read_bayer12_pair(row1, sx_tbl[hx], &g1, &b0);

            int32_t rr = ((int32_t)r0 * wb_r) >> 8;
            int32_t gg = ((((int32_t)g0 + (int32_t)g1) >> 1) * wb_g) >> 8;
            int32_t bb = ((int32_t)b0 * wb_b) >> 8;

            /* 3x3 Film Recipe CCM (Q8) */
            int32_t cr = clamp_i32((m[0] * rr + m[1] * gg + m[2] * bb) >> 8, 0, 4095);
            int32_t cg = clamp_i32((m[3] * rr + m[4] * gg + m[5] * bb) >> 8, 0, 4095);
            int32_t cb = clamp_i32((m[6] * rr + m[7] * gg + m[8] * bb) >> 8, 0, 4095);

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

    uint8_t *dst_y  = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    uint16_t sx_tbl[320];
    for (int x = 0; x < 320; x++) {
        sx_tbl[x] = (uint16_t)((32U + ((uint32_t)x * 1936U) / 320U * 2U) & ~1U);
    }

    for (int hy = 0; hy < 240; hy++) {
        if ((hy & 63) == 63 && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t sy = (16U + ((uint32_t)hy * 1296U) / 240U * 2U) & ~1U;
        const uint8_t *row0 = raw + sy * K10D_RAW_STRIDE;
        const uint8_t *row1 = row0 + K10D_RAW_STRIDE;
        uint8_t *dy0 = dst_y + (size_t)(hy * 2) * 640U;
        uint8_t *dy1 = dy0 + 640U;
        uint8_t *dcb = dst_cb + (size_t)hy * 320U;
        uint8_t *dcr = dst_cr + (size_t)hy * 320U;

        for (int hx = 0; hx < 320; hx++) {
            uint16_t r0 = 0U, g0 = 0U, g1 = 0U, b0 = 0U;
            read_bayer12_pair(row0, sx_tbl[hx], &r0, &g0);
            read_bayer12_pair(row1, sx_tbl[hx], &g1, &b0);

            int32_t rr = ((((int32_t)r0 * wb_r) >> 8) * (int32_t)exp_q8) >> 8;
            int32_t gg = ((((((int32_t)g0 + (int32_t)g1) >> 1) * wb_g) >> 8) * (int32_t)exp_q8) >> 8;
            int32_t bb = ((((int32_t)b0 * wb_b) >> 8) * (int32_t)exp_q8) >> 8;

            int32_t cr = clamp_i32((m[0] * rr + m[1] * gg + m[2] * bb) >> 8, 0, 4095);
            int32_t cg = clamp_i32((m[3] * rr + m[4] * gg + m[5] * bb) >> 8, 0, 4095);
            int32_t cb = clamp_i32((m[6] * rr + m[7] * gg + m[8] * bb) >> 8, 0, 4095);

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
     * 12-bit signed coefficients in SDRAM (silicon-proven in Slice #17!). */
    volatile uint16_t *sentinel = (volatile uint16_t *)(uintptr_t)dst_coeff_va;
    sentinel[0] = 0x5a5aU;
    sentinel[1] = 0x5a5aU;

    mmio_wr16(0x400a0004U, 0x0001U);
    mmio_wr16(0x400a0000U, 0x0001U);
    mmio_wr16(0x400a0002U, 0x0000U);
    mmio_wr16(0x400a0020U, 0x0800U); /* Mode 0: Forward 8x8 DCT-II */
    mmio_wr32(0x400a0008U, src_y_va & 0x3ffffff0U);
    mmio_wr32(0x400a000cU, dst_coeff_va & 0x3ffffff0U);
    mmio_wr16(0x400a0010U, src_stride);
    mmio_wr16(0x400a0012U, (uint16_t)(width_px * 2U)); /* 16-bit coeffs */
    mmio_wr16(0x400a0014U, width_px);
    mmio_wr16(0x400a0016U, 8U);
    mmio_wr16(0x400a0004U, 0x8000U);
    mmio_wr16(0x400a0000U, 0x8000U);

    uint32_t polls = 0U;
    while (polls < 4096U && (mmio_rd16(0x400a0004U) & 0x8000U) == 0U) polls++;
    mmio_wr16(0x400a0004U, 0x8000U);
    mmio_wr16(0x400a0000U, 0x0000U);

    /* Confirm silicon actually wrote DCT coefficients (sentinel overwritten) */
    return (polls < 4096U && (sentinel[0] != 0x5a5aU || sentinel[1] != 0x5a5aU)) ? 1 : 0;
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
    static const int32_t m[9] = { 351, -80, -16,  -37, 337, -45,  6, -123, 373 };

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

            /* Plain un-graded linear sRGB baseline (exact Before reference!) */
            int32_t R = (int32_t)(srgb_u12_to_u12((uint32_t)cr) >> 4);
            int32_t G = (int32_t)(srgb_u12_to_u12((uint32_t)cg) >> 4);
            int32_t B = (int32_t)(srgb_u12_to_u12((uint32_t)cb) >> 4);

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
