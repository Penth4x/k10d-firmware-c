/*
 * k10d_fx_kernels.c — Single-Source-of-Truth Software FX Kernels for Pentax K10D PentH4X
 *
 * Pure C, zero-libc, endian-neutral (100% bit-identical across FR60 big-endian firmware,
 * native x86_64/arm64 CI verification, and wasm32 Film Lab).
 */
#include "k10d_fx_kernels.h"

#if defined(__GNUC__) && !defined(__clang__)
#define K10D_FX_HOT __attribute__((noinline, optimize("O2")))
#else
#define K10D_FX_HOT
#endif

static inline int32_t fx_clamp_i(int32_t v, int32_t lo, int32_t hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

static void fx_memcpy(uint8_t *dst, const uint8_t *src, size_t n) {
    for (size_t i = 0U; i < n; i++) dst[i] = src[i];
}

static void fx_memset(uint8_t *dst, uint8_t val, size_t n) {
    for (size_t i = 0U; i < n; i++) dst[i] = val;
}

/* Endian-neutral 4-byte big-endian word load/store:
 * On FR60 (big-endian), compiles to a single native 32-bit SDRAM ld/st.
 * On x86_64/wasm32 (little-endian), byte-swaps so bits 31..24 are always byte[0],
 * guaranteeing 100% bit-identical output across FR60 firmware and Film Lab WASM/CI. */
static inline uint32_t fx_ld_be32(const uint32_t *p) {
#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
    return *p;
#else
    return __builtin_bswap32(*p);
#endif
}

static inline void fx_st_be32(uint32_t *p, uint32_t v) {
#if defined(__BYTE_ORDER__) && (__BYTE_ORDER__ == __ORDER_BIG_ENDIAN__)
    *p = v;
#else
    *p = __builtin_bswap32(v);
#endif
}

/* ---- 1. Organic Silver-Halide Film Grain + Smooth Radial Vignette ---- */
static K10D_FX_HOT uint32_t
fx_row_grain_vig_u32(const uint32_t *sw, uint32_t *dw, uint32_t nw,
                     const uint16_t *env_ga, const uint16_t *vig_gain,
                     uint32_t s, uint32_t p_acc, int32_t p_step, int32_t p_step2) {
    for (uint32_t x4 = 0U; x4 < nw; x4++) {
        uint32_t w4 = fx_ld_be32(&sw[x4]);
        uint32_t y0 = w4 >> 24;
        uint32_t y1 = (w4 >> 16) & 0xffU;
        uint32_t y2 = (w4 >> 8) & 0xffU;
        uint32_t y3 = w4 & 0xffU;

        s ^= s << 13; s ^= s >> 17; s ^= s << 5;
        int16_t n0 = (int16_t)((int32_t)((s & 0x3fU) + ((s >> 6) & 0x3fU) + ((s >> 12) & 0x3fU)) - 95);
        int16_t n1 = (int16_t)((int32_t)(((s >> 14) & 0x3fU) + ((s >> 20) & 0x3fU) + (s >> 26)) - 95);
        int32_t t0 = (int32_t)y0 + (((int32_t)n0 * (int32_t)(int16_t)env_ga[y0]) >> 13);
        if ((uint32_t)t0 > 255U) t0 = (t0 < 0) ? 0 : 255;
        int32_t t1 = (int32_t)y1 + (((int32_t)n1 * (int32_t)(int16_t)env_ga[y1]) >> 13);
        if ((uint32_t)t1 > 255U) t1 = (t1 < 0) ? 0 : 255;

        s ^= s << 13; s ^= s >> 17; s ^= s << 5;
        int16_t n2 = (int16_t)((int32_t)((s & 0x3fU) + ((s >> 6) & 0x3fU) + ((s >> 12) & 0x3fU)) - 95);
        int16_t n3 = (int16_t)((int32_t)(((s >> 14) & 0x3fU) + ((s >> 20) & 0x3fU) + (s >> 26)) - 95);
        int32_t t2 = (int32_t)y2 + (((int32_t)n2 * (int32_t)(int16_t)env_ga[y2]) >> 13);
        if ((uint32_t)t2 > 255U) t2 = (t2 < 0) ? 0 : 255;
        int32_t t3 = (int32_t)y3 + (((int32_t)n3 * (int32_t)(int16_t)env_ga[y3]) >> 13);
        if ((uint32_t)t3 > 255U) t3 = (t3 < 0) ? 0 : 255;

        uint32_t rn2 = p_acc >> 16;
        p_acc += (uint32_t)p_step;
        p_step += p_step2;
        if (rn2 > 256U) rn2 = 256U;
        uint16_t gain = vig_gain[rn2];
        if (gain < 256U) {
            t0 = (int32_t)(((uint32_t)(uint16_t)t0 * (uint32_t)gain + 128U) >> 8);
            t1 = (int32_t)(((uint32_t)(uint16_t)t1 * (uint32_t)gain + 128U) >> 8);
            t2 = (int32_t)(((uint32_t)(uint16_t)t2 * (uint32_t)gain + 128U) >> 8);
            t3 = (int32_t)(((uint32_t)(uint16_t)t3 * (uint32_t)gain + 128U) >> 8);
        }
        fx_st_be32(&dw[x4], ((uint32_t)t0 << 24) | ((uint32_t)t1 << 16) | ((uint32_t)t2 << 8) | (uint32_t)t3);
    }
    return s;
}

static K10D_FX_HOT uint32_t
fx_row_grain_u32(const uint32_t *sw, uint32_t *dw, uint32_t nw,
                 const uint16_t *env_ga, uint32_t s) {
    for (uint32_t x4 = 0U; x4 < nw; x4++) {
        uint32_t w4 = fx_ld_be32(&sw[x4]);
        uint32_t y0 = w4 >> 24;
        uint32_t y1 = (w4 >> 16) & 0xffU;
        uint32_t y2 = (w4 >> 8) & 0xffU;
        uint32_t y3 = w4 & 0xffU;

        s ^= s << 13; s ^= s >> 17; s ^= s << 5;
        int16_t n0 = (int16_t)((int32_t)((s & 0x3fU) + ((s >> 6) & 0x3fU) + ((s >> 12) & 0x3fU)) - 95);
        int16_t n1 = (int16_t)((int32_t)(((s >> 14) & 0x3fU) + ((s >> 20) & 0x3fU) + (s >> 26)) - 95);
        int32_t t0 = (int32_t)y0 + (((int32_t)n0 * (int32_t)(int16_t)env_ga[y0]) >> 13);
        if ((uint32_t)t0 > 255U) t0 = (t0 < 0) ? 0 : 255;
        int32_t t1 = (int32_t)y1 + (((int32_t)n1 * (int32_t)(int16_t)env_ga[y1]) >> 13);
        if ((uint32_t)t1 > 255U) t1 = (t1 < 0) ? 0 : 255;

        s ^= s << 13; s ^= s >> 17; s ^= s << 5;
        int16_t n2 = (int16_t)((int32_t)((s & 0x3fU) + ((s >> 6) & 0x3fU) + ((s >> 12) & 0x3fU)) - 95);
        int16_t n3 = (int16_t)((int32_t)(((s >> 14) & 0x3fU) + ((s >> 20) & 0x3fU) + (s >> 26)) - 95);
        int32_t t2 = (int32_t)y2 + (((int32_t)n2 * (int32_t)(int16_t)env_ga[y2]) >> 13);
        if ((uint32_t)t2 > 255U) t2 = (t2 < 0) ? 0 : 255;
        int32_t t3 = (int32_t)y3 + (((int32_t)n3 * (int32_t)(int16_t)env_ga[y3]) >> 13);
        if ((uint32_t)t3 > 255U) t3 = (t3 < 0) ? 0 : 255;

        fx_st_be32(&dw[x4], ((uint32_t)t0 << 24) | ((uint32_t)t1 << 16) | ((uint32_t)t2 << 8) | (uint32_t)t3);
    }
    return s;
}

static K10D_FX_HOT void
fx_row_vig_u32(const uint32_t *sw, uint32_t *dw, uint32_t nw,
               const uint16_t *vig_gain, uint32_t p_acc, int32_t p_step, int32_t p_step2) {
    for (uint32_t x4 = 0U; x4 < nw; x4++) {
        uint32_t w4 = fx_ld_be32(&sw[x4]);
        uint32_t rn2 = p_acc >> 16;
        p_acc += (uint32_t)p_step;
        p_step += p_step2;
        if (rn2 > 256U) rn2 = 256U;
        uint16_t gain = vig_gain[rn2];
        if (gain < 256U) {
            uint32_t y0 = (((w4 >> 24) * (uint32_t)gain + 128U) >> 8);
            uint32_t y1 = ((((w4 >> 16) & 0xffU) * (uint32_t)gain + 128U) >> 8);
            uint32_t y2 = ((((w4 >> 8) & 0xffU) * (uint32_t)gain + 128U) >> 8);
            uint32_t y3 = (((w4 & 0xffU) * (uint32_t)gain + 128U) >> 8);
            fx_st_be32(&dw[x4], (y0 << 24) | (y1 << 16) | (y2 << 8) | y3);
        } else {
            fx_st_be32(&dw[x4], w4);
        }
    }
}

void k10d_fx_grain_vig(uint8_t *py_base, uint32_t w, uint32_t h,
                       uint16_t grain_amt, uint16_t seed_id, uint16_t vig_amt,
                       uint8_t *stage_buf,
                       k10d_fx_yield_fn yield_cb,
                       k10d_fx_copyback_fn copyback_cb) {
    if (!py_base || (grain_amt == 0U && vig_amt == 0U) || w < 4U || h < 4U) return;
    int32_t ga = fx_clamp_i((int32_t)grain_amt, 0, 80);
    int32_t va = fx_clamp_i((int32_t)vig_amt, 0, 220);
    uint32_t s = 0x51a7c0deU ^ ((uint32_t)seed_id * 0x9e3779b9U);
    if (s == 0U) s = 0x73a1b9d5U;

    int32_t cx = (int32_t)(w >> 1), cy = (int32_t)(h >> 1);
    uint32_t r2_max = (uint32_t)(((cx >> 2) * (cx >> 2)) + ((cy >> 2) * (cy >> 2)));
    if (r2_max == 0U) r2_max = 1U;
    uint32_t inv_r2 = (1U << 24) / r2_max;

    uint16_t env_ga[256];
    if (ga > 0) {
        for (int32_t v = 0; v < 256; v++) {
            int32_t e = (v * (272 - v)) >> 7;
            if (e > 144) e = 144;
            env_ga[v] = (uint16_t)(ga * e);
        }
    }
    uint16_t vig_gain[257];
    if (va > 0) {
        for (uint32_t r = 0U; r <= 256U; r++) {
            uint32_t fall = (r * 3U + ((r * r) >> 8)) >> 2;
            int32_t g = 256 - (int32_t)((fall * (uint32_t)va) >> 8);
            if (g < 32) g = 32;
            vig_gain[r] = (uint16_t)g;
        }
    }

    uint8_t *dst_base = stage_buf ? stage_buf : py_base;
    int can_u32 = (((w & 3U) == 0U) &&
                   (((uintptr_t)py_base | (uintptr_t)dst_base) & 3U) == 0U);
    uint32_t nw = w >> 2;

    if (can_u32) {
        int32_t dx_init = -(cx >> 2);
        int exact_dx = ((cx & 3) == 0);
        uint32_t dx0_sq = (uint32_t)(dx_init * dx_init);
        int32_t p_step0 = (dx_init + dx_init + 1) * (int32_t)inv_r2;
        int32_t p_step2 = (int32_t)(inv_r2 << 1);
        if (ga > 0 && va > 0 && exact_dx) {
            for (uint32_t y = 0U; y < h; y++) {
                if ((y & 127U) == 127U && yield_cb) yield_cb();
                int32_t dy = ((int32_t)y - cy) >> 2;
                uint32_t p_acc0 = (dx0_sq + (uint32_t)(dy * dy)) * inv_r2;
                s = fx_row_grain_vig_u32((const uint32_t *)(const void *)(py_base + (size_t)y * w),
                                         (uint32_t *)(void *)(dst_base + (size_t)y * w),
                                         nw, env_ga, vig_gain, s, p_acc0, p_step0, p_step2);
            }
        } else if (ga > 0 && va == 0) {
            for (uint32_t y = 0U; y < h; y++) {
                if ((y & 127U) == 127U && yield_cb) yield_cb();
                s = fx_row_grain_u32((const uint32_t *)(const void *)(py_base + (size_t)y * w),
                                     (uint32_t *)(void *)(dst_base + (size_t)y * w),
                                     nw, env_ga, s);
            }
        } else if (ga == 0 && va > 0 && exact_dx) {
            for (uint32_t y = 0U; y < h; y++) {
                if ((y & 127U) == 127U && yield_cb) yield_cb();
                int32_t dy = ((int32_t)y - cy) >> 2;
                uint32_t p_acc0 = (dx0_sq + (uint32_t)(dy * dy)) * inv_r2;
                fx_row_vig_u32((const uint32_t *)(const void *)(py_base + (size_t)y * w),
                               (uint32_t *)(void *)(dst_base + (size_t)y * w),
                               nw, vig_gain, p_acc0, p_step0, p_step2);
            }
        } else {
            for (uint32_t y = 0U; y < h; y++) {
                if ((y & 127U) == 127U && yield_cb) yield_cb();
                int32_t dy = ((int32_t)y - cy) >> 2;
                uint32_t dy2 = (uint32_t)(dy * dy);
                const uint32_t *sw = (const uint32_t *)(const void *)(py_base + (size_t)y * w);
                uint32_t *dw = (uint32_t *)(void *)(dst_base + (size_t)y * w);
                for (uint32_t x4 = 0U; x4 < nw; x4++) {
                    uint32_t w4 = fx_ld_be32(&sw[x4]);
                    int32_t y0 = (int32_t)(w4 >> 24);
                    int32_t y1 = (int32_t)((w4 >> 16) & 0xffU);
                    int32_t y2 = (int32_t)((w4 >> 8) & 0xffU);
                    int32_t y3 = (int32_t)(w4 & 0xffU);
                    if (ga > 0) {
                        s ^= s << 13; s ^= s >> 17; s ^= s << 5;
                        int16_t n0 = (int16_t)((int32_t)((s & 0x3fU) + ((s >> 6) & 0x3fU) + ((s >> 12) & 0x3fU)) - 95);
                        int16_t n1 = (int16_t)((int32_t)(((s >> 14) & 0x3fU) + ((s >> 20) & 0x3fU) + (s >> 26)) - 95);
                        y0 = fx_clamp_i(y0 + (((int32_t)n0 * (int32_t)(int16_t)env_ga[y0]) >> 13), 0, 255);
                        y1 = fx_clamp_i(y1 + (((int32_t)n1 * (int32_t)(int16_t)env_ga[y1]) >> 13), 0, 255);
                        s ^= s << 13; s ^= s >> 17; s ^= s << 5;
                        int16_t n2 = (int16_t)((int32_t)((s & 0x3fU) + ((s >> 6) & 0x3fU) + ((s >> 12) & 0x3fU)) - 95);
                        int16_t n3 = (int16_t)((int32_t)(((s >> 14) & 0x3fU) + ((s >> 20) & 0x3fU) + (s >> 26)) - 95);
                        y2 = fx_clamp_i(y2 + (((int32_t)n2 * (int32_t)(int16_t)env_ga[y2]) >> 13), 0, 255);
                        y3 = fx_clamp_i(y3 + (((int32_t)n3 * (int32_t)(int16_t)env_ga[y3]) >> 13), 0, 255);
                    }
                    if (va > 0) {
                        int32_t dx = ((int32_t)(x4 << 2) - cx) >> 2;
                        uint32_t rn2 = (((uint32_t)(dx * dx) + dy2) * inv_r2) >> 16;
                        if (rn2 > 256U) rn2 = 256U;
                        uint16_t gain = vig_gain[rn2];
                        if (gain < 256U) {
                            y0 = (int32_t)(((uint32_t)(uint16_t)y0 * (uint32_t)gain + 128U) >> 8);
                            y1 = (int32_t)(((uint32_t)(uint16_t)y1 * (uint32_t)gain + 128U) >> 8);
                            y2 = (int32_t)(((uint32_t)(uint16_t)y2 * (uint32_t)gain + 128U) >> 8);
                            y3 = (int32_t)(((uint32_t)(uint16_t)y3 * (uint32_t)gain + 128U) >> 8);
                        }
                    }
                    fx_st_be32(&dw[x4], ((uint32_t)y0 << 24) | ((uint32_t)y1 << 16) | ((uint32_t)y2 << 8) | (uint32_t)y3);
                }
            }
        }
        if (dst_base != py_base) {
            if (!copyback_cb || !copyback_cb(py_base, dst_base, w, h)) {
                fx_memcpy(py_base, dst_base, (size_t)w * (size_t)h);
            }
        }
        return;
    }

    /* Scalar fallback for non-multiple-of-4 or unaligned widths */
    for (uint32_t y = 0U; y < h; y++) {
        if ((y & 127U) == 127U && yield_cb) yield_cb();
        int32_t dy = ((int32_t)y - cy) >> 2;
        uint32_t dy2 = (uint32_t)(dy * dy);
        uint8_t *py = py_base + (size_t)y * w;
        for (uint32_t x = 0U; x < w; x++) {
            int32_t yv = py[x];
            if (ga > 0) {
                s ^= s << 13; s ^= s >> 17; s ^= s << 5;
                int32_t n0 = (int32_t)((s & 0x3fU) + ((s >> 8) & 0x3fU) + ((s >> 16) & 0x3fU)) - 95;
                yv = fx_clamp_i(yv + ((n0 * (int32_t)env_ga[yv]) >> 13), 0, 255);
            }
            if (va > 0) {
                int32_t dx = ((int32_t)x - cx) >> 2;
                uint32_t rn2 = (((uint32_t)(dx * dx) + dy2) * inv_r2) >> 16;
                if (rn2 > 256U) rn2 = 256U;
                yv = (yv * (int32_t)vig_gain[rn2] + 128) >> 8;
            }
            py[x] = (uint8_t)yv;
        }
    }
}

void k10d_fx_vignette_quad(uint8_t *py_base, uint32_t w, uint32_t h,
                           uint16_t amt, k10d_fx_yield_fn yield_cb) {
    if (!py_base || amt == 0U || w < 4U || h < 4U) return;
    int32_t a = fx_clamp_i((int32_t)amt, 0, 220);
    uint32_t cw = w >> 1, ch = h >> 1;
    int32_t cx = (int32_t)(cw >> 1), cy = (int32_t)(ch >> 1);
    uint32_t r2_max = (uint32_t)(((cx >> 1) * (cx >> 1)) + ((cy >> 1) * (cy >> 1)));
    if (r2_max == 0U) r2_max = 1U;
    uint32_t inv_r2 = (1U << 24) / r2_max;
    for (uint32_t hy = 0U; hy < ch; hy++) {
        if ((hy & 63U) == 63U && yield_cb) yield_cb();
        int32_t dy = ((int32_t)hy - cy) >> 1;
        uint32_t dy2 = (uint32_t)(dy * dy);
        uint8_t *py0 = py_base + (size_t)(hy << 1) * w;
        uint8_t *py1 = py0 + w;
        for (uint32_t hx = 0U; hx < cw; hx++) {
            int32_t dx = ((int32_t)hx - cx) >> 1;
            uint32_t rn2 = (((uint32_t)(dx * dx) + dy2) * inv_r2) >> 16;
            if (rn2 > 256U) rn2 = 256U;
            uint32_t fall = (rn2 * 3U + ((rn2 * rn2) >> 8)) >> 2;
            int32_t gain = 256 - (int32_t)((fall * (uint32_t)a) >> 8);
            if (gain < 32) gain = 32;
            uint32_t x2 = hx << 1;
            py0[x2]      = (uint8_t)(((int32_t)py0[x2]      * gain + 128) >> 8);
            py0[x2 + 1U] = (uint8_t)(((int32_t)py0[x2 + 1U] * gain + 128) >> 8);
            py1[x2]      = (uint8_t)(((int32_t)py1[x2]      * gain + 128) >> 8);
            py1[x2 + 1U] = (uint8_t)(((int32_t)py1[x2 + 1U] * gain + 128) >> 8);
        }
    }
}

/* ---- 2. Darktable-Style Haze Removal (Dark Channel Prior, Halo-Free Bilinear) ---- */
static uint16_t g_fx_dehaze_grid[32 * 24];
static uint16_t g_fx_dehaze_tmp[32 * 24];

void k10d_fx_dehaze(uint8_t *py_base, uint8_t *pcb_base, uint8_t *pcr_base,
                    uint32_t w, uint32_t h, int is_420,
                    uint16_t strength, uint16_t distance,
                    k10d_fx_abort_fn abort_cb,
                    k10d_fx_yield_fn yield_cb) {
    if (!py_base || !pcb_base || !pcr_base || strength == 0U || w < 32U || h < 24U) return;
    int32_t str  = fx_clamp_i((int32_t)strength, 0, 100);
    int32_t dist = fx_clamp_i((int32_t)(distance ? distance : 60U), 10, 100);
    uint32_t cw = w >> 1;
    const uint32_t gw = 32U, gh = 24U;

    int32_t max_dark = 0, air_y = 235;
    for (uint32_t gy = 0U; gy < gh; gy++) {
        uint32_t y0 = (gy * h) / gh, y1 = ((gy + 1U) * h) / gh;
        uint32_t ystep = (y1 - y0 > 8U) ? ((y1 - y0) >> 2) : 2U;
        if (ystep < 2U) ystep = 2U;
        for (uint32_t gx = 0U; gx < gw; gx++) {
            uint32_t x0 = (gx * w) / gw, x1 = ((gx + 1U) * w) / gw;
            uint32_t xstep = (x1 - x0 > 8U) ? ((x1 - x0) >> 2) : 2U;
            if (xstep < 2U) xstep = 2U;
            int32_t dmin = 255, ysum = 0, cnt = 0;
            for (uint32_t y = y0; y < y1; y += ystep) {
                const uint8_t *py  = py_base  + (size_t)y * w;
                uint32_t cy = is_420 ? (y >> 1) : y;
                const uint8_t *pcb = pcb_base + (size_t)cy * cw;
                const uint8_t *pcr = pcr_base + (size_t)cy * cw;
                for (uint32_t x = x0; x < x1; x += xstep) {
                    int32_t Y = py[x];
                    int32_t cb = (int32_t)pcb[x >> 1] - 128;
                    int32_t cr = (int32_t)pcr[x >> 1] - 128;
                    int32_t R = fx_clamp_i(Y + ((359 * cr + 128) >> 8), 0, 255);
                    int32_t G = fx_clamp_i(Y - ((88 * cb + 183 * cr + 128) >> 8), 0, 255);
                    int32_t B = fx_clamp_i(Y + ((454 * cb + 128) >> 8), 0, 255);
                    int32_t mn = R < G ? (R < B ? R : B) : (G < B ? G : B);
                    if (mn < dmin) dmin = mn;
                    ysum += Y; cnt++;
                }
            }
            g_fx_dehaze_grid[gy * gw + gx] = (uint16_t)dmin;
            if (dmin > max_dark && cnt > 0) { max_dark = dmin; air_y = ysum / cnt; }
        }
    }
    if (air_y < 185) air_y = 185;
    if (air_y > 252) air_y = 252;

    for (int pass = 0; pass < 2; pass++) {
        for (uint32_t gy = 0U; gy < gh; gy++) {
            for (uint32_t gx = 0U; gx < gw; gx++) {
                uint32_t sum = 0U, n = 0U;
                for (int dy = -1; dy <= 1; dy++) {
                    int yy = (int)gy + dy;
                    if (yy < 0 || yy >= (int)gh) continue;
                    for (int dx = -1; dx <= 1; dx++) {
                        int xx = (int)gx + dx;
                        if (xx < 0 || xx >= (int)gw) continue;
                        sum += g_fx_dehaze_grid[(uint32_t)yy * gw + (uint32_t)xx];
                        n++;
                    }
                }
                g_fx_dehaze_tmp[gy * gw + gx] = (uint16_t)((sum + (n >> 1)) / n);
            }
        }
        for (uint32_t i = 0U; i < gw * gh; i++) g_fx_dehaze_grid[i] = g_fx_dehaze_tmp[i];
    }

    int32_t omega_q8 = (str * 230) / 100;
    int32_t t_min_q8 = 256 - (dist * 184) / 100;
    if (t_min_q8 < 72) t_min_q8 = 72;
    for (uint32_t i = 0U; i < gw * gh; i++) {
        int32_t d_norm = ((int32_t)g_fx_dehaze_grid[i] * 256) / air_y;
        if (d_norm > 256) d_norm = 256;
        int32_t t = 256 - ((omega_q8 * d_norm) >> 8);
        if (t < t_min_q8) t = t_min_q8;
        g_fx_dehaze_grid[i] = (uint16_t)(65536 / t);
    }

    uint32_t gx_max_f = (gw - 1U) * 256U;
    int fast_u32 = ((w & 7U) == 0U) &&
                   ((((uintptr_t)py_base | (uintptr_t)pcb_base | (uintptr_t)pcr_base) & 3U) == 0U);
    uint32_t gx_step4 = ((gw - 1U) * 262144U) / (w - 1U);
    uint32_t gx_step2 = ((gw - 1U) * 131072U) / (w - 1U);

    for (uint32_t y = 0U; y < h; y++) {
        if ((y & 63U) == 63U) {
            if (abort_cb && abort_cb()) return;
            if (yield_cb) yield_cb();
        }
        uint32_t gy_f = (y * (gh - 1U) * 256U) / (h - 1U);
        uint32_t gy0 = gy_f >> 8, gy1 = (gy0 + 1U < gh) ? gy0 + 1U : gy0;
        uint32_t fy = gy_f & 255U;
        int32_t row_inv[32];
        const uint16_t *gr0 = g_fx_dehaze_grid + gy0 * gw;
        const uint16_t *gr1 = g_fx_dehaze_grid + gy1 * gw;
        for (uint32_t gx = 0U; gx < gw; gx++) {
            int32_t a = (int32_t)gr0[gx];
            int32_t b = (int32_t)gr1[gx];
            row_inv[gx] = a + (((b - a) * (int32_t)fy) >> 8);
        }

        uint8_t *py = py_base + (size_t)y * w;
        int do_c = (!is_420 || ((y & 1U) == 0U));
        uint32_t cy = is_420 ? (y >> 1) : y;
        uint8_t *pcb = pcb_base + (size_t)cy * cw;
        uint8_t *pcr = pcr_base + (size_t)cy * cw;
        uint32_t gx_acc = 0U;

        if (fast_u32) {
            uint32_t *pyw  = (uint32_t *)(void *)py;
            uint32_t *pcbw = (uint32_t *)(void *)pcb;
            uint32_t *pcrw = (uint32_t *)(void *)pcr;
            uint32_t n8 = w >> 3;
            for (uint32_t i = 0U; i < n8; i++) {
                uint32_t gxf0 = gx_acc >> 8; if (gxf0 > gx_max_f) gxf0 = gx_max_f; gx_acc += gx_step4;
                uint32_t gx0 = gxf0 >> 8, gx0n = (gx0 + 1U < gw) ? gx0 + 1U : gx0;
                int32_t inv0 = row_inv[gx0] + (((row_inv[gx0n] - row_inv[gx0]) * (int32_t)(gxf0 & 255U)) >> 8);

                uint32_t gxf1 = gx_acc >> 8; if (gxf1 > gx_max_f) gxf1 = gx_max_f; gx_acc += gx_step4;
                uint32_t gx1 = gxf1 >> 8, gx1n = (gx1 + 1U < gw) ? gx1 + 1U : gx1;
                int32_t inv1 = row_inv[gx1] + (((row_inv[gx1n] - row_inv[gx1]) * (int32_t)(gxf1 & 255U)) >> 8);

                uint32_t w0 = fx_ld_be32(&pyw[i << 1]);
                int32_t y0 = fx_clamp_i(air_y + ((((int32_t)(w0 >> 24)          - air_y) * inv0) >> 8), 0, 255);
                int32_t y1 = fx_clamp_i(air_y + ((((int32_t)((w0 >> 16) & 0xffU) - air_y) * inv0) >> 8), 0, 255);
                int32_t y2 = fx_clamp_i(air_y + ((((int32_t)((w0 >> 8)  & 0xffU) - air_y) * inv0) >> 8), 0, 255);
                int32_t y3 = fx_clamp_i(air_y + ((((int32_t)(w0         & 0xffU) - air_y) * inv0) >> 8), 0, 255);
                fx_st_be32(&pyw[i << 1], ((uint32_t)y0 << 24) | ((uint32_t)y1 << 16) | ((uint32_t)y2 << 8) | (uint32_t)y3);

                uint32_t w1 = fx_ld_be32(&pyw[(i << 1) + 1U]);
                int32_t y4 = fx_clamp_i(air_y + ((((int32_t)(w1 >> 24)          - air_y) * inv1) >> 8), 0, 255);
                int32_t y5 = fx_clamp_i(air_y + ((((int32_t)((w1 >> 16) & 0xffU) - air_y) * inv1) >> 8), 0, 255);
                int32_t y6 = fx_clamp_i(air_y + ((((int32_t)((w1 >> 8)  & 0xffU) - air_y) * inv1) >> 8), 0, 255);
                int32_t y7 = fx_clamp_i(air_y + ((((int32_t)(w1         & 0xffU) - air_y) * inv1) >> 8), 0, 255);
                fx_st_be32(&pyw[(i << 1) + 1U], ((uint32_t)y4 << 24) | ((uint32_t)y5 << 16) | ((uint32_t)y6 << 8) | (uint32_t)y7);

                if (do_c) {
                    int32_t ic0 = (256 + inv0) >> 1;
                    int32_t ic1 = (256 + inv1) >> 1;
                    uint32_t wb = fx_ld_be32(&pcbw[i]);
                    int32_t b0 = fx_clamp_i(128 + ((((int32_t)(wb >> 24)          - 128) * ic0) >> 8), 0, 255);
                    int32_t b1 = fx_clamp_i(128 + ((((int32_t)((wb >> 16) & 0xffU) - 128) * ic0) >> 8), 0, 255);
                    int32_t b2 = fx_clamp_i(128 + ((((int32_t)((wb >> 8)  & 0xffU) - 128) * ic1) >> 8), 0, 255);
                    int32_t b3 = fx_clamp_i(128 + ((((int32_t)(wb         & 0xffU) - 128) * ic1) >> 8), 0, 255);
                    fx_st_be32(&pcbw[i], ((uint32_t)b0 << 24) | ((uint32_t)b1 << 16) | ((uint32_t)b2 << 8) | (uint32_t)b3);

                    uint32_t wr = fx_ld_be32(&pcrw[i]);
                    int32_t r0 = fx_clamp_i(128 + ((((int32_t)(wr >> 24)          - 128) * ic0) >> 8), 0, 255);
                    int32_t r1 = fx_clamp_i(128 + ((((int32_t)((wr >> 16) & 0xffU) - 128) * ic0) >> 8), 0, 255);
                    int32_t r2 = fx_clamp_i(128 + ((((int32_t)((wr >> 8)  & 0xffU) - 128) * ic1) >> 8), 0, 255);
                    int32_t r3 = fx_clamp_i(128 + ((((int32_t)(wr         & 0xffU) - 128) * ic1) >> 8), 0, 255);
                    fx_st_be32(&pcrw[i], ((uint32_t)r0 << 24) | ((uint32_t)r1 << 16) | ((uint32_t)r2 << 8) | (uint32_t)r3);
                }
            }
        } else {
            for (uint32_t x = 0U; x < w; x += 2U) {
                uint32_t gx_f = gx_acc >> 8;
                if (gx_f > gx_max_f) gx_f = gx_max_f;
                gx_acc += gx_step2;
                uint32_t gx0 = gx_f >> 8, gx1 = (gx0 + 1U < gw) ? gx0 + 1U : gx0;
                int32_t inv_q8 = row_inv[gx0] + (((row_inv[gx1] - row_inv[gx0]) * (int32_t)(gx_f & 255U)) >> 8);

                py[x]      = (uint8_t)fx_clamp_i(air_y + ((((int32_t)py[x]      - air_y) * inv_q8) >> 8), 0, 255);
                py[x + 1U] = (uint8_t)fx_clamp_i(air_y + ((((int32_t)py[x + 1U] - air_y) * inv_q8) >> 8), 0, 255);
                if (do_c) {
                    int32_t inv_c = (256 + inv_q8) >> 1;
                    uint32_t cx = x >> 1;
                    pcb[cx] = (uint8_t)fx_clamp_i(128 + ((((int32_t)pcb[cx] - 128) * inv_c) >> 8), 0, 255);
                    pcr[cx] = (uint8_t)fx_clamp_i(128 + ((((int32_t)pcr[cx] - 128) * inv_c) >> 8), 0, 255);
                }
            }
        }
    }
}

/* ---- 3. 90s Quartz Date Back Optical LED Imprinter ---- */
void k10d_fx_quartz_date(uint8_t *py_base, uint8_t *pcb_base, uint8_t *pcr_base,
                         uint32_t w, uint32_t h, int is_420, uint32_t ymd) {
    if (!py_base || !pcb_base || !pcr_base || ymd == 0U || w < 160U || h < 80U) return;
    static const uint8_t font[12][7] = {
        {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}, {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E},
        {0x0E,0x11,0x01,0x06,0x08,0x10,0x1F}, {0x0E,0x11,0x01,0x06,0x01,0x11,0x0E},
        {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}, {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E},
        {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}, {0x1F,0x01,0x02,0x04,0x08,0x08,0x08},
        {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}, {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C},
        {0x06,0x06,0x04,0x00,0x00,0x00,0x00}, {0x00,0x00,0x00,0x00,0x00,0x00,0x00},
    };
    uint32_t cw = w >> 1;
    uint32_t yy = (ymd / 10000U) % 100U;
    uint32_t mm = (ymd / 100U) % 100U; if (mm < 1U || mm > 12U) mm = 12U;
    uint32_t dd = ymd % 100U;          if (dd < 1U || dd > 31U) dd = 27U;
    uint8_t msg[9] = { 10, (uint8_t)(yy / 10U), (uint8_t)(yy % 10U), 11,
                       (uint8_t)(mm / 10U), (uint8_t)(mm % 10U), 11,
                       (uint8_t)(dd / 10U), (uint8_t)(dd % 10U) };
    uint32_t scale = w / 260U; if (scale < 2U) scale = 2U; if (scale > 10U) scale = 10U;
    uint32_t x0 = w - 54U * scale - scale * 8U;
    uint32_t y0 = h - 7U * scale - scale * 8U;
    for (int pass = 0; pass < 2; pass++) {
        int rad = (pass == 0) ? (int)scale : 0;
        for (uint32_t ci = 0U; ci < 9U; ci++) {
            const uint8_t *g = font[msg[ci]];
            for (uint32_t gy = 0U; gy < 7U; gy++) {
                uint8_t bits = g[gy];
                for (uint32_t gx = 0U; gx < 5U; gx++) {
                    if (!(bits & (1U << (4U - gx)))) continue;
                    int px0 = (int)(x0 + (ci * 6U + gx) * scale) - rad;
                    int py0 = (int)(y0 + gy * scale) - rad;
                    int px1 = px0 + (int)scale + 2 * rad;
                    int py1 = py0 + (int)scale + 2 * rad;
                    for (int py = py0; py < py1; py++) {
                        if (py < 0 || py >= (int)h) continue;
                        uint32_t cy = is_420 ? ((uint32_t)py >> 1) : (uint32_t)py;
                        for (int px = px0; px < px1; px++) {
                            if (px < 0 || px >= (int)w) continue;
                            uint32_t idx  = (uint32_t)py * w + (uint32_t)px;
                            uint32_t cidx = cy * cw + ((uint32_t)px >> 1);
                            if (pass == 0) {
                                py_base[idx]   = (uint8_t)fx_clamp_i(py_base[idx] + 42, 0, 255);
                                pcr_base[cidx] = (uint8_t)fx_clamp_i(pcr_base[cidx] + 48, 0, 255);
                                pcb_base[cidx] = (uint8_t)fx_clamp_i(pcb_base[cidx] - 34, 0, 255);
                            } else {
                                py_base[idx]   = (uint8_t)fx_clamp_i((py_base[idx] * 40 + 210 * 216) >> 8, 0, 255);
                                pcr_base[cidx] = (uint8_t)fx_clamp_i((pcr_base[cidx] * 40 + 232 * 216) >> 8, 0, 255);
                                pcb_base[cidx] = (uint8_t)fx_clamp_i((pcb_base[cidx] * 40 + 42 * 216) >> 8, 0, 255);
                            }
                        }
                    }
                }
            }
        }
    }
}

/* ---- 4. Anamorphic Vertical Desqueeze (In-Place Plane & Letterbox Preview) ---- */
void k10d_fx_desqueeze_plane_inplace(uint8_t *plane, uint32_t w,
                                     uint32_t src_h, uint32_t dst_h,
                                     k10d_fx_yield_fn yield_cb) {
    if (!plane || dst_h == 0U || dst_h >= src_h || w < 4U) return;
    uint32_t words = w >> 2;
    int aligned4 = (((w & 3U) == 0U) && (((uintptr_t)plane & 3U) == 0U));
    if (src_h == dst_h * 2U && aligned4) {
        for (uint32_t dy = 0U; dy < dst_h; dy++) {
            if ((dy & 127U) == 127U && yield_cb) yield_cb();
            const uint32_t *s0 = (const uint32_t *)(const void *)(plane + (size_t)(dy * 2U) * w);
            const uint32_t *s1 = (const uint32_t *)(const void *)(plane + (size_t)(dy * 2U + 1U) * w);
            uint32_t *d = (uint32_t *)(void *)(plane + (size_t)dy * w);
            for (uint32_t i = 0U; i < words; i++) {
                uint32_t a = s0[i];
                uint32_t b = s1[i];
                /* Per-byte ceiling average (a + b + 1) >> 1: byte-lane order independent! */
                d[i] = (a | b) - (((a ^ b) & 0xfefefefeU) >> 1);
            }
        }
        return;
    }
    for (uint32_t dy = 0U; dy < dst_h; dy++) {
        if ((dy & 63U) == 63U && yield_cb) yield_cb();
        uint32_t pos = (dy * src_h * 256U) / dst_h;
        uint32_t sy0 = pos >> 8;
        uint32_t sy1 = (sy0 + 1U < src_h) ? (sy0 + 1U) : (src_h - 1U);
        uint32_t f = pos & 0xffU;
        uint8_t *drow = plane + (size_t)dy * w;
        const uint8_t *s0 = plane + (size_t)sy0 * w;
        const uint8_t *s1 = plane + (size_t)sy1 * w;
        if (f < 16U) {
            if (drow != s0) fx_memcpy(drow, s0, w);
        } else if (f >= 240U) {
            if (drow != s1) fx_memcpy(drow, s1, w);
        } else if (f >= 112U && f <= 144U && aligned4) {
            const uint32_t *p0 = (const uint32_t *)(const void *)s0;
            const uint32_t *p1 = (const uint32_t *)(const void *)s1;
            uint32_t *pd = (uint32_t *)(void *)drow;
            for (uint32_t i = 0U; i < words; i++) {
                uint32_t a = p0[i];
                uint32_t b = p1[i];
                pd[i] = (a | b) - (((a ^ b) & 0xfefefefeU) >> 1);
            }
        } else {
            uint32_t w0 = 256U - f;
            for (uint32_t x = 0U; x < w; x++) {
                drow[x] = (uint8_t)(((uint32_t)s0[x] * w0 + (uint32_t)s1[x] * f + 128U) >> 8);
            }
        }
    }
}

void k10d_fx_desqueeze_letterbox(uint8_t *py_base, uint8_t *pcb_base, uint8_t *pcr_base,
                                 uint32_t w, uint32_t h, int is_420,
                                 uint8_t desq_idx, uint8_t bar_line_y) {
    if (!py_base || !pcb_base || !pcr_base || desq_idx == 0U || desq_idx > 4U || w < 16U || h < 16U) return;
    uint32_t out_h;
    if (w == 640U && h == 480U) {
        /* Exact 4:3 TFT aspect heights matching camera Layer A preview */
        static const uint16_t k_tft_h[5] = { 480U, 320U, 288U, 240U, 216U };
        out_h = k_tft_h[desq_idx];
    } else {
        static const uint16_t k_num[5] = { 100U, 75U, 67U, 56U, 50U };
        out_h = ((h * k_num[desq_idx]) / 100U) & ~1U;
    }
    if (out_h < 16U || out_h >= h) return;

    uint32_t y0   = ((h - out_h) >> 1) & ~1U;
    uint32_t half = out_h >> 1;
    uint32_t cw   = w >> 1;

    /* Y plane: top half bottom-up, bottom half top-down (zero overlap!) */
    for (int32_t dy = (int32_t)half - 1; dy >= 0; dy--) {
        uint32_t sy = ((uint32_t)dy * h) / out_h;
        fx_memcpy(py_base + (size_t)(y0 + (uint32_t)dy) * w, py_base + (size_t)sy * w, w);
    }
    for (uint32_t dy = half; dy < out_h; dy++) {
        uint32_t sy = (dy * h) / out_h;
        if (sy >= h) sy = h - 1U;
        fx_memcpy(py_base + (size_t)(y0 + dy) * w, py_base + (size_t)sy * w, w);
    }

    /* Cb/Cr planes (4:2:0 or 4:2:2) */
    uint32_t ch_src = is_420 ? (h >> 1) : h;
    uint32_t ch_out = is_420 ? (out_h >> 1) : out_h;
    uint32_t cy0    = is_420 ? (y0 >> 1) : y0;
    uint32_t chalf  = ch_out >> 1;
    for (int32_t dy = (int32_t)chalf - 1; dy >= 0; dy--) {
        uint32_t sy = ((uint32_t)dy * ch_src) / ch_out;
        fx_memcpy(pcb_base + (size_t)(cy0 + (uint32_t)dy) * cw, pcb_base + (size_t)sy * cw, cw);
        fx_memcpy(pcr_base + (size_t)(cy0 + (uint32_t)dy) * cw, pcr_base + (size_t)sy * cw, cw);
    }
    for (uint32_t dy = chalf; dy < ch_out; dy++) {
        uint32_t sy = (dy * ch_src) / ch_out;
        if (sy >= ch_src) sy = ch_src - 1U;
        fx_memcpy(pcb_base + (size_t)(cy0 + dy) * cw, pcb_base + (size_t)sy * cw, cw);
        fx_memcpy(pcr_base + (size_t)(cy0 + dy) * cw, pcr_base + (size_t)sy * cw, cw);
    }

    if (y0 > 0U) {
        fx_memset(py_base, 0U, (size_t)y0 * w);
        fx_memset(py_base + (size_t)(y0 + out_h) * w, 0U, (size_t)(h - (y0 + out_h)) * w);
        fx_memset(pcb_base, 128U, (size_t)cy0 * cw);
        fx_memset(pcr_base, 128U, (size_t)cy0 * cw);
        fx_memset(pcb_base + (size_t)(cy0 + ch_out) * cw, 128U, (size_t)(ch_src - (cy0 + ch_out)) * cw);
        fx_memset(pcr_base + (size_t)(cy0 + ch_out) * cw, 128U, (size_t)(ch_src - (cy0 + ch_out)) * cw);
        if (bar_line_y > 0U) {
            fx_memset(py_base + (size_t)(y0 - 1U) * w, bar_line_y, w);
            fx_memset(py_base + (size_t)(y0 + out_h) * w, bar_line_y, w);
        }
    }
}
