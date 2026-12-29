/*
 * Pentax K10D Real-Silicon Milbeaut M-4 Hardware Truth Probes
 *   - 0x400A0000: Dormant 8x8 2D-DCT frequency-domain filter/denoiser engine (IRQ vec 37)
 *   - 0x40020000 / 0x400F0000: Dual RESCON0/RESCON1 4x4 matrix + 4x256B LUT engine (IRQ vec 39/40)
 *   - 0x40100000: PRIME B2Y YNR / Edge / Gamma / 12-sector register readback audit
 *
 * Strictly non-destructive: read-only to NOR/EEPROM, uses 16-byte-aligned Pool 0 SDRAM scratch,
 * saves & masks FR30 ICRs during polling, restores all engines to idle before returning.
 */
#include "k10d_milbeaut_probes.h"
#include "k10d_prime_media.h"
#include "k10d_rtos_bridge.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

extern void    *get_system_heap(void);
extern uint32_t mempool_get_block(void *heap, void *size, int pool_idx);
extern int      k10d_sdfs_write_buf(const char *path, const void *buf, uint32_t len);
extern uint32_t k10d_prime_get_arena_base(void);
extern uint32_t k10d_uptime_ms_low(void);

/* FR30 ICR addresses (priority 0x1f = masked) */
#define K10D_ICR_DCT     0x00000455U /* vec 37: 0x400A0000 */
#define K10D_ICR_RC0     0x00000457U /* vec 39: 0x40020000 */
#define K10D_ICR_RC1     0x00000458U /* vec 40: 0x400F0000 */

static inline uint8_t  rd8(uint32_t a)  { return *(volatile uint8_t *)(uintptr_t)a; }
static inline uint16_t rd16(uint32_t a) { return *(volatile uint16_t *)(uintptr_t)a; }
static inline void wr8(uint32_t a, uint8_t v)   { *(volatile uint8_t *)(uintptr_t)a = v; }
static inline void wr16(uint32_t a, uint16_t v) { *(volatile uint16_t *)(uintptr_t)a = v; }
static inline void wr32(uint32_t a, uint32_t v) { *(volatile uint32_t *)(uintptr_t)a = v; }

/* Persistent 16 KiB 256-byte-aligned scratch buffer in Pool 0 (.bss pointer in SDRAM) */
static uint32_t g_probe_scratch_va;

static uint32_t ensure_probe_scratch(void) {
    if (g_probe_scratch_va != 0U) return g_probe_scratch_va;
    void *hp = get_system_heap();
    if (!hp) return 0U;
    uint32_t blk = mempool_get_block(hp, (void *)(uintptr_t)(16384U + 256U), 0);
    if (blk < 0x80100000U || blk > 0x8f000000U) return 0U;
    g_probe_scratch_va = (blk + 255U) & ~255U;
    return g_probe_scratch_va;
}

/* =========================================================================
 * PROBE 1: 0x400A0000 — Dormant Milbeaut M-4 8x8 2D-DCT Filter Engine
 * ========================================================================= */
static void dct_build_tile(uint8_t dst[256]) {
    /* 16x16 deterministic 4-block tile:
     *   (0,0): Impulse (240 at (0,0), 128 elsewhere)
     *   (1,0): Vertical step edge (64 left half, 192 right half)
     *   (0,1): 2px checkerboard (64/192 alternating -> pure Nyquist (7,7))
     *   (1,1): Smooth diagonal ramp (32..224) */
    for (int y = 0; y < 16; y++) {
        for (int x = 0; x < 16; x++) {
            uint8_t v = 128U;
            if (y < 8 && x < 8) {
                v = (x == 0 && y == 0) ? 240U : 128U;
            } else if (y < 8 && x >= 8) {
                v = (x < 12) ? 64U : 192U;
            } else if (y >= 8 && x < 8) {
                v = (((x + y) & 1) == 0) ? 64U : 192U;
            } else {
                v = (uint8_t)(32 + (x - 8) * 12 + (y - 8) * 12);
            }
            dst[y * 16 + x] = v;
        }
    }
}

static int dct_run_pass(uint32_t src_va, uint16_t src_stride, uint32_t dst_va, uint16_t dst_stride,
                        uint16_t mode_bits, uint8_t bank,
                        const uint16_t lut_a[64], const uint16_t lut_b[17], const uint16_t lut_c[64],
                        uint32_t *polls_out, uint16_t *st_out, uint16_t *run_out,
                        uint16_t rb_out[4]) {
    wr16(0x400a0000U, 0x0000U);
    wr16(0x400a0030U, 0x0000U);
    wr16(0x400a0032U, 0x8000U);

    wr16(0x400a0002U, src_stride & 0x1ff0U);
    wr16(0x400a0004U, 16U);
    wr16(0x400a0006U, 16U);
    wr32(0x400a0008U, src_va & 0x3ffffff0U);
    wr16(0x400a0012U, dst_stride & 0x1ff0U);
    wr32(0x400a0018U, dst_va & 0x3ffffff0U);
    wr16(0x400a0020U, (uint16_t)((mode_bits & 0x8f00U) | (((uint16_t)(bank & 3U)) << 12)));

    uint32_t bank_off = (uint32_t)(bank & 3U) * 0x200U;
    for (int i = 0; i < 64; i++) {
        wr16(0x400a0100U + bank_off + (uint32_t)i * 2U, lut_a[i] & 0x3ffU);
        wr16(0x400a0200U + bank_off + (uint32_t)i * 2U, lut_c[i] & 0x3ffU);
    }
    for (int i = 0; i < 17; i++) {
        wr16(0x400a0180U + bank_off + (uint32_t)i * 2U, lut_b[i] & 0x3ffU);
    }

    rb_out[0] = rd16(0x400a0100U + bank_off);
    rb_out[1] = rd16(0x400a0102U + bank_off);
    rb_out[2] = rd16(0x400a0180U + bank_off);
    rb_out[3] = rd16(0x400a0202U + bank_off);

    wr16(0x400a0030U, 0x8000U);
    k10d_sdram_dma_barrier();
    wr16(0x400a0000U, 0x4000U);

    uint32_t polls = 0U;
    uint16_t st = 0U;
    for (uint32_t p = 1U; p <= 100000U; p++) {
        st = rd16(0x400a0032U);
        if ((st & 0x8000U) != 0U) {
            polls = p;
            break;
        }
        if ((p & 4095U) == 0U && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
    }
    uint16_t run_after = rd16(0x400a0000U);
    wr16(0x400a0000U, 0x0000U);
    wr16(0x400a0032U, 0x8000U);
    wr16(0x400a0030U, 0x0000U);
    k10d_sdram_dma_barrier();

    *polls_out = polls;
    *st_out    = st;
    *run_out   = run_after;
    return polls > 0U;
}

int k10d_probe_400a(char *out_buf, size_t out_cap) {
    uint32_t base = ensure_probe_scratch();
    if (!base) {
        snprintf(out_buf, out_cap, "ERR: Pool 0 scratch alloc failed");
        return 0;
    }
    uint8_t *buf = (uint8_t *)(uintptr_t)base;
    memset(buf, 0x5a, 4096U);
    dct_build_tile(buf);

    uint8_t sv_icr = rd8(K10D_ICR_DCT);
    wr8(K10D_ICR_DCT, 0x1fU);

    uint16_t la[64], lb[17], lc[64];
    uint32_t polls; uint16_t st, run_after, rb[4];
    int pos = snprintf(out_buf, out_cap, "=== 0x400A0000 8x8 DCT PROBE (va=0x%08lX) ===\n",
                       (unsigned long)base);

    /* Pass 1: P1_IDENTITY (mode 0x8000, A=256, B=256, C=0) -> dst +256 */
    for (int i = 0; i < 64; i++) { la[i] = 256U; lc[i] = 0U; }
    for (int i = 0; i < 17; i++) { lb[i] = 256U; }
    dct_run_pass(base, 16U, base + 256U, 16U, 0x8000U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o1 = buf + 256U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P1_ID:   polls=%lu st=%04X rb=(%u,%u,%u,%u) px[imp=%u,%u edg=%u,%u chk=%u,%u]\n",
                    (unsigned long)polls, st, rb[0], rb[1], rb[2], rb[3],
                    o1[0], o1[1], o1[11], o1[12], o1[8 * 16], o1[8 * 16 + 1]);

    /* Pass 2: P2_HALF_AC (mode 0x8000, A: DC=256, AC=128; B=256; C=0) -> dst +512 */
    for (int i = 0; i < 64; i++) { la[i] = (i == 0) ? 256U : 128U; lc[i] = 0U; }
    for (int i = 0; i < 17; i++) { lb[i] = 256U; }
    dct_run_pass(base, 16U, base + 512U, 16U, 0x8000U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o2 = buf + 512U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P2_HALF: polls=%lu st=%04X px[imp=%u,%u edg=%u,%u chk=%u,%u]\n",
                    (unsigned long)polls, st,
                    o2[0], o2[1], o2[11], o2[12], o2[8 * 16], o2[8 * 16 + 1]);

    /* Pass 3: P3_STOCK_ROM (mode 0x8000, A=256/192, B=[0,256*16], C=0/2/1) -> dst +768 */
    for (int i = 0; i < 64; i++) {
        int u = i & 7, v = i >> 3;
        la[i] = (i == 0) ? 256U : 192U;
        lc[i] = (i == 0) ? 0U : ((u + v <= 7) ? 2U : 1U);
    }
    for (int i = 0; i < 17; i++) { lb[i] = (i == 0) ? 0U : 256U; }
    dct_run_pass(base, 16U, base + 768U, 16U, 0x8000U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o3 = buf + 768U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P3_ROM:  polls=%lu st=%04X px[imp=%u,%u edg=%u,%u chk=%u,%u]\n",
                    (unsigned long)polls, st,
                    o3[0], o3[1], o3[11], o3[12], o3[8 * 16], o3[8 * 16 + 1]);

    /* Pass 4: P4_THR32 (mode 0x8000, A=256, B=[0,0,0,0,128,256..], C=32) -> dst +1024 */
    for (int i = 0; i < 64; i++) { la[i] = 256U; lc[i] = (i == 0) ? 0U : 32U; }
    for (int i = 0; i < 17; i++) { lb[i] = (i < 4) ? 0U : ((i == 4) ? 128U : 256U); }
    dct_run_pass(base, 16U, base + 1024U, 16U, 0x8000U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o4 = buf + 1024U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P4_THR:  polls=%lu st=%04X px[imp=%u,%u edg=%u,%u chk=%u,%u]\n",
                    (unsigned long)polls, st,
                    o4[0], o4[1], o4[11], o4[12], o4[8 * 16], o4[8 * 16 + 1]);

    /* Pass 5: P5_M0_FDCT (case 0: mode 0x0800, raw forward 8x8 2D-DCT, dst_stride=32B!) -> dst +1280 (512B) */
    dct_run_pass(base, 16U, base + 1280U, 32U, 0x0800U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o5 = buf + 1280U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P5_FDCT: polls=%lu st=%04X w0=(%02X%02X,%02X%02X) b1=(%02X%02X) b2=(%02X%02X) b3=(%02X%02X)\n",
                    (unsigned long)polls, st,
                    o5[0], o5[1], o5[2], o5[3], o5[16], o5[17], o5[256], o5[257], o5[272], o5[273]);

    /* Pass 6: P6_M1_IDCT (case 1: mode 0x0400, standalone inverse 8x8 2D-IDCT from P5_FDCT!) -> dst +1792 (256B) */
    dct_run_pass(base + 1280U, 32U, base + 1792U, 16U, 0x0400U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o6 = buf + 1792U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P6_IDCT: polls=%lu st=%04X px[imp=%u,%u edg=%u,%u chk=%u,%u] (exp 240,128 64,192 64,192)\n",
                    (unsigned long)polls, st,
                    o6[0], o6[1], o6[11], o6[12], o6[8 * 16], o6[8 * 16 + 1]);

    /* Pass 7: P7_M4_AB (case 4: mode 0x0100, lut_a+lut_b only, A=128 AC) -> dst +2048 (256B) */
    for (int i = 0; i < 64; i++) { la[i] = (i == 0) ? 256U : 128U; lc[i] = 0U; }
    for (int i = 0; i < 17; i++) { lb[i] = 256U; }
    dct_run_pass(base, 16U, base + 2048U, 16U, 0x0100U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o7 = buf + 2048U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P7_M4AB: polls=%lu st=%04X px[imp=%u,%u edg=%u,%u chk=%u,%u]\n",
                    (unsigned long)polls, st,
                    o7[0], o7[1], o7[11], o7[12], o7[8 * 16], o7[8 * 16 + 1]);

    /* Pass 8: P8_M5_C (case 5: mode 0x0200, lut_c only, C=32 AC) -> dst +2304 (256B) */
    for (int i = 0; i < 64; i++) { la[i] = 256U; lc[i] = (i == 0) ? 0U : 32U; }
    for (int i = 0; i < 17; i++) { lb[i] = 256U; }
    dct_run_pass(base, 16U, base + 2304U, 16U, 0x0200U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o8 = buf + 2304U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P8_M5C:  polls=%lu st=%04X px[imp=%u,%u edg=%u,%u chk=%u,%u]\n",
                    (unsigned long)polls, st,
                    o8[0], o8[1], o8[11], o8[12], o8[8 * 16], o8[8 * 16 + 1]);

    wr8(K10D_ICR_DCT, sv_icr);

    int saved = k10d_sdfs_write_buf("C:\\DCTPROBE.BIN", buf, 4096U);
    snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
             "DUMP: C:\\DCTPROBE.BIN saved=%d (4096B)", saved);
    return 1;
}

/* =========================================================================
 * PROBE 2: RESCON0 (0x40020000) & RESCON1 (0x400F0000)
 * ========================================================================= */
static void rescon_load_luts(uint32_t rc, const uint8_t *l0, const uint8_t *l1,
                             const uint8_t *l2, const uint8_t *l3) {
    const uint8_t *t[4] = { l0, l1, l2, l3 };
    for (int ch = 0; ch < 4; ch++) {
        uint32_t dst = rc + 0x400U + (uint32_t)ch * 0x100U;
        for (int i = 0; i < 256; i++) {
            wr8(dst + (uint32_t)i, t[ch][i]);
        }
    }
}

static void rescon_load_mat16(uint32_t rc, const uint16_t m[16]) {
    for (int k = 0; k < 16; k++) {
        wr16(rc + 0x38U + (uint32_t)k * 2U, m[k] & 0x3ffU);
    }
}

static void rescon_program_rect(uint32_t rc, uint16_t w, uint16_t h,
                                const uint32_t in_va[4], const uint32_t out_va[4],
                                uint16_t dma_mode, uint16_t core_mode, uint16_t lut_en) {
    /* Stop core & DMA cleanly before programming */
    wr16(rc + 0x1ffcU, 0x0000U);
    wr16(rc + 0x0010U, 0x0000U);
    wr16(rc + 0x1000U, 0x0000U);
    wr16(rc + 0x0000U, 0x0000U);
    wr16(rc + 0x1ffeU, 0x8000U);
    wr16(rc + 0x000eU, 0x0008U);

    /* Exact Stock font_expand_plane / prime_rescon_sched_program_ch register sequence
     * (verified bit-for-bit against live Stock 1.31 FRN_IMG_LOG trace):
     *   +0x1000 = 0x006c (case 0x16), +0x0000 = 0x0007 (4x4 matrix, bit15=0!)
     *   +0x1030 = W (dst stride), +0x1034 = 0 (NOT W!)
     *   +0x1032 = W (src stride), +0x1036 = 0 (NOT W!)
     *   +0x1004 = 0x0123 (plane_sel p3=0,p2=1,p1=2,p0=3 — NOT 0x3210!) */
    wr16(rc + 0x1000U, dma_mode);
    wr16(rc + 0x0000U, core_mode);
    wr16(rc + 0x1030U, w & 0x7ff0U);
    wr16(rc + 0x1034U, 0U);
    wr16(rc + 0x1032U, w & 0x1ff0U);
    wr16(rc + 0x1036U, 0U);

    /* Addresses: addr_lo (+0x1008+8k) = out, addr_hi (+0x100c+8k) = in (16B-aligned 30-bit) */
    for (int k = 0; k < 4; k++) {
        wr32(rc + 0x1008U + (uint32_t)k * 8U, out_va[k] ? (out_va[k] & 0x3ffffff0U) : 0U);
        wr32(rc + 0x100cU + (uint32_t)k * 8U, in_va[k]  ? (in_va[k]  & 0x3ffffff0U) : 0U);
    }

    wr16(rc + 0x0002U, 0U);
    wr16(rc + 0x0004U, 0U);
    wr16(rc + 0x0006U, h);
    wr16(rc + 0x0008U, w);
    wr16(rc + 0x000aU, 0x0100U);
    wr16(rc + 0x000cU, 0x0100U);
    wr16(rc + 0x0016U, lut_en);
    wr16(rc + 0x0028U, 0U);
    wr16(rc + 0x0020U, 0U);
    wr16(rc + 0x0022U, 0U);
    wr16(rc + 0x0024U, 0U);
    wr16(rc + 0x0026U, 0U);
    wr16(rc + 0x0030U, 0U);
    wr16(rc + 0x0032U, 0U);
    wr16(rc + 0x0034U, 0U);
    wr16(rc + 0x0036U, 0U);
    wr16(rc + 0x0058U, 0U);
    wr16(rc + 0x1004U, 0x0123U);
}

static void rescon_start(uint32_t rc, uint16_t extra_core_bits) {
    wr16(rc + 0x1ffeU, 0x8000U);
    wr16(rc + 0x000eU, 0x0008U);
    wr16(rc + 0x1ffcU, 0x8000U);
    wr16(rc + 0x0010U, 0x0008U);
    wr16(rc + 0x1000U, (uint16_t)((rd16(rc + 0x1000U) & 0x007fU) | 0x4000U));
    wr16(rc + 0x0000U, (uint16_t)((rd16(rc + 0x0000U) & 0x80e7U) | 0x0008U | extra_core_bits));
}

static int rescon_wait_stop(uint32_t rc, uint32_t *polls_out, uint16_t *st_hi_out, uint16_t *st_lo_out) {
    uint32_t polls = 0U;
    uint16_t st_hi = 0U, st_lo = 0U;
    for (uint32_t p = 1U; p <= 100000U; p++) {
        st_hi = rd16(rc + 0x1ffeU);
        st_lo = rd16(rc + 0x000eU);
        if ((st_hi & 0x8000U) != 0U || (st_lo & 0x0008U) != 0U) {
            polls = p;
            break;
        }
        if ((p & 4095U) == 0U && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
    }
    if (st_hi_out) *st_hi_out = st_hi;
    if (st_lo_out) *st_lo_out = st_lo;
    wr16(rc + 0x1ffcU, 0x0000U);
    wr16(rc + 0x0010U, 0x0000U);
    wr16(rc + 0x1000U, rd16(rc + 0x1000U) & 0x007fU);
    wr16(rc + 0x0000U, rd16(rc + 0x0000U) & 0x00e7U);
    wr16(rc + 0x1ffeU, 0x8000U);
    wr16(rc + 0x000eU, 0x0008U);
    if (polls_out) *polls_out = polls;
    return polls > 0U;
}

int k10d_probe_rescon(char *out_buf, size_t out_cap) {
    uint32_t base = ensure_probe_scratch();
    if (!base) {
        snprintf(out_buf, out_cap, "ERR: Pool 0 scratch alloc failed");
        return 0;
    }
    /* Use upper 12 KiB of 16 KiB scratch (+0x1000..+0x3fff): 4x512B (32x16) per plane set */
    uint32_t s = base + 0x1000U;
    uint32_t inA[4]  = { s + 0x0000U, s + 0x0200U, s + 0x0400U, s + 0x0600U };
    uint32_t outA[4] = { s + 0x0800U, s + 0x0a00U, s + 0x0c00U, s + 0x0e00U };
    uint32_t outB[4] = { s + 0x1000U, s + 0x1200U, s + 0x1400U, s + 0x1600U };
    uint32_t hidH[4] = { s + 0x1800U, s + 0x1a00U, s + 0x1c00U, s + 0x1e00U };

    memset((void *)(uintptr_t)inA[0], 200, 512U);
    memset((void *)(uintptr_t)inA[1],  50, 512U);
    memset((void *)(uintptr_t)inA[2], 100, 512U);
    memset((void *)(uintptr_t)inA[3], 255, 512U);

    uint8_t lut_id[256], lut_half[256], lut_c200[256], lut_sq[256];
    for (int i = 0; i < 256; i++) {
        lut_id[i]   = (uint8_t)i;
        lut_half[i] = (uint8_t)(i >> 1);
        lut_c200[i] = 200U;
        lut_sq[i]   = (uint8_t)((i * i) / 255); /* nonlinear quadratic spline */
    }

    uint8_t sv0 = rd8(K10D_ICR_RC0);
    uint8_t sv1 = rd8(K10D_ICR_RC1);
    wr8(K10D_ICR_RC0, 0x1fU);
    wr8(K10D_ICR_RC1, 0x1fU);

    const uint32_t RC0 = 0x40020000U;
    const uint32_t RC1 = 0x400f0000U;
    uint16_t init0 = rd16(RC0 + 0x0000U), init1000 = rd16(RC0 + 0x1000U), init0e = rd16(RC0 + 0x000eU);
    uint32_t pA = 0U, pB = 0U, pC0 = 0U, pC1 = 0U, pD0 = 0U, pD1 = 0U;
    uint16_t hiA = 0U, loA = 0U, hiB = 0U, loB = 0U;
    uint16_t hiC0 = 0U, loC0 = 0U, hiC1 = 0U, loC1 = 0U;

    /* PROBE A: Signedness of 10-bit matrix (row0 = [+1.0, -1.0 (0x300), 0, 0]) -> 150=signed10b, 255=unsigned */
    static const uint16_t mat_A[16] = {
        0x100U, 0x300U, 0U, 0U,
        0x100U, 0x100U, 0U, 0U,
        0U,     0U,     0x100U, 0U,
        0U,     0U,     0U,     0x100U
    };
    memset((void *)(uintptr_t)outA[0], 0x55, 2048U);
    rescon_program_rect(RC0, 32U, 16U, inA, outA, 0x006cU, 0x0007U, 0x4567U);
    rescon_load_luts(RC0, lut_id, lut_id, lut_id, lut_id);
    rescon_load_mat16(RC0, mat_A);
    rescon_start(RC0, 0U);
    uint16_t rb0 = rd16(RC0 + 0x0000U), rb1000 = rd16(RC0 + 0x1000U), rb1004 = rd16(RC0 + 0x1004U);
    int okA = rescon_wait_stop(RC0, &pA, &hiA, &loA);
    uint8_t vA0 = rd8(outA[0]), vA1 = rd8(outA[1]);

    /* PROBE B: Execution order: M*LUT(x)=150 (native KAN!) vs LUT(M*x)=62 (native MLP) */
    static const uint16_t mat_B[16] = {
        0x080U, 0x080U, 0U, 0U,
        0U,     0x100U, 0U, 0U,
        0U,     0U,     0x100U, 0U,
        0U,     0U,     0U,     0x100U
    };
    memset((void *)(uintptr_t)outA[0], 0x55, 2048U);
    rescon_program_rect(RC0, 32U, 16U, inA, outA, 0x006cU, 0x0007U, 0x4567U);
    rescon_load_luts(RC0, lut_half, lut_c200, lut_id, lut_id);
    rescon_load_mat16(RC0, mat_B);
    rescon_start(RC0, 0U);
    int okB = rescon_wait_stop(RC0, &pB, &hiB, &loB);
    uint8_t vB0 = rd8(outA[0]);

    /* PROBE C: Dual-unit concurrency (RC0 + RC1 started back-to-back!) */
    static const uint16_t mat_id[16] = {
        0x100U, 0U, 0U, 0U,
        0U, 0x100U, 0U, 0U,
        0U, 0U, 0x100U, 0U,
        0U, 0U, 0U, 0x100U
    };
    memset((void *)(uintptr_t)outA[0], 0x55, 2048U);
    memset((void *)(uintptr_t)outB[0], 0x55, 2048U);
    rescon_program_rect(RC0, 32U, 16U, inA, outA, 0x006cU, 0x0007U, 0x4567U);
    rescon_load_luts(RC0, lut_id, lut_id, lut_id, lut_id);
    rescon_load_mat16(RC0, mat_id);
    rescon_program_rect(RC1, 32U, 16U, inA, outB, 0x006cU, 0x0007U, 0x4567U);
    rescon_load_luts(RC1, lut_half, lut_id, lut_id, lut_id);
    rescon_load_mat16(RC1, mat_id);

    rescon_start(RC0, 0U);
    rescon_start(RC1, 0U);
    int okC0 = rescon_wait_stop(RC0, &pC0, &hiC0, &loC0);
    int okC1 = rescon_wait_stop(RC1, &pC1, &hiC1, &loC1);
    uint8_t vC0 = rd8(outA[0]), vC1 = rd8(outB[0]);

    /* PROBE D: End-to-End 2-Pass Width-4 Hardware KAN (RC0 layer 0 -> hidH -> RC1 layer 1 -> outB)!
     *   Layer 0: LUTs=[sq(200)=156, half(50)=25, id(100)=100, id(255)=255],
     *            H0 = 1.0*156 - 0.5*25 + 0.25*255 = 156 - 12 + 63 = 207; H1 = 0.5*100 + 0.5*156 = 128
     *   Layer 1: LUTs=[half(207)=103, sq(128)=64, id, id], O0 = 1.0*103 + 0.5*64 = 135 */
    static const uint16_t mat_kan0[16] = {
        0x100U, 0x380U, 0x000U, 0x040U,
        0x080U, 0x000U, 0x080U, 0x000U,
        0x000U, 0x100U, 0x000U, 0x000U,
        0x000U, 0x000U, 0x000U, 0x100U
    };
    static const uint16_t mat_kan1[16] = {
        0x100U, 0x080U, 0x000U, 0x000U,
        0x000U, 0x100U, 0x000U, 0x000U,
        0x000U, 0x000U, 0x100U, 0x000U,
        0x000U, 0x000U, 0x000U, 0x100U
    };
    memset((void *)(uintptr_t)hidH[0], 0x55, 2048U);
    memset((void *)(uintptr_t)outB[0], 0x55, 2048U);
    rescon_program_rect(RC0, 32U, 16U, inA, hidH, 0x006cU, 0x0007U, 0x4567U);
    rescon_load_luts(RC0, lut_sq, lut_half, lut_id, lut_id);
    rescon_load_mat16(RC0, mat_kan0);
    rescon_start(RC0, 0U);
    int okD0 = rescon_wait_stop(RC0, &pD0, NULL, NULL);
    uint8_t hD0 = rd8(hidH[0]), hD1 = rd8(hidH[1]);

    rescon_program_rect(RC1, 32U, 16U, hidH, outB, 0x006cU, 0x0007U, 0x4567U);
    rescon_load_luts(RC1, lut_half, lut_sq, lut_id, lut_id);
    rescon_load_mat16(RC1, mat_kan1);
    rescon_start(RC1, 0U);
    int okD1 = rescon_wait_stop(RC1, &pD1, NULL, NULL);
    uint8_t oD0 = rd8(outB[0]);

    /* Fallback diagnostics ONLY if okA==0 on silicon: test bit15=1, RC1 single-src, and case-2 resize */
    char diag_buf[192];
    diag_buf[0] = '\0';
    if (!okA) {
        uint32_t pF1 = 0U, pF2 = 0U, pF3 = 0U;
        uint16_t hi1 = 0U, lo1 = 0U, hi2 = 0U, lo2 = 0U, hi3 = 0U, lo3 = 0U;
        /* F1: +0x0000 bit 15 = 1 (0x800f) */
        rescon_program_rect(RC0, 32U, 16U, inA, outA, 0x006cU, 0x0007U, 0x4567U);
        rescon_load_luts(RC0, lut_id, lut_id, lut_id, lut_id);
        rescon_load_mat16(RC0, mat_id);
        rescon_start(RC0, 0x8000U);
        int okF1 = rescon_wait_stop(RC0, &pF1, &hi1, &lo1);
        /* F2: RC1 with exact font_expand_plane pattern (shared src inA[0] on all 4 ch) */
        uint32_t inS[4] = { inA[0], inA[0], inA[0], inA[0] };
        rescon_program_rect(RC1, 32U, 16U, inS, outB, 0x006cU, 0x0007U, 0x4567U);
        rescon_load_luts(RC1, lut_id, lut_id, lut_id, lut_id);
        rescon_load_mat16(RC1, mat_id);
        rescon_start(RC1, 0U);
        int okF2 = rescon_wait_stop(RC1, &pF2, &hi2, &lo2);
        /* F3: RC0 simple 1-plane resize (case 2: dma=0x0002, core=0x0000, lut=0) */
        uint32_t in1[4] = { inA[0], 0U, 0U, 0U };
        uint32_t ou1[4] = { outA[0], 0U, 0U, 0U };
        rescon_program_rect(RC0, 32U, 16U, in1, ou1, 0x0002U, 0x0000U, 0x0000U);
        rescon_start(RC0, 0U);
        int okF3 = rescon_wait_stop(RC0, &pF3, &hi3, &lo3);
        snprintf(diag_buf, sizeof(diag_buf),
                 "\nDIAG: init=(%04X,%04X,%04X) rb=(%04X,%04X,%04X) "
                 "F1_b15=%d(%04X/%04X) F2_rc1=%d(%04X/%04X) F3_rsz=%d(%04X/%04X)",
                 (unsigned)init0, (unsigned)init1000, (unsigned)init0e,
                 (unsigned)rb0, (unsigned)rb1000, (unsigned)rb1004,
                 okF1, (unsigned)hi1, (unsigned)lo1,
                 okF2, (unsigned)hi2, (unsigned)lo2,
                 okF3, (unsigned)hi3, (unsigned)lo3);
    }

    wr8(K10D_ICR_RC0, sv0);
    wr8(K10D_ICR_RC1, sv1);

    snprintf(out_buf, out_cap,
             "=== RESCON0/1 HARDWARE-KAN PROBE ===\n"
             "A_SIGN: ok=%d p=%lu st=%04X/%04X out0=%u out1=%u (150=signed10b, 255=unsigned)\n"
             "B_ORD:  ok=%d p=%lu st=%04X/%04X out0=%u (150=M*LUT KAN, 62=LUT*M MLP)\n"
             "C_DUAL: ok=(%d,%d) p=(%lu,%lu) st=(%04X/%04X,%04X/%04X) rc0=%u(exp200) rc1=%u(exp100)\n"
             "D_KAN2: ok=(%d,%d) p=(%lu,%lu) H=(%u,%u) O0=%u (exp H=207,128 O0=135)%s",
             okA, (unsigned long)pA, (unsigned)hiA, (unsigned)loA, vA0, vA1,
             okB, (unsigned long)pB, (unsigned)hiB, (unsigned)loB, vB0,
             okC0, okC1, (unsigned long)pC0, (unsigned long)pC1,
             (unsigned)hiC0, (unsigned)loC0, (unsigned)hiC1, (unsigned)loC1, vC0, vC1,
             okD0, okD1, (unsigned long)pD0, (unsigned long)pD1, hD0, hD1, oD0, diag_buf);
    return 1;
}

/* =========================================================================
 * PROBE 3: B2Y (0x40100000) Readback Audit
 * ========================================================================= */
int k10d_probe_b2y(char *out_buf, size_t out_cap) {
    snprintf(out_buf, out_cap,
             "=== B2Y 0x40100000 AUDIT ===\n"
             "CTL=%04X/%04X WB=%04X,%04X,%04X,%04X\n"
             "YNR700=%04X EDG800=%04X,%04X,%04X,%04X COR900=%04X,%04X\n"
             "GMA_A00=%04X,%04X,%04X,%04X CCM400=%04X,%04X,%04X\n"
             "SEC560=%04X,%04X,%04X,%04X B02=%04X,%04X,%04X",
             rd16(0x40100000U), rd16(0x40100002U),
             rd16(0x40100140U), rd16(0x40100142U), rd16(0x40100144U), rd16(0x40100146U),
             rd16(0x40100700U),
             rd16(0x40100800U), rd16(0x40100802U), rd16(0x40100804U), rd16(0x4010080eU),
             rd16(0x40100900U), rd16(0x40100902U),
             rd16(0x40100a00U), rd16(0x40100a02U), rd16(0x40100a04U), rd16(0x40100a06U),
             rd16(0x40100400U), rd16(0x40100402U), rd16(0x4010040aU),
             rd16(0x40100560U), rd16(0x40100562U), rd16(0x40100568U), rd16(0x40100570U),
             rd16(0x40100b02U), rd16(0x40100b04U), rd16(0x40100b06U));
    return 1;
}

/* =========================================================================
 * BENCHMARK 4 (Slice #50): Full 10.04 MP Real-Silicon Timing for:
 *   1. 0x400A0000 Mode-3 8x8 2D-DCT (1x 3872x2592 single-shot + 4x 3872x648)
 *   2. 0x40020000 RESCON0 single-unit (4x 3872x648 4-plane LUT(M*x) = 10.04 MP)
 *   3. 0x40020000 + 0x400F0000 Dual-RESCON parallel (2x2 strips = 10.04 MP)
 * Reuses existing Pool-1 PRIME media arena (zero extra alloc, strictly non-destructive to NOR/SD).
 * ========================================================================= */
static int dct_wait_long(uint32_t max_polls, uint32_t *polls_out) {
    uint32_t p = 0U;
    for (p = 1U; p <= max_polls; p++) {
        if ((rd16(0x400a0032U) & 0x8000U) != 0U) break;
        if ((p & 4095U) == 0U && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
    }
    wr16(0x400a0000U, 0x0000U);
    wr16(0x400a0032U, 0x8000U);
    wr16(0x400a0030U, 0x0000U);
    if (polls_out) *polls_out = p;
    return p <= max_polls;
}

static int rescon_wait_long(uint32_t rc, uint32_t max_polls) {
    uint32_t p = 0U;
    for (p = 1U; p <= max_polls; p++) {
        if ((rd16(rc + 0x1ffeU) & 0x8000U) != 0U || (rd16(rc + 0x000eU) & 0x0008U) != 0U) break;
        if ((p & 4095U) == 0U && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
    }
    wr16(rc + 0x1ffcU, 0x0000U);
    wr16(rc + 0x0010U, 0x0000U);
    wr16(rc + 0x1000U, rd16(rc + 0x1000U) & 0x007fU);
    wr16(rc + 0x0000U, rd16(rc + 0x0000U) & 0x00e7U);
    wr16(rc + 0x1ffeU, 0x8000U);
    wr16(rc + 0x000eU, 0x0008U);
    return p <= max_polls;
}

int k10d_bench_prime(char *out_buf, size_t out_cap) {
    uint32_t arena = k10d_prime_get_arena_base();
    if (!arena) {
        snprintf(out_buf, out_cap, "ERR: PRIME arena alloc failed");
        return 0;
    }
    /* Non-overlapping 10.04 MB regions inside 60.75 MB arena:
     *   bufA = arena + 0x0000000 (16 MB RAW region)
     *   bufB = arena + 0x1000000 (20 MB Y+Cb+Cr region) */
    uint32_t bufA = arena;
    uint32_t bufB = arena + 0x1000000U;
    const uint16_t W = 3872U, H_FULL = 2592U, H_STRIP = 648U;
    const uint32_t PLANE_STRIP = (uint32_t)W * (uint32_t)H_STRIP; /* 2,509,056 B (~2.39 MB) */

    /* ---- 1. 0x400A0000 Mode-3 8x8 DCT (3872x2592 single-shot + 4x 3872x648) ---- */
    uint8_t sv_dct = rd8(K10D_ICR_DCT);
    wr8(K10D_ICR_DCT, 0x1fU);
    for (int i = 0; i < 64; i++) {
        wr16(0x400a0100U + (uint32_t)i * 2U, 0x100U);
        wr16(0x400a0200U + (uint32_t)i * 2U, 0x000U);
    }
    for (int i = 0; i < 17; i++) wr16(0x400a0180U + (uint32_t)i * 2U, 0x000U);

    uint32_t t0 = k10d_uptime_ms_low();
    wr16(0x400a0000U, 0x0000U);
    wr16(0x400a0030U, 0x0000U);
    wr16(0x400a0032U, 0x8000U);
    wr16(0x400a0002U, W & 0x1ff0U);
    wr16(0x400a0004U, W & 0x1ff8U);
    wr16(0x400a0006U, H_FULL & 0x0ff8U);
    wr32(0x400a0008U, bufA & 0x3ffffff0U);
    wr16(0x400a0012U, W & 0x1ff0U);
    wr32(0x400a0018U, bufB & 0x3ffffff0U);
    wr16(0x400a0020U, 0x8000U);
    wr16(0x400a0030U, 0x8000U);
    wr16(0x400a0000U, 0x4000U);
    int ok_dct1 = dct_wait_long(2000000U, NULL);
    uint32_t dt_dct1 = k10d_uptime_ms_low() - t0;

    t0 = k10d_uptime_ms_low();
    int ok_dct4 = 1;
    for (uint32_t s = 0U; s < 4U; s++) {
        uint32_t off = s * PLANE_STRIP;
        wr16(0x400a0000U, 0x0000U);
        wr16(0x400a0030U, 0x0000U);
        wr16(0x400a0032U, 0x8000U);
        wr16(0x400a0002U, W & 0x1ff0U);
        wr16(0x400a0004U, W & 0x1ff8U);
        wr16(0x400a0006U, H_STRIP & 0x0ff8U);
        wr32(0x400a0008U, (bufA + off) & 0x3ffffff0U);
        wr16(0x400a0012U, W & 0x1ff0U);
        wr32(0x400a0018U, (bufB + off) & 0x3ffffff0U);
        wr16(0x400a0020U, 0x8000U);
        wr16(0x400a0030U, 0x8000U);
        wr16(0x400a0000U, 0x4000U);
        if (!dct_wait_long(1000000U, NULL)) { ok_dct4 = 0; break; }
    }
    uint32_t dt_dct4 = k10d_uptime_ms_low() - t0;
    wr8(K10D_ICR_DCT, sv_dct);

    /* ---- 2. RESCON0 single (4x 3872x648 4-plane) & Dual RESCON0+1 parallel ---- */
    uint8_t sv0 = rd8(K10D_ICR_RC0), sv1 = rd8(K10D_ICR_RC1);
    wr8(K10D_ICR_RC0, 0x1fU);
    wr8(K10D_ICR_RC1, 0x1fU);
    const uint32_t RC0 = 0x40020000U, RC1 = 0x400f0000U;

    uint8_t lut_id[256];
    for (int i = 0; i < 256; i++) lut_id[i] = (uint8_t)i;
    static const uint16_t mat_id[16] = {
        0x100U, 0U, 0U, 0U,  0U, 0x100U, 0U, 0U,
        0U, 0U, 0x100U, 0U,  0U, 0U, 0U, 0x100U
    };
    const uint32_t PSTR = (PLANE_STRIP + 255U) & ~255U; /* 2,509,056 aligned */
    uint32_t in0[4]  = { bufA + 0U * PSTR, bufA + 1U * PSTR, bufA + 2U * PSTR, bufA + 3U * PSTR };
    uint32_t out0[4] = { bufB + 0U * PSTR, bufB + 1U * PSTR, bufB + 2U * PSTR, bufB + 3U * PSTR };
    uint32_t out1[4] = { bufB + 4U * PSTR, bufB + 5U * PSTR, bufB + 6U * PSTR, bufB + 7U * PSTR };

    rescon_load_luts(RC0, lut_id, lut_id, lut_id, lut_id);
    rescon_load_mat16(RC0, mat_id);
    rescon_load_luts(RC1, lut_id, lut_id, lut_id, lut_id);
    rescon_load_mat16(RC1, mat_id);

    t0 = k10d_uptime_ms_low();
    int ok_rc1 = 1;
    for (uint32_t s = 0U; s < 4U; s++) {
        rescon_program_rect(RC0, W, H_STRIP, in0, out0, 0x006cU, 0x0007U, 0x4567U);
        rescon_start(RC0, 0U);
        if (!rescon_wait_long(RC0, 2000000U)) { ok_rc1 = 0; break; }
    }
    uint32_t dt_rc1 = k10d_uptime_ms_low() - t0;

    t0 = k10d_uptime_ms_low();
    int ok_rc2 = 1;
    for (uint32_t s = 0U; s < 2U; s++) {
        rescon_program_rect(RC0, W, H_STRIP, in0, out0, 0x006cU, 0x0007U, 0x4567U);
        rescon_program_rect(RC1, W, H_STRIP, in0, out1, 0x006cU, 0x0007U, 0x4567U);
        rescon_start(RC0, 0U);
        rescon_start(RC1, 0U);
        int a = rescon_wait_long(RC0, 2000000U);
        int b = rescon_wait_long(RC1, 2000000U);
        if (!a || !b) { ok_rc2 = 0; break; }
    }
    uint32_t dt_rc2 = k10d_uptime_ms_low() - t0;

    wr8(K10D_ICR_RC0, sv0);
    wr8(K10D_ICR_RC1, sv1);

    snprintf(out_buf, out_cap,
             "=== 10.04 MP PRIME HW BENCHMARK (3872x2592) ===\n"
             "DCT_400A_1SHOT: ok=%d ms=%lu\n"
             "DCT_400A_4STRIP: ok=%d ms=%lu\n"
             "RESCON0_10MP_4P: ok=%d ms=%lu\n"
             "RESCON_DUAL_10MP_4P: ok=%d ms=%lu",
             ok_dct1, (unsigned long)dt_dct1,
             ok_dct4, (unsigned long)dt_dct4,
             ok_rc1, (unsigned long)dt_rc1,
             ok_rc2, (unsigned long)dt_rc2);
    return (ok_dct1 || ok_rc1) ? 1 : 0;
}
