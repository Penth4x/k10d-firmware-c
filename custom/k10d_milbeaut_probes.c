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
#include "k10d_rtos_bridge.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>

extern void    *get_system_heap(void);
extern uint32_t mempool_get_block(void *heap, void *size, int pool_idx);
extern int      k10d_sdfs_write_buf(const char *path, const void *buf, uint32_t len);

/* FR30 ICR addresses (priority 0x1f = masked) */
#define K10D_ICR_DCT     0x00000455U /* vec 37: 0x400A0000 */
#define K10D_ICR_RC0     0x00000457U /* vec 39: 0x40020000 */
#define K10D_ICR_RC1     0x00000458U /* vec 40: 0x400F0000 */

static inline uint8_t  rd8(uint32_t a)  { return *(volatile uint8_t *)(uintptr_t)a; }
static inline uint16_t rd16(uint32_t a) { return *(volatile uint16_t *)(uintptr_t)a; }
static inline void wr8(uint32_t a, uint8_t v)   { *(volatile uint8_t *)(uintptr_t)a = v; }
static inline void wr16(uint32_t a, uint16_t v) { *(volatile uint16_t *)(uintptr_t)a = v; }
static inline void wr32(uint32_t a, uint32_t v) { *(volatile uint32_t *)(uintptr_t)a = v; }

/* Persistent 8 KiB 256-byte-aligned scratch buffer in Pool 0 (.bss pointer in SDRAM) */
static uint32_t g_probe_scratch_va;

static uint32_t ensure_probe_scratch(void) {
    if (g_probe_scratch_va != 0U) return g_probe_scratch_va;
    void *hp = get_system_heap();
    if (!hp) return 0U;
    uint32_t blk = mempool_get_block(hp, (void *)(uintptr_t)(8192U + 256U), 0);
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

static int dct_run_pass(uint32_t src_va, uint32_t dst_va, uint16_t mode_bits, uint8_t bank,
                        const uint16_t lut_a[64], const uint16_t lut_b[17], const uint16_t lut_c[64],
                        uint32_t *polls_out, uint16_t *st_out, uint16_t *run_out,
                        uint16_t rb_out[4]) {
    wr16(0x400a0000U, 0x0000U);
    wr16(0x400a0030U, 0x0000U);
    wr16(0x400a0032U, 0x8000U);

    wr16(0x400a0002U, 16U);
    wr16(0x400a0004U, 16U);
    wr16(0x400a0006U, 16U);
    wr32(0x400a0008U, src_va & 0x3ffffff0U);
    wr16(0x400a0012U, 16U);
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

    /* Pass 1: P1_IDENTITY (A=256, B=256, C=0) -> dst +256 */
    for (int i = 0; i < 64; i++) { la[i] = 256U; lc[i] = 0U; }
    for (int i = 0; i < 17; i++) { lb[i] = 256U; }
    dct_run_pass(base, base + 256U, 0x8000U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o1 = buf + 256U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P1_ID:   polls=%lu st=%04X run=%04X rb=(%u,%u,%u,%u) px[imp=%u,%u edg=%u,%u chk=%u,%u]\n",
                    (unsigned long)polls, st, run_after, rb[0], rb[1], rb[2], rb[3],
                    o1[0], o1[1], o1[11], o1[12], o1[8 * 16], o1[8 * 16 + 1]);

    /* Pass 2: P2_HALF_AC (A: DC=256, AC=128; B=256; C=0) -> dst +512 */
    for (int i = 0; i < 64; i++) { la[i] = (i == 0) ? 256U : 128U; lc[i] = 0U; }
    for (int i = 0; i < 17; i++) { lb[i] = 256U; }
    dct_run_pass(base, base + 512U, 0x8000U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o2 = buf + 512U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P2_HALF: polls=%lu st=%04X run=%04X rb=(%u,%u,%u,%u) px[imp=%u,%u edg=%u,%u chk=%u,%u]\n",
                    (unsigned long)polls, st, run_after, rb[0], rb[1], rb[2], rb[3],
                    o2[0], o2[1], o2[11], o2[12], o2[8 * 16], o2[8 * 16 + 1]);

    /* Pass 3: P3_STOCK_ROM (A=256/192, B=[0,256*16], C=0/2/1) -> dst +768 */
    for (int i = 0; i < 64; i++) {
        int u = i & 7, v = i >> 3;
        la[i] = (i == 0) ? 256U : 192U;
        lc[i] = (i == 0) ? 0U : ((u + v <= 7) ? 2U : 1U);
    }
    for (int i = 0; i < 17; i++) { lb[i] = (i == 0) ? 0U : 256U; }
    dct_run_pass(base, base + 768U, 0x8000U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o3 = buf + 768U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P3_ROM:  polls=%lu st=%04X run=%04X rb=(%u,%u,%u,%u) px[imp=%u,%u edg=%u,%u chk=%u,%u]\n",
                    (unsigned long)polls, st, run_after, rb[0], rb[1], rb[2], rb[3],
                    o3[0], o3[1], o3[11], o3[12], o3[8 * 16], o3[8 * 16 + 1]);

    /* Pass 4: P4_THR32_CORING (A=256, B=[0,0,0,0,128,256..], C=32) -> dst +1024 */
    for (int i = 0; i < 64; i++) { la[i] = 256U; lc[i] = (i == 0) ? 0U : 32U; }
    for (int i = 0; i < 17; i++) { lb[i] = (i < 4) ? 0U : ((i == 4) ? 128U : 256U); }
    dct_run_pass(base, base + 1024U, 0x8000U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o4 = buf + 1024U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P4_THR:  polls=%lu st=%04X run=%04X rb=(%u,%u,%u,%u) px[imp=%u,%u edg=%u,%u chk=%u,%u]\n",
                    (unsigned long)polls, st, run_after, rb[0], rb[1], rb[2], rb[3],
                    o4[0], o4[1], o4[11], o4[12], o4[8 * 16], o4[8 * 16 + 1]);

    /* Pass 5: P5_MODE0_BYPASS (mode 0x0800, no LUTs) -> dst +1280 */
    dct_run_pass(base, base + 1280U, 0x0800U, 0U, la, lb, lc, &polls, &st, &run_after, rb);
    const uint8_t *o5 = buf + 1280U;
    pos += snprintf(out_buf + pos, (pos < (int)out_cap) ? out_cap - (size_t)pos : 0U,
                    "P5_M0:   polls=%lu st=%04X run=%04X px[imp=%u,%u edg=%u,%u chk=%u,%u]\n",
                    (unsigned long)polls, st, run_after,
                    o5[0], o5[1], o5[11], o5[12], o5[8 * 16], o5[8 * 16 + 1]);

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

static void rescon_program_16x16(uint32_t rc, const uint32_t in_va[4], const uint32_t out_va[4]) {
    /* Stop core & DMA cleanly before programming */
    wr16(rc + 0x0000U, 0x0000U);
    wr16(rc + 0x1000U, 0x0000U);
    wr16(rc + 0x1ffcU, 0x0000U);
    wr16(rc + 0x1ffeU, 0x8000U);
    wr16(rc + 0x000eU, 0x0008U);

    /* Exact Stock case 0x16 (4x4 matrix + 4 LUTs) from prime_rescon_sched_program_ch:
     *   +0x1000 mode = 0x006c (bit0=0), +0x0000 mode = 0x0007 (4x4 matrix) */
    wr16(rc + 0x1000U, 0x006cU);
    wr16(rc + 0x0000U, 0x0007U);
    wr16(rc + 0x1004U, 0x3210U); /* plane_sel: p3=3,p2=2,p1=1,p0=0 */

    /* Strides & dims (out=+0x1030/+0x1034, in=+0x1032/+0x1036) */
    wr16(rc + 0x1030U, 16U);
    wr16(rc + 0x1034U, 16U);
    wr16(rc + 0x1032U, 16U);
    wr16(rc + 0x1036U, 16U);

    /* Addresses: addr_lo (+0x1008+8k) = out, addr_hi (+0x100c+8k) = in (16B-aligned 30-bit) */
    for (int k = 0; k < 4; k++) {
        wr32(rc + 0x1008U + (uint32_t)k * 8U, out_va[k] & 0x3ffffff0U);
        wr32(rc + 0x100cU + (uint32_t)k * 8U, in_va[k]  & 0x3ffffff0U);
    }

    /* Core geometry: 16x16 1:1 (exact Stock prime_rescon_sched_start_4x4 case 0x16):
     *   +0x0002/+0x0004 = V/H initial phase (0, 0)
     *   +0x0006/+0x0008 = out height (16), out width (16)
     *   +0x000a/+0x000c = V/H resize step in 8.8 fixed-point (0x0100 = 1.0x!)
     *   +0x0016         = per-channel LUT enable + select (0x4567 = ch0..3 enabled -> LUT0..3)
     *   +0x0020..+0x0036, +0x0058 = 0 */
    wr16(rc + 0x0002U, 0U);
    wr16(rc + 0x0004U, 0U);
    wr16(rc + 0x0006U, 16U);
    wr16(rc + 0x0008U, 16U);
    wr16(rc + 0x000aU, 0x0100U);
    wr16(rc + 0x000cU, 0x0100U);
    wr16(rc + 0x0016U, 0x4567U);
    wr16(rc + 0x0020U, 0U);
    wr16(rc + 0x0022U, 0U);
    wr16(rc + 0x0024U, 0U);
    wr16(rc + 0x0026U, 0U);
    wr16(rc + 0x0028U, 0U);
    wr16(rc + 0x0030U, 0U);
    wr16(rc + 0x0032U, 0U);
    wr16(rc + 0x0034U, 0U);
    wr16(rc + 0x0036U, 0U);
    wr16(rc + 0x0058U, 0U);
}

static void rescon_start(uint32_t rc) {
    wr16(rc + 0x1ffeU, 0x8000U);
    wr16(rc + 0x000eU, 0x0008U);
    wr16(rc + 0x1ffcU, 0x8000U);
    wr16(rc + 0x0010U, 0x0008U);
    wr16(rc + 0x1000U, rd16(rc + 0x1000U) | 0x4000U); /* DMA run bit 14 (prime_isp_sub2820_set_run) */
    wr16(rc + 0x0000U, (rd16(rc + 0x0000U) & 0x80e7U) | 0x0008U); /* Core start bit 3 (prime_isp_sub28b4_set_ctrl_bit3!) */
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
    wr16(rc + 0x1000U, rd16(rc + 0x1000U) & 0x007fU);
    wr16(rc + 0x0000U, rd16(rc + 0x0000U) & 0x00e7U);
    wr16(rc + 0x1ffeU, 0x8000U);
    wr16(rc + 0x000eU, 0x0008U);
    wr16(rc + 0x1ffcU, 0x0000U);
    wr16(rc + 0x0010U, 0x0000U);
    if (polls_out) *polls_out = polls;
    return polls > 0U;
}

int k10d_probe_rescon(char *out_buf, size_t out_cap) {
    uint32_t base = ensure_probe_scratch();
    if (!base) {
        snprintf(out_buf, out_cap, "ERR: Pool 0 scratch alloc failed");
        return 0;
    }
    /* Use upper 4 KiB of our 8 KiB scratch buffer (+0x1000..+0x1fff) */
    uint32_t s = base + 0x1000U;
    uint32_t inA[4]  = { s + 0x000U, s + 0x100U, s + 0x200U, s + 0x300U };
    uint32_t outA[4] = { s + 0x400U, s + 0x500U, s + 0x600U, s + 0x700U };
    uint32_t outB[4] = { s + 0x800U, s + 0x900U, s + 0xa00U, s + 0xb00U };

    memset((void *)(uintptr_t)inA[0], 200, 256U);
    memset((void *)(uintptr_t)inA[1],  50, 256U);
    memset((void *)(uintptr_t)inA[2], 100, 256U);
    memset((void *)(uintptr_t)inA[3], 255, 256U);

    uint8_t lut_id[256], lut_half[256], lut_c200[256];
    for (int i = 0; i < 256; i++) {
        lut_id[i]   = (uint8_t)i;
        lut_half[i] = (uint8_t)(i >> 1);
        lut_c200[i] = 200U;
    }

    uint8_t sv0 = rd8(K10D_ICR_RC0);
    uint8_t sv1 = rd8(K10D_ICR_RC1);
    wr8(K10D_ICR_RC0, 0x1fU);
    wr8(K10D_ICR_RC1, 0x1fU);

    const uint32_t RC0 = 0x40020000U;
    const uint32_t RC1 = 0x400f0000U;
    uint32_t pA = 0U, pB = 0U, pC0 = 0U, pC1 = 0U;
    uint16_t hiA = 0U, loA = 0U, hiB = 0U, loB = 0U, hiC0 = 0U, loC0 = 0U, hiC1 = 0U, loC1 = 0U;

    /* PROBE A: Signedness of 10-bit matrix (row0 = [+1.0, -1.0 (0x300), 0, 0]) -> 150 if signed, 255 if unsigned */
    static const uint16_t mat_A[16] = {
        0x100U, 0x300U, 0U, 0U,
        0x100U, 0x100U, 0U, 0U,
        0U,     0U,     0x100U, 0U,
        0U,     0U,     0U,     0x100U
    };
    memset((void *)(uintptr_t)outA[0], 0x55, 1024U);
    rescon_program_16x16(RC0, inA, outA);
    rescon_load_luts(RC0, lut_id, lut_id, lut_id, lut_id);
    rescon_load_mat16(RC0, mat_A);
    rescon_start(RC0);
    int okA = rescon_wait_stop(RC0, &pA, &hiA, &loA);
    uint8_t vA0 = rd8(outA[0]), vA1 = rd8(outA[1]);

    /* PROBE B: Execution order: M*LUT(x)=150 vs LUT(M*x)=62 */
    static const uint16_t mat_B[16] = {
        0x080U, 0x080U, 0U, 0U,
        0U,     0x100U, 0U, 0U,
        0U,     0U,     0x100U, 0U,
        0U,     0U,     0U,     0x100U
    };
    memset((void *)(uintptr_t)outA[0], 0x55, 1024U);
    rescon_program_16x16(RC0, inA, outA);
    rescon_load_luts(RC0, lut_half, lut_c200, lut_id, lut_id);
    rescon_load_mat16(RC0, mat_B);
    rescon_start(RC0);
    int okB = rescon_wait_stop(RC0, &pB, &hiB, &loB);
    uint8_t vB0 = rd8(outA[0]);

    /* PROBE C: Dual-unit concurrency (RC0 + RC1 started back-to-back!) */
    static const uint16_t mat_id[16] = {
        0x100U, 0U, 0U, 0U,
        0U, 0x100U, 0U, 0U,
        0U, 0U, 0x100U, 0U,
        0U, 0U, 0U, 0x100U
    };
    memset((void *)(uintptr_t)outA[0], 0x55, 1024U);
    memset((void *)(uintptr_t)outB[0], 0x55, 1024U);
    rescon_program_16x16(RC0, inA, outA);
    rescon_load_luts(RC0, lut_id, lut_id, lut_id, lut_id);
    rescon_load_mat16(RC0, mat_id);
    rescon_program_16x16(RC1, inA, outB);
    rescon_load_luts(RC1, lut_half, lut_id, lut_id, lut_id);
    rescon_load_mat16(RC1, mat_id);

    rescon_start(RC0);
    rescon_start(RC1);
    int okC0 = rescon_wait_stop(RC0, &pC0, &hiC0, &loC0);
    int okC1 = rescon_wait_stop(RC1, &pC1, &hiC1, &loC1);
    uint8_t vC0 = rd8(outA[0]), vC1 = rd8(outB[0]);

    wr8(K10D_ICR_RC0, sv0);
    wr8(K10D_ICR_RC1, sv1);

    snprintf(out_buf, out_cap,
             "=== RESCON0/1 PROBE ===\n"
             "A_SIGN: ok=%d p=%lu st=%04X/%04X out0=%u out1=%u (150=signed10b, 255=unsigned)\n"
             "B_ORD:  ok=%d p=%lu st=%04X/%04X out0=%u (150=M*LUT, 62=LUT*M)\n"
             "C_DUAL: ok=(%d,%d) p=(%lu,%lu) st=(%04X/%04X,%04X/%04X) rc0=%u(exp200) rc1=%u(exp100)",
             okA, (unsigned long)pA, (unsigned)hiA, (unsigned)loA, vA0, vA1,
             okB, (unsigned long)pB, (unsigned)hiB, (unsigned)loB, vB0,
             okC0, okC1, (unsigned long)pC0, (unsigned long)pC1,
             (unsigned)hiC0, (unsigned)loC0, (unsigned)hiC1, (unsigned)loC1, vC0, vC1);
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
