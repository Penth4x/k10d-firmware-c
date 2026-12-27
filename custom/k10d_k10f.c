/*
 * Pentax K10D On-Camera K10F v3 (.K10) Binary Film Recipe Interpreter (Slice #22)
 *
 * ZERO writable .data globals (all mutable state in SDRAM .bss).
 * Pure 32-bit integer arithmetic (zero float, zero 64-bit div) for crisp FR60 speed.
 */
#include "k10d_k10f.h"
#include "k10d_prime_media.h"
#include "k10d_rtos_bridge.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

extern uint32_t k10d_lvgl_get_layer_a_fb(void);

#define K10D_FB_CB_OFF   0x4b000U
#define K10D_FB_CR_OFF   0x5dc00U
#define K10F_B2Y_BLOCK   (18U + 18U + 216U + 4096U + 4096U + 12288U) /* 20,732 B */

static inline void mmio_wr8(uint32_t a, uint8_t v)   { *(volatile uint8_t *)(uintptr_t)a = v; }
static inline void mmio_wr16(uint32_t a, uint16_t v) { *(volatile uint16_t *)(uintptr_t)a = v; }
static inline uint8_t  mmio_rd8(uint32_t a)          { return *(volatile uint8_t *)(uintptr_t)a; }
static inline uint16_t mmio_rd16(uint32_t a)         { return *(volatile uint16_t *)(uintptr_t)a; }

static inline uint16_t rd_be16(const uint8_t *p) {
    return (uint16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}
static inline uint32_t rd_be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  | (uint32_t)p[3];
}
static inline void wr_be16(uint8_t *p, uint16_t v) {
    p[0] = (uint8_t)(v >> 8); p[1] = (uint8_t)(v & 0xffU);
}
static inline void wr_be32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)((v >> 16) & 0xffU);
    p[2] = (uint8_t)((v >> 8) & 0xffU); p[3] = (uint8_t)(v & 0xffU);
}
static inline int32_t clamp_i(int32_t v, int32_t lo, int32_t hi) {
    return (v < lo) ? lo : ((v > hi) ? hi : v);
}

/* All mutable state in .bss SDRAM */
static uint8_t         *g_k10f_buf;
static uint32_t         g_k10f_cap;
static k10d_k10f_info_t g_k10f_info;

static void append_tag(char *dst, size_t cap, const char *tag) {
    size_t len = strlen(dst);
    size_t tlen = strlen(tag);
    if (len > 0U && len + 1U + tlen < cap) {
        dst[len++] = '+';
        memcpy(dst + len, tag, tlen + 1U);
    } else if (len == 0U && tlen < cap) {
        memcpy(dst, tag, tlen + 1U);
    }
}

void k10d_k10f_clear(void) {
    int was_loaded = g_k10f_info.loaded;
    memset(&g_k10f_info, 0, sizeof(g_k10f_info));
    if (was_loaded) {
        /* Restore stock BT.601 M2 RGB->YCbCr matrix (0x40100500 & 0x40100b02), identity
         * 12-sector MCAS, and neutral HN-LUT so leaving a monochrome .K10 stock (Acros /
         * Tri-X / GR Date) never leaves subsequent color recipes stuck in B&W! */
        static const uint16_t k_yc[9] = {
            0x004dU, 0x0096U, 0x001dU,
            0x01d5U, 0x01abU, 0x0080U,
            0x0080U, 0x0195U, 0x01ebU
        };
        for (uint32_t i = 0U; i < 9U; i++) {
            mmio_wr16(0x40100500U + i * 2U, k_yc[i]);
            mmio_wr16(0x40100b02U + i * 2U, k_yc[i]);
        }
        for (uint32_t s = 0U; s < 12U; s++) {
            uint32_t base = 0x40100560U + s * 0x20U;
            for (uint32_t k = 0U; k < 9U; k++) mmio_wr16(base + k * 2U, 0U);
            mmio_wr16(base + 0x00U, 0x0400U);
            mmio_wr16(base + 0x08U, 0x0400U);
            mmio_wr16(base + 0x10U, 0x0400U);
        }
        for (uint32_t i = 0U; i < 4096U; i++) mmio_wr8(0x4010b000U + i, 0x80U);
    }
}

int k10d_k10f_is_loaded(void) {
    return g_k10f_info.loaded ? 1 : 0;
}

const k10d_k10f_info_t *k10d_k10f_get_info(void) {
    return g_k10f_info.loaded ? &g_k10f_info : NULL;
}

int k10d_k10f_load_buf(const uint8_t *buf, uint32_t len, const char *name) {
    if (!buf || len < 64U || len > K10F_MAX_BYTES) return 0;
    if (buf[0] != 0x4bU || buf[1] != 0x31U || buf[2] != 0x30U || buf[3] != 0x46U) return 0;
    if (rd_be16(buf + 4U) != 3U) return 0;

    uint16_t hdr_flags   = rd_be16(buf + 6U);
    uint16_t wb_r        = rd_be16(buf + 8U);
    uint16_t wb_b        = rd_be16(buf + 10U);
    uint16_t exposure_q8 = rd_be16(buf + 12U);
    uint16_t ob_pedestal = rd_be16(buf + 14U);
    uint16_t op_count    = rd_be16(buf + 16U);
    uint32_t b2y_off     = rd_be32(buf + 20U);
    uint32_t ops_off     = rd_be32(buf + 24U);

    if (b2y_off + K10F_B2Y_BLOCK > len) return 0;
    if (op_count > 64U || ops_off + (uint32_t)op_count * 16U > len) return 0;

    for (uint32_t i = 0U; i < op_count; i++) {
        uint32_t eo = ops_off + i * 16U;
        uint32_t poff = rd_be32(buf + eo + 8U);
        uint32_t plen = rd_be32(buf + eo + 12U);
        if (plen > 0U && (poff > len || plen > len - poff)) return 0;
    }

    if (!g_k10f_buf || g_k10f_cap < len) {
        uint32_t want = (len + 4095U) & ~4095U;
        if (want < 40960U) want = 40960U;
        if (want > K10F_MAX_BYTES) want = K10F_MAX_BYTES;
        uint8_t *nb = (uint8_t *)realloc(g_k10f_buf, want);
        if (!nb) return 0;
        g_k10f_buf = nb;
        g_k10f_cap = want;
    }
    memcpy(g_k10f_buf, buf, len);

    memset(&g_k10f_info, 0, sizeof(g_k10f_info));
    g_k10f_info.loaded      = 1U;
    g_k10f_info.op_count    = (uint8_t)op_count;
    g_k10f_info.hdr_flags   = hdr_flags;
    g_k10f_info.wb_r        = wb_r;
    g_k10f_info.wb_b        = wb_b;
    g_k10f_info.exposure_q8 = exposure_q8 ? exposure_q8 : 256U;
    g_k10f_info.ob_pedestal = ob_pedestal;
    g_k10f_info.file_len    = len;
    g_k10f_info.b2y_off     = b2y_off;
    g_k10f_info.ops_off     = ops_off;

    /* Prefer embedded recipe name in header bytes [32..63] if printable ASCII */
    int has_emb = (buf[32] >= 0x20U && buf[32] < 0x7fU);
    if (has_emb) {
        size_t i = 0U;
        while (i < 31U && buf[32U + i] >= 0x20U && buf[32U + i] < 0x7fU) {
            g_k10f_info.name[i] = (char)buf[32U + i];
            i++;
        }
        g_k10f_info.name[i] = '\0';
    } else if (name && name[0]) {
        size_t i = 0U;
        while (name[i] && i + 1U < sizeof(g_k10f_info.name)) {
            g_k10f_info.name[i] = name[i];
            i++;
        }
        g_k10f_info.name[i] = '\0';
    } else {
        memcpy(g_k10f_info.name, "CUSTOM.K10", 11U);
    }

    append_tag(g_k10f_info.summary, sizeof(g_k10f_info.summary), "B2Y");
    if (hdr_flags & K10F_HDR_MCAS_EN) append_tag(g_k10f_info.summary, sizeof(g_k10f_info.summary), "MCAS");
    for (uint32_t i = 0U; i < op_count; i++) {
        uint8_t op = g_k10f_buf[ops_off + i * 16U];
        if (op == K10F_OP_LUT3D_17)        append_tag(g_k10f_info.summary, sizeof(g_k10f_info.summary), "3DLUT");
        else if (op == K10F_OP_DCT400A)    append_tag(g_k10f_info.summary, sizeof(g_k10f_info.summary), "DCT");
        else if (op == K10F_OP_RESCON_TONE || op == K10F_OP_RESCON_444_MAT)
                                           append_tag(g_k10f_info.summary, sizeof(g_k10f_info.summary), "KAN");
        else if (op == K10F_OP_GRAIN)      append_tag(g_k10f_info.summary, sizeof(g_k10f_info.summary), "GRAIN");
        else if (op == K10F_OP_VIGNETTE)   append_tag(g_k10f_info.summary, sizeof(g_k10f_info.summary), "VIG");
        else if (op == K10F_OP_MONO_LOCK)  append_tag(g_k10f_info.summary, sizeof(g_k10f_info.summary), "MONO");
        else if (op == K10F_OP_QUARTZ_DATE)append_tag(g_k10f_info.summary, sizeof(g_k10f_info.summary), "DATE");
    }
    return 1;
}

int k10d_k10f_copy_luts(uint8_t r_out[4096], uint8_t g_out[4096], uint8_t b_out[4096]) {
    if (!g_k10f_info.loaded || !g_k10f_buf) return 0;
    const uint8_t *b2y = g_k10f_buf + g_k10f_info.b2y_off;
    /* b2y layout: CCM(18) + M2(18) + MCAS(216) + HN(4096) + C000(4096) + D000-F000(12288) */
    if (g_k10f_info.hdr_flags & K10F_HDR_GMACTL_SHARED) {
        const uint8_t *sh = b2y + 4348U;
        if (r_out) memcpy(r_out, sh, 4096U);
        if (g_out) memcpy(g_out, sh, 4096U);
        if (b_out) memcpy(b_out, sh, 4096U);
    } else {
        const uint8_t *ind = b2y + 8444U;
        if (r_out) memcpy(r_out, ind,         4096U);
        if (g_out) memcpy(g_out, ind + 4096U, 4096U);
        if (b_out) memcpy(b_out, ind + 8192U, 4096U);
    }
    return 1;
}

int k10d_k10f_get_matrices(int32_t m1_out[9], int32_t m2_out[9]) {
    if (!g_k10f_info.loaded || !g_k10f_buf) return 0;
    const uint8_t *b2y = g_k10f_buf + g_k10f_info.b2y_off;
    for (uint32_t i = 0U; i < 9U; i++) {
        uint16_t rc = rd_be16(b2y + i * 2U) & 0x0fffU;
        if (m1_out) m1_out[i] = (rc & 0x0800U) ? (int32_t)(rc | 0xfffff000U) : (int32_t)rc;
        uint16_t r2 = rd_be16(b2y + 18U + i * 2U) & 0x01ffU;
        if (m2_out) m2_out[i] = (r2 & 0x0100U) ? (int32_t)(r2 | 0xfffffe00U) : (int32_t)r2;
    }
    return 1;
}

int k10d_k10f_apply_b2y(void) {
    if (!g_k10f_info.loaded || !g_k10f_buf) return 0;
    k10d_prime_ensure_b2y_hw_inited();

    const uint8_t *p = g_k10f_buf + g_k10f_info.b2y_off;
    uint16_t flags = g_k10f_info.hdr_flags;

    if (g_k10f_info.wb_r >= 0x80U && g_k10f_info.wb_b >= 0x80U) {
        k10d_prime_set_awb_gains(g_k10f_info.wb_r, g_k10f_info.wb_b);
    }

    /* 1. 3x3 CCM (0x40100400 = 0x0100 bit8 enable + 0x40100402..412) */
    mmio_wr16(0x40100400U, 0x0100U);
    for (uint32_t i = 0U; i < 9U; i++) {
        mmio_wr16(0x40100402U + i * 2U, rd_be16(p + i * 2U));
    }
    p += 18U;

    /* 2. M2 RGB->YCbCr matrix (0x40100500..510 & 0x40100b02..b12) */
    for (uint32_t i = 0U; i < 9U; i++) {
        uint16_t v = rd_be16(p + i * 2U);
        mmio_wr16(0x40100500U + i * 2U, v);
        mmio_wr16(0x40100b02U + i * 2U, v);
    }
    p += 18U;

    /* 3. 12-Sector MCAS (0x40100560..6DF, stride 0x20, 9 u16 per sector) */
    for (uint32_t s = 0U; s < 12U; s++) {
        uint32_t base = 0x40100560U + s * 0x20U;
        if (flags & K10F_HDR_MCAS_EN) {
            for (uint32_t k = 0U; k < 9U; k++) {
                mmio_wr16(base + k * 2U, rd_be16(p + k * 2U));
            }
        } else {
            for (uint32_t k = 0U; k < 9U; k++) mmio_wr16(base + k * 2U, 0U);
            mmio_wr16(base + 0x00U, 0x0400U);
            mmio_wr16(base + 0x08U, 0x0400U);
            mmio_wr16(base + 0x10U, 0x0400U);
        }
        p += 18U;
    }

    /* 4. 4096B Highlight Neutralization LUT (0x4010B000..BFFF) */
    for (uint32_t i = 0U; i < 4096U; i++) mmio_wr8(0x4010b000U + i, p[i]);
    p += 4096U;

    /* 5. 4096B Shared Tone Curve (0x4010C000..CFFF) */
    for (uint32_t i = 0U; i < 4096U; i++) mmio_wr8(0x4010c000U + i, p[i]);
    p += 4096U;

    /* 6. 12288B Independent R/G/B Tone Curves (0x4010D000..FFFF) */
    for (uint32_t i = 0U; i < 12288U; i++) mmio_wr8(0x4010d000U + i, p[i]);

    /* 7. GMACTL 0x40100A00: bit15=en, bit11=shared C000, bit10=HN B000 */
    uint16_t gmactl = 0x8000U;
    if (flags & K10F_HDR_GMACTL_SHARED) gmactl |= 0x0800U;
    if (flags & K10F_HDR_HN_B000)       gmactl |= 0x0400U;
    mmio_wr16(0x40100a00U, gmactl);

    /* 8. Pre-program hardware YNR / 5x5 EE / 0x400A DCT banks declared in op list */
    for (uint32_t i = 0U; i < g_k10f_info.op_count; i++) {
        const uint8_t *e = g_k10f_buf + g_k10f_info.ops_off + i * 16U;
        uint8_t  op   = e[0];
        uint16_t p0   = rd_be16(e + 2U);
        uint32_t poff = rd_be32(e + 8U);
        uint32_t plen = rd_be32(e + 12U);
        if (op == K10F_OP_YNR) {
            mmio_wr16(0x40100700U, p0);
        } else if (op == K10F_OP_EE) {
            mmio_wr16(0x40100800U, 0x8003U);
            if (plen == 12U) {
                for (uint32_t k = 0U; k < 6U; k++) {
                    int16_t tv = (int16_t)rd_be16(g_k10f_buf + poff + k * 2U);
                    uint16_t mask = (k == 0U) ? 0x0ffcU : 0x03fcU;
                    mmio_wr16(0x40100802U + k * 2U, (uint16_t)((tv << 2) & mask));
                }
            }
            mmio_wr16(0x4010080eU, p0);
        } else if (op == K10F_OP_DCT400A && plen == 580U) {
            const uint8_t *dp = g_k10f_buf + poff;
            for (uint32_t k = 0U; k < 64U; k++) mmio_wr16(0x400a0100U + k * 2U, rd_be16(dp + k * 2U));
            for (uint32_t k = 0U; k < 17U; k++) mmio_wr16(0x400a0180U + k * 2U, rd_be16(dp + 128U + k * 2U));
            for (uint32_t k = 0U; k < 64U; k++) mmio_wr16(0x400a0200U + k * 2U, rd_be16(dp + 162U + k * 2U));
            for (uint32_t k = 0U; k < 64U; k++) mmio_wr16(0x400a0300U + k * 2U, rd_be16(dp + 290U + k * 2U));
            for (uint32_t k = 0U; k < 17U; k++) mmio_wr16(0x400a0380U + k * 2U, rd_be16(dp + 418U + k * 2U));
            for (uint32_t k = 0U; k < 64U; k++) mmio_wr16(0x400a0400U + k * 2U, rd_be16(dp + 452U + k * 2U));
        }
    }
    return 1;
}

/* ---- Exact 17x17x17 Integer Tetrahedral 3D LUT Evaluator (Bit-Exact with Film Lab WASM!) ---- */
static inline void lut3d_eval(const uint8_t *lut, int R, int G, int B, int *oY, int *oCb, int *oCr) {
    int r0 = R >> 4; int rf = (R == 255) ? 16 : (R & 15);
    int g0 = G >> 4; int gf = (G == 255) ? 16 : (G & 15);
    int b0 = B >> 4; int bf = (B == 255) ? 16 : (B & 15);
    const int SB = 3, SG = 51, SR = 867;
    const uint8_t *p000 = lut + r0 * SR + g0 * SG + b0 * SB;
    const uint8_t *p111 = p000 + SR + SG + SB;
    const uint8_t *pa, *pb;
    int w0, wa, wb, w1;
    if (rf >= gf) {
        if (gf >= bf)      { pa = p000 + SR; pb = pa + SG; w0 = 16 - rf; wa = rf - gf; wb = gf - bf; w1 = bf; }
        else if (rf >= bf) { pa = p000 + SR; pb = pa + SB; w0 = 16 - rf; wa = rf - bf; wb = bf - gf; w1 = gf; }
        else               { pa = p000 + SB; pb = pa + SR; w0 = 16 - bf; wa = bf - rf; wb = rf - gf; w1 = gf; }
    } else {
        if (bf > gf)       { pa = p000 + SB; pb = pa + SG; w0 = 16 - bf; wa = bf - gf; wb = gf - rf; w1 = rf; }
        else if (bf > rf)  { pa = p000 + SG; pb = pa + SB; w0 = 16 - gf; wa = gf - bf; wb = bf - rf; w1 = rf; }
        else               { pa = p000 + SG; pb = pa + SR; w0 = 16 - gf; wa = gf - rf; wb = rf - bf; w1 = bf; }
    }
    *oY  = (w0 * p000[0] + wa * pa[0] + wb * pb[0] + w1 * p111[0] + 8) >> 4;
    *oCb = (w0 * p000[1] + wa * pa[1] + wb * pb[1] + w1 * p111[1] + 8) >> 4;
    *oCr = (w0 * p000[2] + wa * pa[2] + wb * pb[2] + w1 * p111[2] + 8) >> 4;
}

/* ---- Shared Pure-Integer Analog Film FX Helpers (Zero Duplication!) ---- */
static void fx_apply_grain(uint8_t *py_base, uint32_t w, uint32_t h, uint16_t amt, uint16_t seed_id) {
    if (amt == 0U) return;
    int32_t a = clamp_i((int32_t)amt, 0, 80);
    uint32_t s = 0x51a7c0deU ^ ((uint32_t)seed_id * 0x9e3779b9U);
    if (s == 0U) s = 0x73a1b9d5U;
    for (uint32_t y = 0U; y < h; y++) {
        if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        uint8_t *py = py_base + y * w;
        for (uint32_t x = 0U; x < w; x++) {
            s ^= s << 13; s ^= s >> 17; s ^= s << 5;
            int32_t n0 = (int32_t)((s & 0x3fU) + ((s >> 8) & 0x3fU) + ((s >> 16) & 0x3fU)) - 95;
            int32_t yv = py[x];
            int32_t env = (yv * (272 - yv)) >> 7;
            if (env > 144) env = 144;
            py[x] = (uint8_t)clamp_i(yv + ((n0 * a * env) >> 13), 0, 255);
        }
    }
}

static void fx_apply_vignette(uint8_t *py_base, uint32_t w, uint32_t h, uint16_t amt) {
    if (amt == 0U) return;
    int32_t a = clamp_i((int32_t)amt, 0, 220);
    int32_t cx = (int32_t)(w >> 1), cy = (int32_t)(h >> 1);
    uint32_t r2_max = (uint32_t)(((cx >> 2) * (cx >> 2)) + ((cy >> 2) * (cy >> 2)));
    if (r2_max == 0U) r2_max = 1U;
    /* Precompute fixed-point reciprocal ONCE (eliminates 10M software divides on FR60!) */
    uint32_t inv_r2 = (1U << 24) / r2_max;
    for (uint32_t y = 0U; y < h; y++) {
        if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        int32_t dy = ((int32_t)y - cy) >> 2;
        uint32_t dy2 = (uint32_t)(dy * dy);
        uint8_t *py = py_base + y * w;
        for (uint32_t x = 0U; x < w; x++) {
            int32_t dx = ((int32_t)x - cx) >> 2;
            uint32_t rn2 = (((uint32_t)(dx * dx) + dy2) * inv_r2) >> 16;
            if (rn2 > 256U) rn2 = 256U;
            uint32_t fall = (rn2 * rn2) >> 8;
            int32_t gain = 256 - (int32_t)((fall * (uint32_t)a) >> 8);
            if (gain < 32) gain = 32;
            py[x] = (uint8_t)(((int32_t)py[x] * gain + 128) >> 8);
        }
    }
}

static void fx_apply_vignette_quad(uint8_t *py_base, uint32_t w, uint32_t h, uint16_t amt) {
    if (amt == 0U) return;
    int32_t a = clamp_i((int32_t)amt, 0, 220);
    uint32_t cw = w >> 1, ch = h >> 1;
    int32_t cx = (int32_t)(cw >> 1), cy = (int32_t)(ch >> 1);
    uint32_t r2_max = (uint32_t)(((cx >> 1) * (cx >> 1)) + ((cy >> 1) * (cy >> 1)));
    if (r2_max == 0U) r2_max = 1U;
    uint32_t inv_r2 = (1U << 24) / r2_max;
    for (uint32_t hy = 0U; hy < ch; hy++) {
        if ((hy & 63U) == 63U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        int32_t dy = ((int32_t)hy - cy) >> 1;
        uint32_t dy2 = (uint32_t)(dy * dy);
        uint8_t *py0 = py_base + (hy << 1) * w;
        uint8_t *py1 = py0 + w;
        for (uint32_t hx = 0U; hx < cw; hx++) {
            int32_t dx = ((int32_t)hx - cx) >> 1;
            uint32_t rn2 = (((uint32_t)(dx * dx) + dy2) * inv_r2) >> 16;
            if (rn2 > 256U) rn2 = 256U;
            uint32_t fall = (rn2 * rn2) >> 8;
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

static void fx_apply_quartz_date(uint8_t *py_base, uint8_t *pcb_base, uint8_t *pcr_base,
                                 uint32_t w, uint32_t h, int is_420, uint32_t ymd) {
    if (ymd == 0U || w < 160U || h < 80U) return;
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
                                py_base[idx]   = (uint8_t)clamp_i(py_base[idx] + 42, 0, 255);
                                pcr_base[cidx] = (uint8_t)clamp_i(pcr_base[cidx] + 48, 0, 255);
                                pcb_base[cidx] = (uint8_t)clamp_i(pcb_base[cidx] - 34, 0, 255);
                            } else {
                                py_base[idx]   = (uint8_t)clamp_i((py_base[idx] * 40 + 210 * 216) >> 8, 0, 255);
                                pcr_base[cidx] = (uint8_t)clamp_i((pcr_base[cidx] * 40 + 232 * 216) >> 8, 0, 255);
                                pcb_base[cidx] = (uint8_t)clamp_i((pcb_base[cidx] * 40 + 42 * 216) >> 8, 0, 255);
                            }
                        }
                    }
                }
            }
        }
    }
}

static void exec_post_ops_on_planes(uint8_t *py_base, uint8_t *pcb_base, uint8_t *pcr_base,
                                    uint32_t w, uint32_t h, int is_420, uint32_t rtc_ymd) {
    uint32_t cw = w >> 1;
    uint32_t ch = is_420 ? (h >> 1) : h;

    for (uint32_t i = 0U; i < g_k10f_info.op_count; i++) {
        const uint8_t *e = g_k10f_buf + g_k10f_info.ops_off + i * 16U;
        uint8_t  op   = e[0];
        uint16_t p0   = rd_be16(e + 2U);
        uint16_t p2   = rd_be16(e + 6U);
        uint32_t poff = rd_be32(e + 8U);
        uint32_t plen = rd_be32(e + 12U);

        if (op == K10F_OP_LUT3D_17 && plen == 17U * 17U * 17U * 3U) {
            const uint8_t *lut = g_k10f_buf + poff;
            if (is_420) {
                /* 4x faster native 320x240 TFT preview (1 tetrahedral lookup per 2x2 quad!) */
                for (uint32_t hy = 0U; hy < ch; hy++) {
                    if ((hy & 31U) == 31U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
                    uint8_t *py0 = py_base + (hy << 1) * w;
                    uint8_t *py1 = py0 + w;
                    uint8_t *pcb = pcb_base + hy * cw;
                    uint8_t *pcr = pcr_base + hy * cw;
                    for (uint32_t cx = 0U; cx < cw; cx++) {
                        int cb = (int)pcb[cx] - 128;
                        int cr = (int)pcr[cx] - 128;
                        int dr = (359 * cr + 128) >> 8;
                        int dg = (88 * cb + 183 * cr + 128) >> 8;
                        int db = (454 * cb + 128) >> 8;
                        int y0 = (int)py0[cx << 1];
                        int oy, ocb, ocr;
                        lut3d_eval(lut, clamp_i(y0 + dr, 0, 255), clamp_i(y0 - dg, 0, 255), clamp_i(y0 + db, 0, 255),
                                   &oy, &ocb, &ocr);
                        uint8_t yu = (uint8_t)oy;
                        py0[cx << 1] = yu; py0[(cx << 1) + 1U] = yu;
                        py1[cx << 1] = yu; py1[(cx << 1) + 1U] = yu;
                        pcb[cx] = (uint8_t)ocb;
                        pcr[cx] = (uint8_t)ocr;
                    }
                }
            } else {
                for (uint32_t y = 0U; y < h; y++) {
                    if ((y & 63U) == 63U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
                    uint8_t *py  = py_base + y * w;
                    uint8_t *pcb = pcb_base + y * cw;
                    uint8_t *pcr = pcr_base + y * cw;
                    for (uint32_t cx = 0U; cx < cw; cx++) {
                        int cb = (int)pcb[cx] - 128;
                        int cr = (int)pcr[cx] - 128;
                        int dr = (359 * cr + 128) >> 8;
                        int dg = (88 * cb + 183 * cr + 128) >> 8;
                        int db = (454 * cb + 128) >> 8;
                        int y0 = (int)py[cx * 2U];
                        int y1 = (int)py[cx * 2U + 1U];
                        int oy0, ocb0, ocr0, oy1, ocb1, ocr1;
                        lut3d_eval(lut, clamp_i(y0 + dr, 0, 255), clamp_i(y0 - dg, 0, 255), clamp_i(y0 + db, 0, 255),
                                   &oy0, &ocb0, &ocr0);
                        lut3d_eval(lut, clamp_i(y1 + dr, 0, 255), clamp_i(y1 - dg, 0, 255), clamp_i(y1 + db, 0, 255),
                                   &oy1, &ocb1, &ocr1);
                        py[cx * 2U]      = (uint8_t)oy0;
                        py[cx * 2U + 1U] = (uint8_t)oy1;
                        pcb[cx] = (uint8_t)((ocb0 + ocb1 + 1) >> 1);
                        pcr[cx] = (uint8_t)((ocr0 + ocr1 + 1) >> 1);
                    }
                }
            }
        } else if ((op == K10F_OP_RESCON_TONE || op == K10F_OP_RESCON_444_MAT) && (plen == 800U || plen == 1056U)) {
            /* Real-silicon Milbeaut RESCON order (verified on physical K10D silicon in Slice #20):
             *   LUT_k( clamp_0_255( (sum_j M[k][j] * x_j + 128) >> 8 ) )
             * Signed 10-bit Q8 matrix FIRST with round-half-up, THEN per-output 256-entry LUT! */
            const uint8_t *rlut = g_k10f_buf + poff;
            const uint8_t *mp = g_k10f_buf + poff + ((plen == 1056U) ? 1024U : 768U);
            int32_t mat[16];
            for (uint32_t k = 0U; k < 16U; k++) {
                int32_t w10 = (int32_t)(rd_be16(mp + k * 2U) & 0x3ffU);
                if (w10 & 0x200) w10 -= 0x400;
                mat[k] = w10;
            }
            if (is_420) {
                /* 4x faster native 320x240 TFT preview (1 matrix+LUT eval per 2x2 quad!) */
                for (uint32_t hy = 0U; hy < ch; hy++) {
                    if ((hy & 63U) == 63U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
                    uint8_t *py0 = py_base + (hy << 1) * w;
                    uint8_t *py1 = py0 + w;
                    uint8_t *pcb = pcb_base + hy * cw;
                    uint8_t *pcr = pcr_base + hy * cw;
                    for (uint32_t cx = 0U; cx < cw; cx++) {
                        uint32_t x2 = cx << 1;
                        int32_t y0 = py0[x2];
                        int32_t cb = pcb[cx];
                        int32_t cr = pcr[cx];
                        int32_t my  = clamp_i((mat[0] * y0 + mat[1] * cb + mat[2] * cr + mat[3] * 255 + 128) >> 8, 0, 255);
                        int32_t mcb = clamp_i((mat[4] * y0 + mat[5] * cb + mat[6] * cr + mat[7] * 255 + 128) >> 8, 0, 255);
                        int32_t mcr = clamp_i((mat[8] * y0 + mat[9] * cb + mat[10] * cr + mat[11] * 255 + 128) >> 8, 0, 255);
                        uint8_t oy = rlut[my];
                        py0[x2] = oy; py0[x2 + 1U] = oy;
                        py1[x2] = oy; py1[x2 + 1U] = oy;
                        pcb[cx] = rlut[256U + mcb];
                        pcr[cx] = rlut[512U + mcr];
                    }
                }
            } else {
                for (uint32_t y = 0U; y < h; y++) {
                    if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
                    uint8_t *py  = py_base + y * w;
                    uint8_t *pcb = pcb_base + y * cw;
                    uint8_t *pcr = pcr_base + y * cw;
                    for (uint32_t cx = 0U; cx < cw; cx++) {
                        int32_t y0 = py[cx * 2U];
                        int32_t y1 = py[cx * 2U + 1U];
                        int32_t cb = pcb[cx];
                        int32_t cr = pcr[cx];
                        int32_t my0 = clamp_i((mat[0] * y0 + mat[1] * cb + mat[2] * cr + mat[3] * 255 + 128) >> 8, 0, 255);
                        int32_t my1 = clamp_i((mat[0] * y1 + mat[1] * cb + mat[2] * cr + mat[3] * 255 + 128) >> 8, 0, 255);
                        py[cx * 2U]      = rlut[my0];
                        py[cx * 2U + 1U] = rlut[my1];
                        int32_t ym  = (y0 + y1) >> 1;
                        int32_t mcb = clamp_i((mat[4] * ym + mat[5] * cb + mat[6] * cr + mat[7] * 255 + 128) >> 8, 0, 255);
                        int32_t mcr = clamp_i((mat[8] * ym + mat[9] * cb + mat[10] * cr + mat[11] * 255 + 128) >> 8, 0, 255);
                        pcb[cx] = rlut[256U + mcb];
                        pcr[cx] = rlut[512U + mcr];
                    }
                }
            }
        } else if (op == K10F_OP_GRAIN && p0 > 0U) {
            fx_apply_grain(py_base, w, h, p0, p2);
        } else if (op == K10F_OP_VIGNETTE && p0 > 0U) {
            if (is_420) fx_apply_vignette_quad(py_base, w, h, p0);
            else        fx_apply_vignette(py_base, w, h, p0);
        } else if (op == K10F_OP_MONO_LOCK) {
            memset(pcb_base, 128, (size_t)cw * ch);
            memset(pcr_base, 128, (size_t)cw * ch);
        } else if (op == K10F_OP_QUARTZ_DATE) {
            uint32_t ymd = rtc_ymd ? rtc_ymd : (poff ? poff : 261227U);
            fx_apply_quartz_date(py_base, pcb_base, pcr_base, w, h, is_420, ymd);
        }
    }
}

int k10d_k10f_apply_fx_layer_a(uint16_t grain_amt, uint16_t vig_amt, uint32_t date_ymd) {
    uint8_t *py = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    if (!py) return 0;
    if (grain_amt > 0U) fx_apply_grain(py, 640U, 480U, grain_amt, 7U);
    if (vig_amt > 0U)   fx_apply_vignette_quad(py, 640U, 480U, vig_amt);
    if (date_ymd > 0U)  fx_apply_quartz_date(py, py + K10D_FB_CB_OFF, py + K10D_FB_CR_OFF, 640U, 480U, 1, date_ymd);
    k10d_layer_a_snapshot_orig();
    return 1;
}

int k10d_k10f_apply_fx_capture(uint16_t grain_amt, uint16_t vig_amt, uint32_t date_ymd) {
    uint8_t *py = NULL, *pcb = NULL, *pcr = NULL;
    uint16_t w = 0U, h = 0U;
    if (!k10d_prime_get_ycbcr_planes(&py, &pcb, &pcr, &w, &h)) return 0;
    if (grain_amt > 0U) fx_apply_grain(py, w, h, grain_amt, 7U);
    if (vig_amt > 0U)   fx_apply_vignette(py, w, h, vig_amt);
    if (date_ymd > 0U)  fx_apply_quartz_date(py, pcb, pcr, w, h, 0, date_ymd);
    return 1;
}

int k10d_k10f_run_post_ops(uint32_t rtc_ymd) {
    if (!g_k10f_info.loaded || !g_k10f_buf) return 0;
    uint8_t *py = NULL, *pcb = NULL, *pcr = NULL;
    uint16_t w = 0U, h = 0U;
    if (!k10d_prime_get_ycbcr_planes(&py, &pcb, &pcr, &w, &h)) return 0;
    exec_post_ops_on_planes(py, pcb, pcr, w, h, 0, rtc_ymd);
    return 1;
}

int k10d_k10f_apply_post_layer_a(uint32_t rtc_ymd) {
    if (!g_k10f_info.loaded || !g_k10f_buf) return 0;
    uint8_t *py = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    if (!py) return 0;
    exec_post_ops_on_planes(py, py + K10D_FB_CB_OFF, py + K10D_FB_CR_OFF, 640U, 480U, 1, rtc_ymd);
    k10d_layer_a_snapshot_orig();
    return 1;
}

/* ---- Slice #24/#25: On-Camera K10F v3 (.K10) Recipe Serializer (incl. Grain/Vig/Date!) ---- */
uint32_t k10d_k10f_serialize_hw(uint8_t *out, uint32_t cap, const char *name,
                                uint16_t wb_r, uint16_t wb_b,
                                int inherit_loaded_ops, int force_mono,
                                uint16_t extra_grain, uint16_t extra_vig, int extra_date) {
    if (!out || cap < 64U + K10F_B2Y_BLOCK + 128U) return 0U;

    uint32_t op_count = 2U; /* YNR + EE */
    uint32_t pay_total = 0U;
    int has_loaded = (inherit_loaded_ops && g_k10f_info.loaded && g_k10f_buf != NULL);
    int has_mono_op = 0, has_grain_op = 0, has_vig_op = 0, has_date_op = 0;

    if (has_loaded) {
        for (uint32_t i = 0U; i < g_k10f_info.op_count; i++) {
            const uint8_t *e = g_k10f_buf + g_k10f_info.ops_off + i * 16U;
            uint8_t op = e[0];
            if (op == K10F_OP_YNR || op == K10F_OP_EE) continue;
            if (op == K10F_OP_MONO_LOCK)   has_mono_op = 1;
            if (op == K10F_OP_GRAIN)       has_grain_op = 1;
            if (op == K10F_OP_VIGNETTE)    has_vig_op = 1;
            if (op == K10F_OP_QUARTZ_DATE) has_date_op = 1;
            op_count++;
            pay_total += rd_be32(e + 12U);
        }
    }
    if (force_mono && !has_mono_op)   op_count++;
    if (extra_grain > 0U && !has_grain_op) op_count++;
    if (extra_vig > 0U && !has_vig_op)     op_count++;
    if (extra_date && !has_date_op)        op_count++;
    if (op_count > 64U) return 0U;

    uint32_t b2y_off = 64U;
    uint32_t ops_off = b2y_off + K10F_B2Y_BLOCK;
    uint32_t pay_off = ops_off + op_count * 16U;
    uint32_t total_len = pay_off + pay_total;
    if (total_len > cap || total_len > K10F_MAX_BYTES) return 0U;

    memset(out, 0, 64U);
    uint16_t gmactl = mmio_rd16(0x40100a00U);
    int is_shared = ((gmactl & 0x0800U) != 0U) ? 1 : 0;
    uint16_t hdr_flags = K10F_HDR_HN_B000 | K10F_HDR_MCAS_EN;
    if (is_shared) hdr_flags |= K10F_HDR_GMACTL_SHARED;

    if (wb_r < 0x80U) wb_r = (has_loaded && g_k10f_info.wb_r >= 0x80U) ? g_k10f_info.wb_r : 0x01b8U;
    if (wb_b < 0x80U) wb_b = (has_loaded && g_k10f_info.wb_b >= 0x80U) ? g_k10f_info.wb_b : 0x018cU;

    /* 64-byte big-endian K10F v3 header */
    out[0] = 0x4bU; out[1] = 0x31U; out[2] = 0x30U; out[3] = 0x46U; /* "K10F" */
    wr_be16(out + 4U,  3U);
    wr_be16(out + 6U,  hdr_flags);
    wr_be16(out + 8U,  wb_r);
    wr_be16(out + 10U, wb_b);
    wr_be16(out + 12U, 256U);
    wr_be16(out + 14U, 0U);
    wr_be16(out + 16U, (uint16_t)op_count);
    wr_be16(out + 18U, 0U);
    wr_be32(out + 20U, b2y_off);
    wr_be32(out + 24U, ops_off);
    wr_be32(out + 28U, pay_off);
    if (name && name[0]) {
        for (uint32_t i = 0U; i < 31U && name[i]; i++) {
            out[32U + i] = (uint8_t)name[i];
        }
    }

    /* 20,732-byte Milbeaut M-4 B2Y hardware block */
    uint8_t *p = out + b2y_off;

    /* 1. 3x3 CCM (0x40100402..412, 12-bit signed Q8) */
    for (uint32_t i = 0U; i < 9U; i++) {
        wr_be16(p, mmio_rd16(0x40100402U + i * 2U) & 0x0fffU);
        p += 2U;
    }

    /* 2. M2 RGB->YCbCr matrix (9-bit signed Q8) */
    static const int16_t k_bt601[9] = { 77, 150, 29, -43, -85, 128, 128, -107, -21 };
    static const int16_t k_mono[9]  = { 77, 150, 29,   0,   0,   0,   0,    0,   0 };
    if (has_loaded && !force_mono) {
        memcpy(p, g_k10f_buf + g_k10f_info.b2y_off + 18U, 18U);
        p += 18U;
    } else {
        const int16_t *ms = force_mono ? k_mono : k_bt601;
        for (uint32_t i = 0U; i < 9U; i++) {
            wr_be16(p, (uint16_t)(ms[i] & 0x01ff));
            p += 2U;
        }
    }

    /* 3. 12-Sector MCAS (0x40100560..6DF, stride 0x20, 9 u16 per sector) */
    for (uint32_t s = 0U; s < 12U; s++) {
        uint32_t base = 0x40100560U + s * 0x20U;
        for (uint32_t k = 0U; k < 9U; k++) {
            wr_be16(p, mmio_rd16(base + k * 2U) & 0x3ffcU);
            p += 2U;
        }
    }

    /* 4. 4096B Highlight Neutralization LUT (0x4010B000..BFFF) */
    for (uint32_t i = 0U; i < 4096U; i++) p[i] = mmio_rd8(0x4010b000U + i);
    p += 4096U;

    /* 5. 4096B Shared Tone Curve (0x4010C000..CFFF) */
    uint8_t *sh_ptr = p;
    for (uint32_t i = 0U; i < 4096U; i++) p[i] = mmio_rd8(0x4010c000U + i);
    p += 4096U;

    /* 6. 12288B Independent R/G/B Tone Curves (0x4010D000..FFFF) */
    if (!is_shared) {
        for (uint32_t i = 0U; i < 12288U; i++) p[i] = mmio_rd8(0x4010d000U + i);
    } else {
        memcpy(p,         sh_ptr, 4096U);
        memcpy(p + 4096U, sh_ptr, 4096U);
        memcpy(p + 8192U, sh_ptr, 4096U);
    }

    /* Ops directory + rebased payloads */
    uint8_t *oe = out + ops_off;
    uint32_t cur_pay = pay_off;

    /* Op 0: YNR */
    memset(oe, 0, 16U);
    oe[0] = K10F_OP_YNR;
    wr_be16(oe + 2U, mmio_rd16(0x40100700U));
    oe += 16U;

    /* Op 1: 5x5 EE gain */
    memset(oe, 0, 16U);
    oe[0] = K10F_OP_EE;
    wr_be16(oe + 2U, mmio_rd16(0x4010080eU));
    oe += 16U;

    if (has_loaded) {
        for (uint32_t i = 0U; i < g_k10f_info.op_count; i++) {
            const uint8_t *se = g_k10f_buf + g_k10f_info.ops_off + i * 16U;
            uint8_t op = se[0];
            if (op == K10F_OP_YNR || op == K10F_OP_EE) continue;
            memcpy(oe, se, 16U);
            if (op == K10F_OP_GRAIN && extra_grain > 0U) wr_be16(oe + 2U, extra_grain);
            if (op == K10F_OP_VIGNETTE && extra_vig > 0U) wr_be16(oe + 2U, extra_vig);
            uint32_t spoff = rd_be32(se + 8U);
            uint32_t splen = rd_be32(se + 12U);
            if (splen > 0U) {
                wr_be32(oe + 8U, cur_pay);
                memcpy(out + cur_pay, g_k10f_buf + spoff, splen);
                cur_pay += splen;
            }
            oe += 16U;
        }
    }

    if (force_mono && !has_mono_op) {
        memset(oe, 0, 16U);
        oe[0] = K10F_OP_MONO_LOCK;
        oe += 16U;
    }
    if (extra_grain > 0U && !has_grain_op) {
        memset(oe, 0, 16U);
        oe[0] = K10F_OP_GRAIN;
        wr_be16(oe + 2U, extra_grain);
        wr_be16(oe + 6U, 7U);
        oe += 16U;
    }
    if (extra_vig > 0U && !has_vig_op) {
        memset(oe, 0, 16U);
        oe[0] = K10F_OP_VIGNETTE;
        wr_be16(oe + 2U, extra_vig);
        oe += 16U;
    }
    if (extra_date && !has_date_op) {
        memset(oe, 0, 16U);
        oe[0] = K10F_OP_QUARTZ_DATE;
        oe += 16U;
    }

    return total_len;
}
