/*
 * Pentax K10D On-Camera K10F v3 (.K10) Binary Film Recipe Interpreter (Slice #22)
 *
 * ZERO writable .data globals (all mutable state in SDRAM .bss).
 * Pure 32-bit integer arithmetic (zero float, zero 64-bit div) for crisp FR60 speed.
 */
#include "k10d_k10f.h"
#include "k10d_photo_lab.h"
#include "k10d_prime_media.h"
#include "k10d_rtos_bridge.h"
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

extern uint32_t k10d_lvgl_get_layer_a_fb(void);
extern uint32_t k10d_lvgl_get_layer_a_draw_fb(void);
extern uint32_t k10d_prime_get_arena_base(void);

#define K10D_FB_CB_OFF   0x4b000U
#define K10D_FB_CR_OFF   0x5dc00U
#define K10F_B2Y_BLOCK   (18U + 18U + 216U + 4096U + 4096U + 12288U) /* 20,732 B */
#define K10F_RC0_BASE    0x40020000U
#define K10F_RC1_BASE    0x400f0000U
#define K10F_ICR_RC0     0x00000457U
#define K10F_ICR_RC1     0x00000458U
#define K10F_ARENA_SCR   0x02400000U /* Idle 8 MB JPG_RAW slot before JPEG encode */

static inline void mmio_wr8(uint32_t a, uint8_t v)   { *(volatile uint8_t *)(uintptr_t)a = v; }
static inline void mmio_wr16(uint32_t a, uint16_t v) { *(volatile uint16_t *)(uintptr_t)a = v; }
static inline void mmio_wr32(uint32_t a, uint32_t v) { *(volatile uint32_t *)(uintptr_t)a = v; }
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
    if (strstr(dst, tag) != NULL) return;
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
        else if (op == K10F_OP_RESCON_TONE || op == K10F_OP_RESCON_444_MAT || op == K10F_OP_RESCON_BOOST)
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

int k10d_k10f_copy_b000(uint8_t b000_out[4096]) {
    if (!g_k10f_info.loaded || !g_k10f_buf || !b000_out) return 0;
    const uint8_t *b2y = g_k10f_buf + g_k10f_info.b2y_off;
    memcpy(b000_out, b2y + 252U, 4096U);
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

int k10d_k10f_apply_b2y_ex(int8_t ev_tenths) {
    if (!g_k10f_info.loaded || !g_k10f_buf) return 0;
    k10d_prime_ensure_b2y_hw_inited();

    static const uint16_t k_ev_q8[61] = {
          32,   34,   37,   39,   42,   45,   48,   52,   55,   59,
          64,   69,   73,   79,   84,   91,   97,  104,  111,  119,
         128,  137,  147,  158,  169,  181,  194,  208,  223,  239,
         256,
         274,  294,  315,  338,  362,  388,  416,  446,  478,  512,
         549,  588,  630,  676,  724,  776,  832,  891,  955, 1024,
        1097, 1176, 1261, 1351, 1448, 1552, 1663, 1783, 1911, 2048
    };
    int evi = (int)ev_tenths + 30;
    if (evi < 0) evi = 0; else if (evi > 60) evi = 60;
    uint32_t exp_q8 = ((uint32_t)(g_k10f_info.exposure_q8 ? g_k10f_info.exposure_q8 : 256U)
                       * (uint32_t)k_ev_q8[evi]) >> 8;
    if (exp_q8 < 32U) exp_q8 = 32U;
    if (exp_q8 > 2048U) exp_q8 = 2048U;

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

    /* 2. M2 RGB->YCbCr matrix (0x40100500..510 & 0x40100b02..b12) + 0x40100b00=0x8000 enable! */
    for (uint32_t i = 0U; i < 9U; i++) {
        uint16_t v = rd_be16(p + i * 2U);
        mmio_wr16(0x40100500U + i * 2U, v);
        mmio_wr16(0x40100b02U + i * 2U, v);
    }
    mmio_wr16(0x40100b00U, 0x8000U);
    mmio_wr16(0x40100c00U, 0x0800U);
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

    /* 5. 4096B Shared Tone Curve (0x4010C000..CFFF) with hardware EV gain pre-composed! */
    for (uint32_t i = 0U; i < 4096U; i++) {
        uint32_t si = (i * exp_q8) >> 8;
        if (si > 4095U) si = 4095U;
        mmio_wr8(0x4010c000U + i, p[si]);
    }
    p += 4096U;

    /* 6. GMACTL 0x40100A00: Real-silicon verified -- bit 11 (0x0800) MUST stay set to enable
     * the 0x4010C000 gamma LUT (0x8000 without bit 11 bypasses gamma completely on PRIME!). */
    mmio_wr16(0x40100a00U, 0x8800U);
    mmio_wr16(0x40100800U, 0x0000U);

    /* 7. Pre-program hardware YNR / 0x400A DCT banks declared in op list
     * (keep 0x40100800=0x0000 until Stock ROM 0x40103000/4000/5000 edge LUTs are loaded). */
    for (uint32_t i = 0U; i < g_k10f_info.op_count; i++) {
        const uint8_t *e = g_k10f_buf + g_k10f_info.ops_off + i * 16U;
        uint8_t  op   = e[0];
        uint16_t p0   = rd_be16(e + 2U);
        uint32_t poff = rd_be32(e + 8U);
        uint32_t plen = rd_be32(e + 12U);
        if (op == K10F_OP_YNR) {
            mmio_wr16(0x40100700U, p0);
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

int k10d_k10f_apply_b2y(void) {
    return k10d_k10f_apply_b2y_ex(0);
}

int k10d_k10f_apply_b2y_dev(const k10d_lab_dev_t *dev) {
    if (!dev) return k10d_k10f_apply_b2y();
    if (!k10d_k10f_apply_b2y_ex(dev->exp_ev_tenths)) return 0;
    int has_tone = (dev->black_pt != 0 || dev->shadows != 0 || dev->contrast != 0 ||
                    dev->brilliance != 0 || dev->split_sh != 0 || dev->split_hi != 0);
    if (has_tone || dev->highlights != 0) {
        uint8_t *buf = (uint8_t *)malloc(12288U);
        if (buf) {
            if (dev->highlights != 0) {
                k10d_lab_build_b000_lut(buf, dev->highlights, dev->exp_ev_tenths);
                for (uint32_t i = 0U; i < 4096U; i++) {
                    uint32_t cur = *(const volatile uint8_t *)(uintptr_t)(0x4010b000U + i);
                    uint32_t v = (cur * (uint32_t)buf[i] + 64U) >> 7;
                    if (v < 1U) v = 1U;
                    if (v > 255U) v = 255U;
                    mmio_wr8(0x4010b000U + i, (uint8_t)v);
                }
            }
            if (has_tone) {
                uint8_t *lr = buf, *lg = buf + 4096U, *lb = buf + 8192U;
                for (uint32_t i = 0U; i < 4096U; i++) {
                    uint8_t v = *(const volatile uint8_t *)(uintptr_t)(0x4010c000U + i);
                    lr[i] = v; lg[i] = v; lb[i] = v;
                }
                k10d_lab_dev_t td = *dev;
                td.highlights = 0;
                k10d_lab_apply_tone_to_luts(lr, lg, lb, &td);
                int use_indep = (dev->split_sh != 0 || dev->split_hi != 0);
                for (uint32_t i = 0U; i < 4096U; i++) {
                    mmio_wr8(0x4010c000U + i, lg[i]);
                    if (use_indep) {
                        mmio_wr8(0x4010d000U + i, lr[i]);
                        mmio_wr8(0x4010e000U + i, lg[i]);
                        mmio_wr8(0x4010f000U + i, lb[i]);
                    }
                }
            }
            free(buf);
        }
    }
    /* Apply user Vibrance/Saturation MCAS overlay on top of .K10 if non-zero */
    if (dev->vibrance != 0 || dev->saturation != 0) {
        int32_t vib = clamp_i(dev->vibrance, -10, 25);
        int32_t sat = clamp_i(dev->saturation, -20, 25);
        static const uint8_t k_swt[12] = { 80, 45, 45, 75, 100, 100, 100, 100, 100, 95, 85, 75 };
        for (uint32_t s = 0U; s < 12U; s++) {
            uint32_t base = 0x40100560U + s * 0x20U;
            int32_t off = clamp_i(-(((vib * (int32_t)k_swt[s] * 14) / 100) + ((sat * 34) / 10)), -320, 220) & ~3;
            int32_t diag = (1024 - 2 * off) & ~3;
            uint16_t d_reg = (uint16_t)((uint16_t)diag & 0x3ffcU);
            uint16_t o_reg = (uint16_t)((uint16_t)off & 0x3ffcU);
            mmio_wr16(base + 0x00U, d_reg); mmio_wr16(base + 0x02U, o_reg); mmio_wr16(base + 0x04U, o_reg);
            mmio_wr16(base + 0x06U, o_reg); mmio_wr16(base + 0x08U, d_reg); mmio_wr16(base + 0x0aU, o_reg);
            mmio_wr16(base + 0x0cU, o_reg); mmio_wr16(base + 0x0eU, o_reg); mmio_wr16(base + 0x10U, d_reg);
        }
    }
    return 1;
}

int k10d_k10f_apply_b2y_tone(int8_t ev_tenths, int8_t black_pt, int8_t highlights,
                             int8_t shadows, int8_t contrast, int8_t split_sh, int8_t split_hi) {
    k10d_lab_dev_t d;
    k10d_lab_default_dev(&d);
    d.exp_ev_tenths = ev_tenths;
    d.black_pt = black_pt; d.highlights = highlights;
    d.shadows = shadows;   d.contrast = contrast;
    d.split_sh = split_sh; d.split_hi = split_hi;
    return k10d_k10f_apply_b2y_dev(&d);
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

/* ---- Slice #72b: 4x-Unrolled 32-bit SDRAM memset (avoids byte-by-byte memset on uncached FR60 SDRAM!) ---- */
static void k10f_fast_memset_u32(void *dst, uint8_t val, size_t n) {
    if ((((uintptr_t)dst) & 3U) == 0U && n >= 16U) {
        uint32_t v = (uint32_t)val;
        v |= (v << 8);
        v |= (v << 16);
        uint32_t *d = (uint32_t *)dst;
        size_t nw = n >> 2;
        while (nw >= 4U) {
            d[0] = v; d[1] = v; d[2] = v; d[3] = v;
            d += 4; nw -= 4U;
        }
        while (nw--) *d++ = v;
        size_t rem = n & 3U;
        if (rem) {
            uint8_t *db = (uint8_t *)d;
            while (rem--) *db++ = val;
        }
        return;
    }
    memset(dst, val, n);
}

/* ---- Shared Pure-Integer Analog Film FX Helpers (Slice #76: Tight -O2 Row Kernels + SRAM LUTs + Dual-RESCON Copyback!) ---- */
static __attribute__((noinline, optimize("O2"))) uint32_t
fx_row_grain_vig_u32(const uint32_t *sw, uint32_t *dw, uint32_t nw,
                     const uint16_t *env_ga, const uint16_t *vig_gain,
                     uint32_t s, uint32_t p_acc, int32_t p_step, int32_t p_step2) {
    for (uint32_t x4 = 0U; x4 < nw; x4++) {
        uint32_t w4 = sw[x4];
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
        dw[x4] = ((uint32_t)t0 << 24) | ((uint32_t)t1 << 16) | ((uint32_t)t2 << 8) | (uint32_t)t3;
    }
    return s;
}

static __attribute__((noinline, optimize("O2"))) uint32_t
fx_row_grain_u32(const uint32_t *sw, uint32_t *dw, uint32_t nw,
                 const uint16_t *env_ga, uint32_t s) {
    for (uint32_t x4 = 0U; x4 < nw; x4++) {
        uint32_t w4 = sw[x4];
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

        dw[x4] = ((uint32_t)t0 << 24) | ((uint32_t)t1 << 16) | ((uint32_t)t2 << 8) | (uint32_t)t3;
    }
    return s;
}

static __attribute__((noinline, optimize("O2"))) void
fx_row_vig_u32(const uint32_t *sw, uint32_t *dw, uint32_t nw,
               const uint16_t *vig_gain, uint32_t p_acc, int32_t p_step, int32_t p_step2) {
    for (uint32_t x4 = 0U; x4 < nw; x4++) {
        uint32_t w4 = sw[x4];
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
            dw[x4] = (y0 << 24) | (y1 << 16) | (y2 << 8) | y3;
        } else {
            dw[x4] = w4;
        }
    }
}

static void fx_apply_grain_vig_u32(uint8_t *py_base, uint32_t w, uint32_t h,
                                   uint16_t grain_amt, uint16_t seed_id, uint16_t vig_amt) {
    if (grain_amt == 0U && vig_amt == 0U) return;
    int32_t ga = clamp_i((int32_t)grain_amt, 0, 80);
    int32_t va = clamp_i((int32_t)vig_amt, 0, 220);
    uint32_t s = 0x51a7c0deU ^ ((uint32_t)seed_id * 0x9e3779b9U);
    if (s == 0U) s = 0x73a1b9d5U;

    int32_t cx = (int32_t)(w >> 1), cy = (int32_t)(h >> 1);
    uint32_t r2_max = (uint32_t)(((cx >> 2) * (cx >> 2)) + ((cy >> 2) * (cy >> 2)));
    if (r2_max == 0U) r2_max = 1U;
    uint32_t inv_r2 = (1U << 24) / r2_max;

    /* Precompute 100% bit-exact 16-bit LUTs on the UI task's zero-wait-state on-chip SRAM stack
     * (1,026 B total — zero SDRAM read-buffer thrashing!). */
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
            /* Slice #77g: Smooth optical 75% r^2 + 25% r^4 falloff (clearly visible vs old r^4!) */
            uint32_t fall = (r * 3U + ((r * r) >> 8)) >> 2;
            int32_t g = 256 - (int32_t)((fall * (uint32_t)va) >> 8);
            if (g < 32) g = 32;
            vig_gain[r] = (uint16_t)g;
        }
    }

    uint32_t stage_max = 0U;
    uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_max);
    size_t plane_sz = (size_t)w * (size_t)h;
    int use_out = (stage && stage_max >= plane_sz && ((w & 3U) == 0U) &&
                   (((uintptr_t)py_base | (uintptr_t)stage) & 3U) == 0U);
    uint32_t nw = w >> 2;

    if (use_out) {
        int32_t dx_init = -(cx >> 2);
        int exact_dx = ((cx & 3) == 0);
        uint32_t dx0_sq = (uint32_t)(dx_init * dx_init);
        int32_t p_step0 = (dx_init + dx_init + 1) * (int32_t)inv_r2;
        int32_t p_step2 = (int32_t)(inv_r2 << 1);
        if (ga > 0 && va > 0 && exact_dx) {
            for (uint32_t y = 0U; y < h; y++) {
                if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
                int32_t dy = ((int32_t)y - cy) >> 2;
                uint32_t p_acc0 = (dx0_sq + (uint32_t)(dy * dy)) * inv_r2;
                s = fx_row_grain_vig_u32((const uint32_t *)(const void *)(py_base + (size_t)y * w),
                                         (uint32_t *)(void *)(stage + (size_t)y * w),
                                         nw, env_ga, vig_gain, s, p_acc0, p_step0, p_step2);
            }
        } else if (ga > 0 && va == 0) {
            for (uint32_t y = 0U; y < h; y++) {
                if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
                s = fx_row_grain_u32((const uint32_t *)(const void *)(py_base + (size_t)y * w),
                                     (uint32_t *)(void *)(stage + (size_t)y * w),
                                     nw, env_ga, s);
            }
        } else if (ga == 0 && va > 0 && exact_dx) {
            for (uint32_t y = 0U; y < h; y++) {
                if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
                int32_t dy = ((int32_t)y - cy) >> 2;
                uint32_t p_acc0 = (dx0_sq + (uint32_t)(dy * dy)) * inv_r2;
                fx_row_vig_u32((const uint32_t *)(const void *)(py_base + (size_t)y * w),
                               (uint32_t *)(void *)(stage + (size_t)y * w),
                               nw, vig_gain, p_acc0, p_step0, p_step2);
            }
        } else {
            for (uint32_t y = 0U; y < h; y++) {
                if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
                int32_t dy = ((int32_t)y - cy) >> 2;
                uint32_t dy2 = (uint32_t)(dy * dy);
                const uint32_t *sw = (const uint32_t *)(const void *)(py_base + (size_t)y * w);
                uint32_t *dw = (uint32_t *)(void *)(stage + (size_t)y * w);
                for (uint32_t x4 = 0U; x4 < nw; x4++) {
                    uint32_t w4 = sw[x4];
                    int32_t y0 = (int32_t)(w4 >> 24);
                    int32_t y1 = (int32_t)((w4 >> 16) & 0xffU);
                    int32_t y2 = (int32_t)((w4 >> 8) & 0xffU);
                    int32_t y3 = (int32_t)(w4 & 0xffU);
                    if (ga > 0) {
                        s ^= s << 13; s ^= s >> 17; s ^= s << 5;
                        int16_t n0 = (int16_t)((int32_t)((s & 0x3fU) + ((s >> 6) & 0x3fU) + ((s >> 12) & 0x3fU)) - 95);
                        int16_t n1 = (int16_t)((int32_t)(((s >> 14) & 0x3fU) + ((s >> 20) & 0x3fU) + (s >> 26)) - 95);
                        y0 = clamp_i(y0 + (((int32_t)n0 * (int32_t)(int16_t)env_ga[y0]) >> 13), 0, 255);
                        y1 = clamp_i(y1 + (((int32_t)n1 * (int32_t)(int16_t)env_ga[y1]) >> 13), 0, 255);
                        s ^= s << 13; s ^= s >> 17; s ^= s << 5;
                        int16_t n2 = (int16_t)((int32_t)((s & 0x3fU) + ((s >> 6) & 0x3fU) + ((s >> 12) & 0x3fU)) - 95);
                        int16_t n3 = (int16_t)((int32_t)(((s >> 14) & 0x3fU) + ((s >> 20) & 0x3fU) + (s >> 26)) - 95);
                        y2 = clamp_i(y2 + (((int32_t)n2 * (int32_t)(int16_t)env_ga[y2]) >> 13), 0, 255);
                        y3 = clamp_i(y3 + (((int32_t)n3 * (int32_t)(int16_t)env_ga[y3]) >> 13), 0, 255);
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
                    dw[x4] = ((uint32_t)y0 << 24) | ((uint32_t)y1 << 16) | ((uint32_t)y2 << 8) | (uint32_t)y3;
                }
            }
        }
        /* Dual-RESCON 1:1 hardware DMA copy-back (top half RC0 || bottom half RC1 = ~167 ms vs ~450 ms CPU memcpy!) */
        uint32_t half_h = h >> 1;
        size_t half_sz = (size_t)w * (size_t)half_h;
        if ((w & 15U) == 0U && (h & 1U) == 0U && half_h >= 16U && (half_sz & 15U) == 0U &&
            (((uintptr_t)py_base | (uintptr_t)stage) & 15U) == 0U &&
            k10d_lab_rc_resize_dual((uint32_t)(uintptr_t)stage, (uint32_t)(uintptr_t)py_base,
                                    (uint32_t)(uintptr_t)(stage + half_sz), (uint32_t)(uintptr_t)(py_base + half_sz),
                                    (uint16_t)w, (uint16_t)half_h, (uint16_t)w,
                                    (uint16_t)w, (uint16_t)half_h, (uint16_t)w)) {
            return;
        }
        k10d_lab_fast_memcpy_u32(py_base, stage, plane_sz);
        return;
    }

    /* Fallback for small/unaligned buffers (e.g., Layer A 640x480 preview) */
    for (uint32_t y = 0U; y < h; y++) {
        if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        int32_t dy = ((int32_t)y - cy) >> 2;
        uint32_t dy2 = (uint32_t)(dy * dy);
        uint8_t *py = py_base + y * w;
        for (uint32_t x = 0U; x < w; x++) {
            int32_t yv = py[x];
            if (ga > 0) {
                s ^= s << 13; s ^= s >> 17; s ^= s << 5;
                int32_t n0 = (int32_t)((s & 0x3fU) + ((s >> 8) & 0x3fU) + ((s >> 16) & 0x3fU)) - 95;
                int32_t env = (yv * (272 - yv)) >> 7;
                if (env > 144) env = 144;
                yv = clamp_i(yv + ((n0 * ga * env) >> 13), 0, 255);
            }
            if (va > 0) {
                int32_t dx = ((int32_t)x - cx) >> 2;
                uint32_t rn2 = (((uint32_t)(dx * dx) + dy2) * inv_r2) >> 16;
                if (rn2 > 256U) rn2 = 256U;
                uint32_t fall = (rn2 * rn2) >> 8;
                int32_t gain = 256 - (int32_t)((fall * (uint32_t)va) >> 8);
                if (gain < 32) gain = 32;
                yv = (yv * gain + 128) >> 8;
            }
            py[x] = (uint8_t)yv;
        }
    }
}

static void fx_apply_grain(uint8_t *py_base, uint32_t w, uint32_t h, uint16_t amt, uint16_t seed_id) {
    fx_apply_grain_vig_u32(py_base, w, h, amt, seed_id, 0U);
}

static void fx_apply_vignette(uint8_t *py_base, uint32_t w, uint32_t h, uint16_t amt) {
    fx_apply_grain_vig_u32(py_base, w, h, 0U, 0U, amt);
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
            /* Slice #77g: Smooth optical 75% r^2 + 25% r^4 falloff (clearly visible vs old r^4!) */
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

/* ---- Slice #77g: Darktable-Style Haze Removal (Dark Channel Prior, Halo-Free Bilinear) ---- */
static uint16_t g_dehaze_grid[32 * 24];
static uint16_t g_dehaze_tmp[32 * 24];

static void fx_apply_dehaze(uint8_t *py_base, uint8_t *pcb_base, uint8_t *pcr_base,
                            uint32_t w, uint32_t h, int is_420,
                            uint16_t strength, uint16_t distance) {
    if (!py_base || !pcb_base || !pcr_base || strength == 0U || w < 32U || h < 24U) return;
    int32_t str  = clamp_i((int32_t)strength, 0, 100);
    int32_t dist = clamp_i((int32_t)(distance ? distance : 60U), 10, 100);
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
                    int32_t R = clamp_i(Y + ((359 * cr + 128) >> 8), 0, 255);
                    int32_t G = clamp_i(Y - ((88 * cb + 183 * cr + 128) >> 8), 0, 255);
                    int32_t B = clamp_i(Y + ((454 * cb + 128) >> 8), 0, 255);
                    int32_t mn = R < G ? (R < B ? R : B) : (G < B ? G : B);
                    if (mn < dmin) dmin = mn;
                    ysum += Y; cnt++;
                }
            }
            g_dehaze_grid[gy * gw + gx] = (uint16_t)dmin;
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
                        sum += g_dehaze_grid[(uint32_t)yy * gw + (uint32_t)xx];
                        n++;
                    }
                }
                g_dehaze_tmp[gy * gw + gx] = (uint16_t)((sum + (n >> 1)) / n);
            }
        }
        memcpy(g_dehaze_grid, g_dehaze_tmp, sizeof(g_dehaze_grid));
    }

    int32_t omega_q8 = (str * 230) / 100;
    int32_t t_min_q8 = 256 - (dist * 184) / 100;
    if (t_min_q8 < 72) t_min_q8 = 72;
    for (uint32_t i = 0U; i < gw * gh; i++) {
        int32_t d_norm = ((int32_t)g_dehaze_grid[i] * 256) / air_y;
        if (d_norm > 256) d_norm = 256;
        int32_t t = 256 - ((omega_q8 * d_norm) >> 8);
        if (t < t_min_q8) t = t_min_q8;
        /* Precompute reciprocal inv_t_q8 = (256 * 256) / t so per-pixel loop has ZERO divides! */
        g_dehaze_grid[i] = (uint16_t)(65536 / t);
    }

    uint32_t gx_max_f = (gw - 1U) * 256U;
    int fast_u32 = ((w & 7U) == 0U) &&
                   ((((uintptr_t)py_base | (uintptr_t)pcb_base | (uintptr_t)pcr_base) & 3U) == 0U);
    uint32_t gx_step4 = ((gw - 1U) * 262144U) / (w - 1U); /* Q16 step per 4 luma px */
    uint32_t gx_step2 = ((gw - 1U) * 131072U) / (w - 1U); /* Q16 step per 2 luma px */

    for (uint32_t y = 0U; y < h; y++) {
        if ((y & 63U) == 63U) {
            if (k10d_ui_abort_requested()) return;
            if (k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        }
        uint32_t gy_f = (y * (gh - 1U) * 256U) / (h - 1U);
        uint32_t gy0 = gy_f >> 8, gy1 = (gy0 + 1U < gh) ? gy0 + 1U : gy0;
        uint32_t fy = gy_f & 255U;
        int32_t row_inv[32];
        const uint16_t *gr0 = g_dehaze_grid + gy0 * gw;
        const uint16_t *gr1 = g_dehaze_grid + gy1 * gw;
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

                uint32_t w0 = pyw[i << 1];
                int32_t y0 = clamp_i(air_y + ((((int32_t)(w0 >> 24)          - air_y) * inv0) >> 8), 0, 255);
                int32_t y1 = clamp_i(air_y + ((((int32_t)((w0 >> 16) & 0xffU) - air_y) * inv0) >> 8), 0, 255);
                int32_t y2 = clamp_i(air_y + ((((int32_t)((w0 >> 8)  & 0xffU) - air_y) * inv0) >> 8), 0, 255);
                int32_t y3 = clamp_i(air_y + ((((int32_t)(w0         & 0xffU) - air_y) * inv0) >> 8), 0, 255);
                pyw[i << 1] = ((uint32_t)y0 << 24) | ((uint32_t)y1 << 16) | ((uint32_t)y2 << 8) | (uint32_t)y3;

                uint32_t w1 = pyw[(i << 1) + 1U];
                int32_t y4 = clamp_i(air_y + ((((int32_t)(w1 >> 24)          - air_y) * inv1) >> 8), 0, 255);
                int32_t y5 = clamp_i(air_y + ((((int32_t)((w1 >> 16) & 0xffU) - air_y) * inv1) >> 8), 0, 255);
                int32_t y6 = clamp_i(air_y + ((((int32_t)((w1 >> 8)  & 0xffU) - air_y) * inv1) >> 8), 0, 255);
                int32_t y7 = clamp_i(air_y + ((((int32_t)(w1         & 0xffU) - air_y) * inv1) >> 8), 0, 255);
                pyw[(i << 1) + 1U] = ((uint32_t)y4 << 24) | ((uint32_t)y5 << 16) | ((uint32_t)y6 << 8) | (uint32_t)y7;

                if (do_c) {
                    int32_t ic0 = (256 + inv0) >> 1;
                    int32_t ic1 = (256 + inv1) >> 1;
                    uint32_t wb = pcbw[i];
                    int32_t b0 = clamp_i(128 + ((((int32_t)(wb >> 24)          - 128) * ic0) >> 8), 0, 255);
                    int32_t b1 = clamp_i(128 + ((((int32_t)((wb >> 16) & 0xffU) - 128) * ic0) >> 8), 0, 255);
                    int32_t b2 = clamp_i(128 + ((((int32_t)((wb >> 8)  & 0xffU) - 128) * ic1) >> 8), 0, 255);
                    int32_t b3 = clamp_i(128 + ((((int32_t)(wb         & 0xffU) - 128) * ic1) >> 8), 0, 255);
                    pcbw[i] = ((uint32_t)b0 << 24) | ((uint32_t)b1 << 16) | ((uint32_t)b2 << 8) | (uint32_t)b3;

                    uint32_t wr = pcrw[i];
                    int32_t r0 = clamp_i(128 + ((((int32_t)(wr >> 24)          - 128) * ic0) >> 8), 0, 255);
                    int32_t r1 = clamp_i(128 + ((((int32_t)((wr >> 16) & 0xffU) - 128) * ic0) >> 8), 0, 255);
                    int32_t r2 = clamp_i(128 + ((((int32_t)((wr >> 8)  & 0xffU) - 128) * ic1) >> 8), 0, 255);
                    int32_t r3 = clamp_i(128 + ((((int32_t)(wr         & 0xffU) - 128) * ic1) >> 8), 0, 255);
                    pcrw[i] = ((uint32_t)r0 << 24) | ((uint32_t)r1 << 16) | ((uint32_t)r2 << 8) | (uint32_t)r3;
                }
            }
        } else {
            for (uint32_t x = 0U; x < w; x += 2U) {
                uint32_t gx_f = gx_acc >> 8;
                if (gx_f > gx_max_f) gx_f = gx_max_f;
                gx_acc += gx_step2;
                uint32_t gx0 = gx_f >> 8, gx1 = (gx0 + 1U < gw) ? gx0 + 1U : gx0;
                int32_t inv_q8 = row_inv[gx0] + (((row_inv[gx1] - row_inv[gx0]) * (int32_t)(gx_f & 255U)) >> 8);

                py[x]      = (uint8_t)clamp_i(air_y + (((int32_t)py[x]      - air_y) * inv_q8 >> 8), 0, 255);
                py[x + 1U] = (uint8_t)clamp_i(air_y + (((int32_t)py[x + 1U] - air_y) * inv_q8 >> 8), 0, 255);
                if (do_c) {
                    int32_t inv_c = (256 + inv_q8) >> 1;
                    uint32_t cx = x >> 1;
                    pcb[cx] = (uint8_t)clamp_i(128 + ((((int32_t)pcb[cx] - 128) * inv_c) >> 8), 0, 255);
                    pcr[cx] = (uint8_t)clamp_i(128 + ((((int32_t)pcr[cx] - 128) * inv_c) >> 8), 0, 255);
                }
            }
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

/* ---- Silicon-Exact Hardware Dual-RESCON (0x40020000 + 0x400F0000) 4:4:4 Engine ----
 * Verified 0-LSB against physical Pentax K10D silicon (Slices #20/#50), qemu-frn
 * k10d_imgproc.c, and K10D Film Lab prime_isp_core.c (stage_rescon_up444 / 444_mat /
 * boost_444 / dn422). Reuses the idle 8 MB JPG_RAW arena slot before JPEG encode. */
static uint8_t  g_rescon_hw_state;      /* .bss: 0=untested, 1=HW verified, 2=HW failed */
static uint32_t g_rescon_hw_miss_count; /* .bss: visible HW miss counter (zero silent SW fallbacks!) */

uint32_t k10d_k10f_get_hw_miss_count(void) {
    return g_rescon_hw_miss_count;
}

static void k10f_rc_program(uint32_t rc, uint16_t w, uint16_t h,
                            const uint32_t in_va[4], const uint32_t out_va[4]) {
    mmio_wr16(rc + 0x1ffcU, 0x0000U);
    mmio_wr16(rc + 0x0010U, 0x0000U);
    mmio_wr16(rc + 0x1000U, 0x0000U);
    mmio_wr16(rc + 0x0000U, 0x0000U);
    mmio_wr16(rc + 0x1ffeU, 0x8000U);
    mmio_wr16(rc + 0x000eU, 0x0008U);

    mmio_wr16(rc + 0x1000U, 0x006cU);
    mmio_wr16(rc + 0x0000U, 0x0007U);
    mmio_wr16(rc + 0x1030U, w & 0x7ff0U);
    mmio_wr16(rc + 0x1034U, 0U);
    mmio_wr16(rc + 0x1032U, w & 0x1ff0U);
    mmio_wr16(rc + 0x1036U, 0U);
    for (int k = 0; k < 4; k++) {
        mmio_wr32(rc + 0x1008U + (uint32_t)k * 8U, out_va[k] & 0x3ffffff0U);
        mmio_wr32(rc + 0x100cU + (uint32_t)k * 8U, in_va[k]  & 0x3ffffff0U);
    }
    mmio_wr16(rc + 0x0002U, 0U);
    mmio_wr16(rc + 0x0004U, 0U);
    mmio_wr16(rc + 0x0006U, h);
    mmio_wr16(rc + 0x0008U, w);
    mmio_wr16(rc + 0x000aU, 0x0100U);
    mmio_wr16(rc + 0x000cU, 0x0100U);
    mmio_wr16(rc + 0x0016U, 0x4567U);
    mmio_wr16(rc + 0x0028U, 0U);
    mmio_wr16(rc + 0x0020U, 0U);
    mmio_wr16(rc + 0x0022U, 0U);
    mmio_wr16(rc + 0x0024U, 0U);
    mmio_wr16(rc + 0x0026U, 0U);
    mmio_wr16(rc + 0x0030U, 0U);
    mmio_wr16(rc + 0x0032U, 0U);
    mmio_wr16(rc + 0x0034U, 0U);
    mmio_wr16(rc + 0x0036U, 0U);
    mmio_wr16(rc + 0x0058U, 0U);
    mmio_wr16(rc + 0x1004U, 0x0123U);
}

static void k10f_rc_load_block(uint32_t rc, const uint8_t *blk, uint32_t blen) {
    uint32_t lut_n = (blen == 1056U) ? 1024U : 768U;
    for (uint32_t i = 0U; i < lut_n; i++) {
        mmio_wr8(rc + 0x400U + i, blk[i]);
    }
    if (lut_n == 768U) {
        for (uint32_t i = 0U; i < 256U; i++) mmio_wr8(rc + 0x700U + i, (uint8_t)i);
    }
    const uint8_t *mp = blk + lut_n;
    for (uint32_t k = 0U; k < 16U; k++) {
        mmio_wr16(rc + 0x38U + k * 2U, rd_be16(mp + k * 2U) & 0x3ffU);
    }
}

static void k10f_rc_start(uint32_t rc) {
    k10d_sdram_dma_barrier();
    mmio_wr16(rc + 0x1ffeU, 0x8000U);
    mmio_wr16(rc + 0x000eU, 0x0008U);
    mmio_wr16(rc + 0x1ffcU, 0x8000U);
    mmio_wr16(rc + 0x0010U, 0x0008U);
    mmio_wr16(rc + 0x1000U, (uint16_t)((mmio_rd16(rc + 0x1000U) & 0x007fU) | 0x4000U));
    mmio_wr16(rc + 0x0000U, (uint16_t)((mmio_rd16(rc + 0x0000U) & 0x80e7U) | 0x0008U));
}

static int k10f_rc_wait(uint32_t rc) {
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

static int k10f_rc_hw_ready(uint32_t scr_base) {
    if (g_rescon_hw_state != 0U) return g_rescon_hw_state == 1U;
    if (!scr_base) return 0;
    uint32_t inA[4]  = { scr_base + 0x000U, scr_base + 0x200U, scr_base + 0x400U, scr_base + 0x600U };
    uint32_t out0[4] = { scr_base + 0x800U, scr_base + 0xa00U, scr_base + 0xc00U, scr_base + 0xe00U };
    uint32_t out1[4] = { scr_base + 0x1000U, scr_base + 0x1200U, scr_base + 0x1400U, scr_base + 0x1600U };
    memset((void *)(uintptr_t)inA[0], 200, 512U);
    memset((void *)(uintptr_t)inA[1],  50, 512U);
    memset((void *)(uintptr_t)inA[2], 100, 512U);
    memset((void *)(uintptr_t)inA[3], 255, 512U);
    memset((void *)(uintptr_t)out0[0], 0x55, 2048U);
    memset((void *)(uintptr_t)out1[0], 0x55, 2048U);

    uint8_t sv0 = mmio_rd8(K10F_ICR_RC0), sv1 = mmio_rd8(K10F_ICR_RC1);
    mmio_wr8(K10F_ICR_RC0, 0x1fU);
    mmio_wr8(K10F_ICR_RC1, 0x1fU);
    k10f_rc_program(K10F_RC0_BASE, 32U, 16U, inA, out0);
    k10f_rc_program(K10F_RC1_BASE, 32U, 16U, inA, out1);
    for (int ch = 0; ch < 4; ch++) {
        for (int i = 0; i < 256; i++) {
            mmio_wr8(K10F_RC0_BASE + 0x400U + (uint32_t)ch * 0x100U + (uint32_t)i, (uint8_t)i);
            mmio_wr8(K10F_RC1_BASE + 0x400U + (uint32_t)ch * 0x100U + (uint32_t)i, (uint8_t)i);
        }
    }
    static const uint16_t k_test_mat[16] = {
        0x100U, 0x300U, 0U, 0U,  0U, 0x100U, 0U, 0U,
        0U, 0U, 0x100U, 0U,      0U, 0U, 0U, 0x100U
    };
    for (uint32_t k = 0U; k < 16U; k++) {
        mmio_wr16(K10F_RC0_BASE + 0x38U + k * 2U, k_test_mat[k]);
        mmio_wr16(K10F_RC1_BASE + 0x38U + k * 2U, k_test_mat[k]);
    }
    k10f_rc_start(K10F_RC0_BASE);
    k10f_rc_start(K10F_RC1_BASE);
    int ok0 = k10f_rc_wait(K10F_RC0_BASE);
    int ok1 = k10f_rc_wait(K10F_RC1_BASE);
    mmio_wr8(K10F_ICR_RC0, sv0);
    mmio_wr8(K10F_ICR_RC1, sv1);

    if (ok0 && ok1 && mmio_rd8(out0[0]) == 150U && mmio_rd8(out1[0]) == 150U) {
        g_rescon_hw_state = 1U;
        return 1;
    }
    g_rescon_hw_state = 2U;
    return 0;
}

static inline int is_rescon_444_op(uint8_t op) {
    return (op == K10F_OP_RESCON_UP444 || op == K10F_OP_RESCON_444_MAT ||
            op == K10F_OP_RESCON_BOOST || op == K10F_OP_RESCON_DN422);
}

/* Slice #62: Removed legacy k10f_eval_444_chain_px() silent CPU fallback --
 * Dual-RESCON 4:4:4 chains always execute on real Milbeaut hardware DMA! */

/* Slice #72b: Pure-Hardware Dual-RESCON Branch Merge!
 * Evaluates out = clamp(in0 + ((in1 - 128) >> shift) [+ ((in2 - 128) >> shift)], 0, 255)
 * across all 3 channels (R/G parallel on RC0+RC1, then B on RC0) in ~2 ms/strip DMA instead of
 * ~55 seconds of uncached-SDRAM byte-by-byte CPU loops! */
static void k10f_rc_load_merge_mat(uint32_t rc, int16_t m0, int16_t m1, int16_t m2, int16_t m3) {
    for (uint32_t i = 0U; i < 256U; i++) {
        mmio_wr8(rc + 0x400U + i, (uint8_t)i);
        mmio_wr8(rc + 0x500U + i, (uint8_t)i);
        mmio_wr8(rc + 0x600U + i, (uint8_t)i);
        mmio_wr8(rc + 0x700U + i, (uint8_t)i);
    }
    mmio_wr16(rc + 0x38U, (uint16_t)(m0 & 0x3ff));
    mmio_wr16(rc + 0x3aU, (uint16_t)(m1 & 0x3ff));
    mmio_wr16(rc + 0x3cU, (uint16_t)(m2 & 0x3ff));
    mmio_wr16(rc + 0x3eU, (uint16_t)(m3 & 0x3ff));
    for (uint32_t k = 4U; k < 16U; k++) {
        mmio_wr16(rc + 0x38U + k * 2U, 0U);
    }
}

static void k10f_rc_merge_3ch_hw(uint16_t pw, uint16_t rh,
                                 const uint32_t in0[3], const uint32_t in1[3], const uint32_t in2[3],
                                 uint32_t const255, const uint32_t out_dst[3],
                                 const uint32_t dum0[3], const uint32_t dum1[3],
                                 int16_t m0, int16_t m1, int16_t m2, int16_t m3) {
    /* Channels 0 (R) and 1 (G) concurrently on RC0 + RC1 */
    uint32_t ia0[4] = { in0[0], in1[0], in2 ? in2[0] : const255, const255 };
    uint32_t oa0[4] = { out_dst[0], dum0[0], dum0[1], dum0[2] };
    uint32_t ia1[4] = { in0[1], in1[1], in2 ? in2[1] : const255, const255 };
    uint32_t oa1[4] = { out_dst[1], dum1[0], dum1[1], dum1[2] };
    k10f_rc_program(K10F_RC0_BASE, pw, rh, ia0, oa0);
    k10f_rc_load_merge_mat(K10F_RC0_BASE, m0, m1, m2, m3);
    k10f_rc_program(K10F_RC1_BASE, pw, rh, ia1, oa1);
    k10f_rc_load_merge_mat(K10F_RC1_BASE, m0, m1, m2, m3);
    k10f_rc_start(K10F_RC0_BASE);
    k10f_rc_start(K10F_RC1_BASE);
    (void)k10f_rc_wait(K10F_RC0_BASE);
    (void)k10f_rc_wait(K10F_RC1_BASE);

    /* Slice #76: Split Channel 2 (B) top-half on RC0 || bottom-half on RC1 concurrently!
     * Both engines ALREADY have the exact identity LUTs + merge matrix loaded from R/G above
     * (zero redundant 2 KB MMIO LUT reloads + 2x parallel hardware DMA speedup!). */
    uint16_t rh0 = (uint16_t)(rh >> 1);
    uint32_t off = (uint32_t)pw * (uint32_t)rh0;
    if (rh >= 2U && (rh & 1U) == 0U && (off & 15U) == 0U) {
        uint32_t ia2t[4] = { in0[2],       in1[2],       in2 ? in2[2]         : const255, const255 };
        uint32_t oa2t[4] = { out_dst[2],   dum0[0],      dum0[1], dum0[2] };
        uint32_t ia2b[4] = { in0[2] + off, in1[2] + off, in2 ? (in2[2] + off) : const255, const255 };
        uint32_t oa2b[4] = { out_dst[2] + off, dum1[0],  dum1[1], dum1[2] };
        k10f_rc_program(K10F_RC0_BASE, pw, rh0, ia2t, oa2t);
        k10f_rc_program(K10F_RC1_BASE, pw, (uint16_t)(rh - rh0), ia2b, oa2b);
        k10f_rc_start(K10F_RC0_BASE);
        k10f_rc_start(K10F_RC1_BASE);
        (void)k10f_rc_wait(K10F_RC0_BASE);
        (void)k10f_rc_wait(K10F_RC1_BASE);
    } else {
        uint32_t ia2[4] = { in0[2], in1[2], in2 ? in2[2] : const255, const255 };
        uint32_t oa2[4] = { out_dst[2], dum0[0], dum0[1], dum0[2] };
        k10f_rc_program(K10F_RC0_BASE, pw, rh, ia2, oa2);
        k10f_rc_start(K10F_RC0_BASE);
        (void)k10f_rc_wait(K10F_RC0_BASE);
    }
}

/* Slice #76: Split single 4:4:4 RESCON_444_MAT op across RC0 (top half) || RC1 (bottom half)! */
static void k10f_rc_run_split_444(uint16_t pw, uint16_t rh,
                                  const uint32_t in_va[4], const uint32_t out_va[4],
                                  uint32_t const255, const uint8_t *blk, uint32_t blen) {
    uint16_t rh0 = (uint16_t)(rh >> 1);
    uint32_t off = (uint32_t)pw * (uint32_t)rh0;
    if (rh >= 2U && (rh & 1U) == 0U && (off & 15U) == 0U) {
        uint32_t in_b[4]  = { in_va[0] + off, in_va[1] + off, in_va[2] + off, const255 };
        uint32_t out_b[4] = { out_va[0] + off, out_va[1] + off, out_va[2] + off, out_va[3] + off };
        k10f_rc_program(K10F_RC0_BASE, pw, rh0, in_va, out_va);
        k10f_rc_load_block(K10F_RC0_BASE, blk, blen);
        k10f_rc_program(K10F_RC1_BASE, pw, (uint16_t)(rh - rh0), in_b, out_b);
        k10f_rc_load_block(K10F_RC1_BASE, blk, blen);
        k10f_rc_start(K10F_RC0_BASE);
        k10f_rc_start(K10F_RC1_BASE);
        (void)k10f_rc_wait(K10F_RC0_BASE);
        (void)k10f_rc_wait(K10F_RC1_BASE);
    } else {
        k10f_rc_program(K10F_RC0_BASE, pw, rh, in_va, out_va);
        k10f_rc_load_block(K10F_RC0_BASE, blk, blen);
        k10f_rc_start(K10F_RC0_BASE);
        (void)k10f_rc_wait(K10F_RC0_BASE);
    }
}

static void exec_rescon_444_block_hw(uint8_t *py_base, uint8_t *pcb_base, uint8_t *pcr_base,
                                     uint32_t w, uint32_t h, int is_420, uint32_t i_start, uint32_t i_end,
                                     uint32_t scr_base) {
    const uint32_t cw = w >> 1;
    const uint32_t pw = is_420 ? cw : w;
    const uint32_t ph = is_420 ? (h >> 1) : h;
    /* Slice #76: 160-row strips (17 strips vs 21, 14.25 MB < 16 MB JPG_RAW+JPG_FINAL scratch) */
    const uint32_t H_STRIP = is_420 ? ph : 160U;
    const uint32_t pstr = (pw * H_STRIP + 255U) & ~255U; /* <= 619,520 B -> 23 planes = 14.25 MB < 16 MB */
    uint32_t bufA[4], bufB[4], bufC[4], bufD[4], bufE[4], accV[3];
    for (uint32_t k = 0U; k < 4U; k++) {
        bufA[k] = scr_base + (0U  + k) * pstr;
        bufB[k] = scr_base + (4U  + k) * pstr;
        bufC[k] = scr_base + (8U  + k) * pstr;
        bufD[k] = scr_base + (12U + k) * pstr;
        bufE[k] = scr_base + (16U + k) * pstr;
    }
    for (uint32_t k = 0U; k < 3U; k++) accV[k] = scr_base + (20U + k) * pstr;

    /* Find the last real 4:4:4 transform op so it can write Y directly into py_base (zero-copy!) */
    int32_t last_mat_j = -1;
    for (uint32_t j = i_start; j < i_end; j++) {
        uint8_t op = g_k10f_buf[g_k10f_info.ops_off + j * 16U];
        if (op == K10F_OP_RESCON_444_MAT) last_mat_j = (int32_t)j;
        else if (op == K10F_OP_RESCON_BOOST) last_mat_j = -1;
    }

    /* Fill constant-255 bias plane ONCE before strip loop */
    const uint32_t const255_va = bufA[3];
    k10f_fast_memset_u32((void *)(uintptr_t)const255_va, 255U, pstr);

    uint8_t sv0 = mmio_rd8(K10F_ICR_RC0), sv1 = mmio_rd8(K10F_ICR_RC1);
    mmio_wr8(K10F_ICR_RC0, 0x1fU);
    mmio_wr8(K10F_ICR_RC1, 0x1fU);

    for (uint32_t y0 = 0U; y0 < ph; y0 += H_STRIP) {
        if (k10d_ui_abort_requested()) {
            mmio_wr8(K10F_ICR_RC0, sv0);
            mmio_wr8(K10F_ICR_RC1, sv1);
            return;
        }
        if (k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
        uint32_t rh = (y0 + H_STRIP <= ph) ? H_STRIP : (ph - y0);
        uint32_t npix = pw * rh;
        uint32_t py_strip_va = (uint32_t)(uintptr_t)(py_base + y0 * w);
        int zcopy_in = (!is_420 && ((py_strip_va & 15U) == 0U));

        /* 1. Pack 4:4:4 into curA[0..3]:
         *   - Full-res 4:2:2 (!is_420): ZERO-COPY Y directly from py_base + Pure-Hardware Dual-RESCON 2x H Cb/Cr! */
        uint8_t *a0 = (uint8_t *)(uintptr_t)bufA[0];
        uint8_t *a1 = (uint8_t *)(uintptr_t)bufA[1];
        uint8_t *a2 = (uint8_t *)(uintptr_t)bufA[2];
        if (is_420) {
            for (uint32_t r = 0U; r < rh; r++) {
                const uint8_t *sy = py_base + ((y0 + r) << 1) * w;
                uint8_t *dy = a0 + r * pw;
                for (uint32_t cx = 0U; cx < pw; cx++) dy[cx] = sy[cx << 1];
            }
            k10d_lab_fast_memcpy_u32(a1, pcb_base + y0 * cw, npix);
            k10d_lab_fast_memcpy_u32(a2, pcr_base + y0 * cw, npix);
        } else {
            if (!zcopy_in) k10d_lab_fast_memcpy_u32(a0, py_base + y0 * w, npix);
            if (!k10d_lab_rc_resize_dual((uint32_t)(uintptr_t)(pcb_base + y0 * cw), bufA[1],
                                         (uint32_t)(uintptr_t)(pcr_base + y0 * cw), bufA[2],
                                         (uint16_t)cw, (uint16_t)rh, (uint16_t)cw,
                                         (uint16_t)w,  (uint16_t)rh, (uint16_t)w)) {
                g_rescon_hw_miss_count++;
            }
        }

        /* 2. Run ordered 4:4:4 ops 100% on real hardware RESCON0 + RESCON1 DMA (ZERO CPU pixel loops!) */
        uint32_t curA[4] = { zcopy_in ? py_strip_va : bufA[0], bufA[1], bufA[2], const255_va };
        uint32_t curB[4] = { bufB[0], bufB[1], bufB[2], bufB[3] };
        uint32_t curAcc[3] = { accV[0], accV[1], accV[2] };
        const uint32_t dum0[3] = { bufC[0], bufC[1], bufC[2] };
        const uint32_t dum1[3] = { bufC[3], bufD[3], bufE[3] };

        for (uint32_t j = i_start; j < i_end; j++) {
            const uint8_t *e = g_k10f_buf + g_k10f_info.ops_off + j * 16U;
            uint8_t  op     = e[0];
            uint8_t  oflags = e[1];
            uint32_t poff   = rd_be32(e + 8U);
            uint32_t plen   = rd_be32(e + 12U);
            if (op == K10F_OP_RESCON_444_MAT && (plen == 800U || plen == 1056U)) {
                curA[3] = const255_va;
                /* If this is the final 4:4:4 op on full-res, write output Y directly into py_base (zero-copy!) */
                int zcopy_out = (zcopy_in && (int32_t)j == last_mat_j && curA[0] != py_strip_va);
                uint32_t dst_b0 = curB[0];
                if (zcopy_out) curB[0] = py_strip_va;
                k10f_rc_run_split_444((uint16_t)pw, (uint16_t)rh, curA, curB, const255_va, g_k10f_buf + poff, plen);
                for (uint32_t k = 0U; k < 3U; k++) { uint32_t t = curA[k]; curA[k] = curB[k]; curB[k] = t; }
                /* Never leave py_strip_va inside scratch curB[0] after zcopy_in is consumed */
                if (curB[0] == py_strip_va) curB[0] = zcopy_out ? dst_b0 : bufA[0];
                curA[3] = const255_va;
            } else if (op == K10F_OP_RESCON_BOOST && plen >= 2112U && (plen % 2112U) == 0U && plen <= 8448U) {
                uint32_t n_br = plen / 2112U;
                int shift = ((oflags & 3U) == 1U) ? 2 : (((oflags & 3U) == 2U) ? 3 : 1);
                int16_t wq8 = (int16_t)(256 >> shift);
                int accum_in = (oflags & 0x80U) != 0U;
                curA[3] = const255_va;
                if (accum_in) {
                    for (uint32_t c = 0U; c < 3U; c++) {
                        k10d_lab_fast_memcpy_u32((void *)(uintptr_t)curAcc[c], (const void *)(uintptr_t)curA[c], npix);
                    }
                }
                for (uint32_t b = 0U; b < n_br; b += 2U) {
                    int has2 = (b + 1U < n_br);
                    const uint8_t *b0a = g_k10f_buf + poff + (b * 2U) * 1056U;
                    const uint8_t *b0b = b0a + 1056U;
                    /* Pass A: RC0 + RC1 concurrently on curA -> curB / bufC */
                    k10f_rc_program(K10F_RC0_BASE, (uint16_t)pw, (uint16_t)rh, curA, curB);
                    k10f_rc_load_block(K10F_RC0_BASE, b0a, 1056U);
                    if (has2) {
                        k10f_rc_program(K10F_RC1_BASE, (uint16_t)pw, (uint16_t)rh, curA, bufC);
                        k10f_rc_load_block(K10F_RC1_BASE, b0b + 1056U, 1056U);
                    }
                    k10f_rc_start(K10F_RC0_BASE);
                    if (has2) k10f_rc_start(K10F_RC1_BASE);
                    (void)k10f_rc_wait(K10F_RC0_BASE);
                    if (has2) (void)k10f_rc_wait(K10F_RC1_BASE);

                    /* Pass B: RC0 + RC1 concurrently on curB / bufC -> bufD / bufE */
                    k10f_rc_program(K10F_RC0_BASE, (uint16_t)pw, (uint16_t)rh, curB, bufD);
                    k10f_rc_load_block(K10F_RC0_BASE, b0b, 1056U);
                    if (has2) {
                        k10f_rc_program(K10F_RC1_BASE, (uint16_t)pw, (uint16_t)rh, bufC, bufE);
                        k10f_rc_load_block(K10F_RC1_BASE, b0b + 2112U, 1056U);
                    }
                    k10f_rc_start(K10F_RC0_BASE);
                    if (has2) k10f_rc_start(K10F_RC1_BASE);
                    (void)k10f_rc_wait(K10F_RC0_BASE);
                    if (has2) (void)k10f_rc_wait(K10F_RC1_BASE);

                    /* Pure-Hardware Dual-RESCON Branch Merge (R||G, then B top||bottom with zero LUT reload!) */
                    if (b == 0U && !accum_in) {
                        if (has2) {
                            k10f_rc_merge_3ch_hw((uint16_t)pw, (uint16_t)rh,
                                                 bufD, bufE, NULL, const255_va, curAcc, dum0, dum1,
                                                 256, wq8, 0, (int16_t)(-(wq8 >> 1)));
                        } else {
                            for (uint32_t c = 0U; c < 3U; c++) {
                                k10d_lab_fast_memcpy_u32((void *)(uintptr_t)curAcc[c], (const void *)(uintptr_t)bufD[c], npix);
                            }
                        }
                    } else if (has2) {
                        int16_t m3 = (int16_t)(-(wq8 + ((wq8 >= 128) ? 1 : 0)));
                        k10f_rc_merge_3ch_hw((uint16_t)pw, (uint16_t)rh,
                                             curAcc, bufD, bufE, const255_va, curB, dum0, dum1,
                                             256, wq8, wq8, m3);
                        for (uint32_t c = 0U; c < 3U; c++) { uint32_t t = curAcc[c]; curAcc[c] = curB[c]; curB[c] = t; }
                    } else {
                        k10f_rc_merge_3ch_hw((uint16_t)pw, (uint16_t)rh,
                                             curAcc, bufD, NULL, const255_va, curB, dum0, dum1,
                                             256, wq8, 0, (int16_t)(-(wq8 >> 1)));
                        for (uint32_t c = 0U; c < 3U; c++) { uint32_t t = curAcc[c]; curAcc[c] = curB[c]; curB[c] = t; }
                    }
                }
                /* Zero-copy pointer swap curA <-> curAcc */
                for (uint32_t c = 0U; c < 3U; c++) { uint32_t t = curA[c]; curA[c] = curAcc[c]; curAcc[c] = t; }
                if (curAcc[0] == py_strip_va) curAcc[0] = bufA[0];
                curA[3] = const255_va;
            }
        }

        /* 3. Unpack back to py_base, pcb_base, pcr_base (zero-copy Y + Dual-RESCON 2x H downscale Cb/Cr!) */
        const uint8_t *o0 = (const uint8_t *)(uintptr_t)curA[0];
        const uint8_t *o1 = (const uint8_t *)(uintptr_t)curA[1];
        const uint8_t *o2 = (const uint8_t *)(uintptr_t)curA[2];
        if (is_420) {
            for (uint32_t r = 0U; r < rh; r++) {
                const uint8_t *sy = o0 + r * pw;
                uint8_t *py0 = py_base + ((y0 + r) << 1) * w;
                uint8_t *py1 = py0 + w;
                for (uint32_t cx = 0U; cx < pw; cx++) {
                    uint8_t yu = sy[cx];
                    uint32_t x2 = cx << 1;
                    py0[x2] = yu; py0[x2 + 1U] = yu;
                    py1[x2] = yu; py1[x2 + 1U] = yu;
                }
            }
            k10d_lab_fast_memcpy_u32(pcb_base + y0 * cw, o1, npix);
            k10d_lab_fast_memcpy_u32(pcr_base + y0 * cw, o2, npix);
        } else {
            if (curA[0] != py_strip_va) {
                k10d_lab_fast_memcpy_u32(py_base + y0 * w, o0, npix);
            }
            if (!k10d_lab_rc_resize_dual(curA[1], (uint32_t)(uintptr_t)(pcb_base + y0 * cw),
                                         curA[2], (uint32_t)(uintptr_t)(pcr_base + y0 * cw),
                                         (uint16_t)w,  (uint16_t)rh, (uint16_t)w,
                                         (uint16_t)cw, (uint16_t)rh, (uint16_t)cw)) {
                g_rescon_hw_miss_count++;
            }
        }
    }

    mmio_wr8(K10F_ICR_RC0, sv0);
    mmio_wr8(K10F_ICR_RC1, sv1);
}

static void exec_post_ops_on_planes(uint8_t *py_base, uint8_t *pcb_base, uint8_t *pcr_base,
                                    uint32_t w, uint32_t h, int is_420, uint32_t rtc_ymd) {
    uint32_t cw = w >> 1;
    uint32_t ch = is_420 ? (h >> 1) : h;

    for (uint32_t i = 0U; i < g_k10f_info.op_count; i++) {
        const uint8_t *e = g_k10f_buf + g_k10f_info.ops_off + i * 16U;
        uint8_t  op   = e[0];
        uint16_t p0   = rd_be16(e + 2U);
        uint16_t p1   = rd_be16(e + 4U);
        uint16_t p2   = rd_be16(e + 6U);
        uint32_t poff = rd_be32(e + 8U);
        uint32_t plen = rd_be32(e + 12U);

        if (is_rescon_444_op(op)) {
            /* Group contiguous 4:4:4 block: UP444 -> [444_MAT / BOOST]* -> DN422 */
            uint32_t j_end = i + 1U;
            while (j_end < g_k10f_info.op_count) {
                uint8_t nop = g_k10f_buf[g_k10f_info.ops_off + j_end * 16U];
                if (!is_rescon_444_op(nop)) break;
                j_end++;
                if (nop == K10F_OP_RESCON_DN422) break;
            }
            /* Slice #62: Hardware-only Dual-RESCON DMA (zero silent CPU fallback!).
             * If Dual-RESCON hardware is ever unavailable, increment g_rescon_hw_miss_count visibly. */
            uint32_t arena = k10d_prime_get_arena_base();
            uint32_t scr = arena ? (arena + K10F_ARENA_SCR) : 0U;
            uint32_t hw_w = is_420 ? cw : w;
            if (hw_w <= 3872U && (hw_w & 15U) == 0U && scr != 0U && k10f_rc_hw_ready(scr)) {
                exec_rescon_444_block_hw(py_base, pcb_base, pcr_base, w, h, is_420, i, j_end, scr);
            } else {
                g_rescon_hw_miss_count++;
            }
            i = j_end - 1U;
            continue;
        }

        if (op == K10F_OP_LUT3D_17 && plen == 17U * 17U * 17U * 3U) {
            /* Slice #53 (Andrew directive): Skip slow 10M-pixel software LUT3D_17 on full-res
             * 10.04 MP export (!is_420), which otherwise locked the FR60 CPU for 15-30 seconds!
             * Hardware B2Y (CCM + 12-Sector MCAS + Tone LUT) + RESCON KAN finishes in ~1.6s. */
            if (!is_420) continue;
            const uint8_t *lut = g_k10f_buf + poff;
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
            k10f_fast_memset_u32(pcb_base, 128U, (size_t)cw * ch);
            k10f_fast_memset_u32(pcr_base, 128U, (size_t)cw * ch);
        } else if (op == K10F_OP_QUARTZ_DATE) {
            uint32_t ymd = rtc_ymd ? rtc_ymd : (poff ? poff : 261227U);
            fx_apply_quartz_date(py_base, pcb_base, pcr_base, w, h, is_420, ymd);
        } else if (op == K10F_OP_DEHAZE && p0 > 0U) {
            fx_apply_dehaze(py_base, pcb_base, pcr_base, w, h, is_420, p0, p1 ? p1 : 60U);
        } else if (op == K10F_OP_DESQUEEZE && p0 >= 1U && p0 <= 4U) {
            if (is_420) k10d_lab_desqueeze_layer_a((uint8_t)p0);
        }
    }
}

int k10d_k10f_apply_dehaze_layer_a(uint16_t strength, uint16_t distance) {
    if (strength == 0U) return 1;
    uint8_t *py = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_draw_fb();
    if (!py) return 0;
    fx_apply_dehaze(py, py + K10D_FB_CB_OFF, py + K10D_FB_CR_OFF, 640U, 480U, 1, strength, distance);
    k10d_layer_a_snapshot_orig();
    return 1;
}

int k10d_k10f_apply_dehaze_capture(uint16_t strength, uint16_t distance) {
    if (strength == 0U) return 1;
    uint8_t *py = NULL, *pcb = NULL, *pcr = NULL;
    uint16_t w = 0U, h = 0U;
    if (!k10d_prime_get_ycbcr_planes(&py, &pcb, &pcr, &w, &h)) return 0;
    fx_apply_dehaze(py, pcb, pcr, w, h, 0, strength, distance);
    return 1;
}

int k10d_k10f_apply_fx_layer_a(uint16_t grain_amt, uint16_t vig_amt, uint32_t date_ymd) {
    uint8_t *py = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_draw_fb();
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
    if (grain_amt > 0U || vig_amt > 0U) {
        fx_apply_grain_vig_u32(py, w, h, grain_amt, 7U, vig_amt);
    }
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
    uint8_t *py = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_draw_fb();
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

/* ---- Slice #64: All 51 t3mujinpack Film Stocks Baked into NOR ROM (.rodata) ---- */
#include "k10d_rom_t3mujinpack.inc"

int k10d_k10f_rom_count(void) {
    return K10F_ROM_STOCK_COUNT;
}

int k10d_k10f_rom_meta(int idx, const char **name_out, const char **tag_out,
                       uint8_t *cat_out, uint8_t *is_bw_out, uint32_t *color_out) {
    if (idx < 0 || idx >= K10F_ROM_STOCK_COUNT) return 0;
    const k10f_rom_stock_t *st = &k_rom_stocks[idx];
    if (name_out)  *name_out  = st->name;
    if (tag_out)   *tag_out   = st->tag;
    if (cat_out)   *cat_out   = st->cat_id;
    if (is_bw_out) *is_bw_out = st->is_bw;
    if (color_out) *color_out = st->accent_rgb;
    return 1;
}

static void expand33_to_256(const uint8_t *l33, uint8_t *out256) {
    for (uint32_t i = 0U; i < 256U; i++) {
        uint32_t num = i * 32U;
        uint32_t idx = num / 255U;
        if (idx >= 32U) {
            out256[i] = l33[32];
        } else {
            uint32_t rem = num - idx * 255U;
            uint32_t v0  = l33[idx];
            uint32_t v1  = l33[idx + 1U];
            uint32_t val = (v0 * (255U - rem) + v1 * rem + 127U) / 255U;
            out256[i] = (uint8_t)((val > 255U) ? 255U : val);
        }
    }
}

static void fill_bridge_444(uint8_t *blk, int to_rgb) {
    static const int16_t k_yc2rgb[16] = {
        256, 0, 359, -180,  256, -88, -183, 136,  256, 454, 0, -228,  0, 0, 0, 256
    };
    static const int16_t k_rgb2yc[16] = {
        77, 150, 29, 0,  -43, -85, 128, 129,  128, -107, -21, 129,  0, 0, 0, 256
    };
    for (uint32_t c = 0U; c < 3U; c++) {
        for (uint32_t i = 0U; i < 256U; i++) blk[c * 256U + i] = (uint8_t)i;
    }
    memset(blk + 768U, 255, 256U);
    const int16_t *m = to_rgb ? k_yc2rgb : k_rgb2yc;
    for (uint32_t k = 0U; k < 16U; k++) {
        wr_be16(blk + 1024U + k * 2U, (uint16_t)m[k]);
    }
}

int k10d_k10f_load_rom_preset(int idx) {
    if (idx < 0 || idx >= K10F_ROM_STOCK_COUNT) return 0;
    const k10f_rom_stock_t *st = &k_rom_stocks[idx];

    static const int16_t k_cam2srgb[9] = { 351, -80, -16, -37, 337, -45, 6, -123, 373 };
    static const int16_t k_bt601[9]    = { 77, 150, 29, -43, -85, 128, 128, -107, -21 };
    static const int16_t k_mono_m2[9]  = { 77, 150, 29, 0, 0, 0, 0, 0, 0 };

    /* Compute exact K10F v3 binary size:
     *   B&W:   64 hdr + 20732 B2Y + 2*16 ops (EE + MONO_LOCK) = 20,828 B
     *   Color: 64 hdr + 20732 B2Y + 6*16 ops (EE + UP444 + YC2RGB + BOOST_8P + RGB2YC + DN422)
     *          + 1056 + 8*1056 + 1056 payloads = 31,452 B */
    uint16_t op_count = st->is_bw ? 2U : 6U;
    uint32_t b2y_off  = 64U;
    uint32_t ops_off  = b2y_off + K10F_B2Y_BLOCK;
    uint32_t pay_off  = ops_off + (uint32_t)op_count * 16U;
    uint32_t pay_len  = st->is_bw ? 0U : (1056U + (uint32_t)K10F_ROM_KAN_PASSES * 1056U + 1056U);
    uint32_t total_len = pay_off + pay_len;

    if (!g_k10f_buf || g_k10f_cap < total_len) {
        uint32_t want = (total_len + 4095U) & ~4095U;
        if (want < 40960U) want = 40960U;
        if (want > K10F_MAX_BYTES) want = K10F_MAX_BYTES;
        uint8_t *nb = (uint8_t *)realloc(g_k10f_buf, want);
        if (!nb) return 0;
        g_k10f_buf = nb;
        g_k10f_cap = want;
    }

    uint8_t *out = g_k10f_buf;
    memset(out, 0, 64U);
    out[0] = 'K'; out[1] = '1'; out[2] = '0'; out[3] = 'F';
    uint16_t hdr_flags = (uint16_t)(K10F_HDR_GMACTL_SHARED | K10F_HDR_HN_B000);
    wr_be16(out + 4U,  3U);
    wr_be16(out + 6U,  hdr_flags);
    wr_be16(out + 8U,  0x01b8U);
    wr_be16(out + 10U, 0x018cU);
    wr_be16(out + 12U, 256U);
    wr_be16(out + 14U, 0U);
    wr_be16(out + 16U, op_count);
    wr_be16(out + 18U, 0U);
    wr_be32(out + 20U, b2y_off);
    wr_be32(out + 24U, ops_off);
    wr_be32(out + 28U, pay_off);
    {
        size_t i = 0U;
        while (i < 31U && st->name[i] != '\0') { out[32U + i] = (uint8_t)st->name[i]; i++; }
        out[32U + i] = '\0';
    }

    uint8_t *p = out + b2y_off;
    const int16_t *m1 = st->is_bw ? k_rom_bw_blobs[st->blob_idx].m1_q8 : k_cam2srgb;
    const int16_t *m2 = st->is_bw ? k_mono_m2 : k_bt601;
    for (uint32_t i = 0U; i < 9U; i++) { wr_be16(p, (uint16_t)((int)m1[i] & 0x0fff)); p += 2U; }
    for (uint32_t i = 0U; i < 9U; i++) { wr_be16(p, (uint16_t)((int)m2[i] & 0x01ff)); p += 2U; }
    /* 12-sector identity MCAS (216 B) */
    for (uint32_t s = 0U; s < 12U; s++) {
        for (uint32_t k = 0U; k < 9U; k++) {
            uint16_t v = (k == 0U || k == 4U || k == 8U) ? 0x0400U : 0U;
            wr_be16(p, v);
            p += 2U;
        }
    }
    /* 4096 B 0xB000 HN-LUT (0x80 = 1.0x unity) */
    memset(p, 0x80, 4096U);
    p += 4096U;

    /* 4096 B 0xC000 shared tone curve + 3x4096 B R/G/B curves */
    if (st->is_bw) {
        const uint8_t *l129 = k_rom_bw_blobs[st->blob_idx].luts_129;
        for (uint32_t i = 0U; i < 4096U; i++) {
            uint32_t q8  = k_rom_inv_g22_q8[i];
            uint32_t i0  = q8 >> 8;
            uint32_t f   = q8 & 0xffU;
            uint32_t val;
            if (i0 >= 128U) {
                val = l129[128];
            } else {
                val = ((uint32_t)l129[i0] * (256U - f) + (uint32_t)l129[i0 + 1U] * f + 128U) >> 8;
            }
            p[i] = (uint8_t)((val > 255U) ? 255U : val);
        }
    } else {
        memcpy(p, st->vivid ? k_rom_srgb_vivid : k_rom_srgb_clean, 4096U);
    }
    memcpy(p + 4096U,  p, 4096U);
    memcpy(p + 8192U,  p, 4096U);
    memcpy(p + 12288U, p, 4096U);

    uint8_t *oe = out + ops_off;
    memset(oe, 0, (size_t)op_count * 16U);
    /* Op 0: EE sharpening */
    oe[0] = K10F_OP_EE;
    wr_be16(oe + 2U, (uint16_t)(((uint16_t)st->ee_lvl << 8) | st->ee_lvl));
    oe += 16U;

    if (st->is_bw) {
        /* Op 1: MONO_LOCK */
        oe[0] = K10F_OP_MONO_LOCK;
    } else {
        uint32_t cur_pay = pay_off;
        /* Op 1: UP444 */
        oe[0] = K10F_OP_RESCON_UP444; oe += 16U;
        /* Op 2: 444_MAT yc2rgb */
        oe[0] = K10F_OP_RESCON_444_MAT;
        wr_be32(oe + 8U, cur_pay); wr_be32(oe + 12U, 1056U);
        fill_bridge_444(out + cur_pay, 1);
        cur_pay += 1056U; oe += 16U;
        /* Op 3: RESCON_BOOST (8-pass Dual-RESCON Width-16 KAN!) */
        uint32_t kan_bytes = (uint32_t)K10F_ROM_KAN_PASSES * 1056U;
        oe[0] = K10F_OP_RESCON_BOOST;
        wr_be32(oe + 8U, cur_pay); wr_be32(oe + 12U, kan_bytes);
        const k10f_rom_kan_t *kb = &k_rom_kan_blobs[st->blob_idx];
        for (uint32_t ps = 0U; ps < K10F_ROM_KAN_PASSES; ps++) {
            uint8_t *blk = out + cur_pay + ps * 1056U;
            for (uint32_t c = 0U; c < 4U; c++) {
                expand33_to_256(kb->luts_33 + (ps * 4U + c) * 33U, blk + c * 256U);
            }
            const int16_t *ms = kb->mats_q8 + ps * 16U;
            for (uint32_t k = 0U; k < 16U; k++) {
                wr_be16(blk + 1024U + k * 2U, (uint16_t)ms[k]);
            }
        }
        cur_pay += kan_bytes; oe += 16U;
        /* Op 4: 444_MAT rgb2yc */
        oe[0] = K10F_OP_RESCON_444_MAT;
        wr_be32(oe + 8U, cur_pay); wr_be32(oe + 12U, 1056U);
        fill_bridge_444(out + cur_pay, 0);
        cur_pay += 1056U; oe += 16U;
        /* Op 5: DN422 */
        oe[0] = K10F_OP_RESCON_DN422;
    }

    memset(&g_k10f_info, 0, sizeof(g_k10f_info));
    g_k10f_info.loaded      = 1U;
    g_k10f_info.op_count    = (uint8_t)op_count;
    g_k10f_info.hdr_flags   = hdr_flags;
    g_k10f_info.wb_r        = 0x01b8U;
    g_k10f_info.wb_b        = 0x018cU;
    g_k10f_info.exposure_q8 = 256U;
    g_k10f_info.file_len    = total_len;
    g_k10f_info.b2y_off     = b2y_off;
    g_k10f_info.ops_off     = ops_off;
    {
        size_t i = 0U;
        while (i < sizeof(g_k10f_info.name) - 1U && st->name[i] != '\0') {
            g_k10f_info.name[i] = st->name[i]; i++;
        }
        g_k10f_info.name[i] = '\0';
        const char *sum = st->is_bw ? "B2Y+Mono(ROM)" : "B2Y+KAN8P(ROM)";
        i = 0U;
        while (i < sizeof(g_k10f_info.summary) - 1U && sum[i] != '\0') {
            g_k10f_info.summary[i] = sum[i]; i++;
        }
        g_k10f_info.summary[i] = '\0';
    }
    return 1;
}
