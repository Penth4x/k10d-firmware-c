/*
 * Pentax K10D Milbeaut M-4 (FR60) Cached-ROM Core Benchmark Harness (K10D_CORE_BENCH=1)
 *
 * Implements Sections A..G of /home/memorai/k10d-bench/k10d_core_bench_spec.md:
 *   - Every kernel runs warm (pass 1 warm-up, pass 2 timed) from cached NOR ROM.
 *   - Every kernel is paired with its exact matched nop / loop-tail control.
 *   - Section G1 runs BOTH the legacy byte-loop Grain (with GCC @r15 stack spill) AND
 *     the Slice #72b 32-bit out-of-place Grain+Vignette loop on normal SDRAM stack vs
 *     on-chip SRAM stack (0x6a007b00, 3 KB ISR headroom in untouched 0x6a005000..7eff).
 *   - ZERO writable .data globals (all mutable state in SDRAM .bss).
 */
#ifdef K10D_CORE_BENCH

#include "k10d_core_bench.h"
#include "k10d_prime_media.h"
#include "k10d_rtos_bridge.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

extern uint32_t k10d_uptime_ms_low(void);
extern int      k10d_sdfs_write_buf(const char *path, const void *buf, uint32_t len);
extern void     k10d_lab_fast_memcpy_u32(void *dst, const void *src, size_t n);

/* Untouched on-chip SRAM region (highest stock RTOS symbol is 0x6a003aa8):
 *   0x6a007c00..0x6a007cff (256 B): SRAM data scratch for Section C
 *   0x6a006c00..0x6a007bff (4 KB):  temporary SRAM stack (top = 0x6a007b00, 3.75 KB ISR headroom!) */
#define BENCH_SRAM_DATA_VA   0x6a007c00U
#define BENCH_SRAM_STACK_TOP 0x6a007b00U
#define BENCH_SRAM_SAVE_BASE 0x6a007000U
#define BENCH_SRAM_SAVE_BYTES 0x0d00U  /* 3328 B covering 0x6a007000..0x6a007cff */

/* Assembly symbols from k10d_core_bench.S */
extern const uint8_t bench_a1_start[];
extern const uint8_t bench_a1_end[];
extern const uint8_t bench_a2_s16_start[];
extern const uint8_t bench_a2_s16_end[];
extern const uint8_t bench_a2_s32_start[];
extern const uint8_t bench_a2_s32_end[];
extern const uint8_t bench_a2_s64_start[];
extern const uint8_t bench_a2_s64_end[];

extern uint32_t bench_a1_run(uint32_t iters, uint32_t entry_addr);
extern uint32_t bench_a_ctrl(uint32_t iters);

typedef uint32_t (*bench_fn1_t)(uint32_t iters);
typedef uint32_t (*bench_fn2_t)(uint32_t iters, uint32_t arg1);

extern uint32_t bench_ctrl_n8(uint32_t iters);
extern uint32_t bench_ctrl_n9(uint32_t iters);
extern uint32_t bench_ctrl_n16(uint32_t iters);
extern uint32_t bench_ctrl_n17(uint32_t iters);
extern uint32_t bench_ctrl_n24(uint32_t iters);
extern uint32_t bench_ctrl_n32(uint32_t iters);
extern uint32_t bench_ctrl_n40(uint32_t iters);
extern uint32_t bench_ctrl_n48(uint32_t iters);
extern uint32_t bench_ctrl_n56(uint32_t iters);
extern uint32_t bench_ctrl_n64(uint32_t iters);

extern uint32_t bench_b1_add_dep(uint32_t iters);
extern uint32_t bench_b2_add_indep(uint32_t iters);
extern uint32_t bench_b3_lsl(uint32_t iters);
extern uint32_t bench_b3_asr(uint32_t iters);
extern uint32_t bench_b3_extub(uint32_t iters);
extern uint32_t bench_b3_extsb(uint32_t iters);
extern uint32_t bench_b3_extuh(uint32_t iters);
extern uint32_t bench_b3_extsh(uint32_t iters);
extern uint32_t bench_b4_ldi8(uint32_t iters);
extern uint32_t bench_b4_ldi20(uint32_t iters);
extern uint32_t bench_b4_ldi32(uint32_t iters);

extern uint32_t bench_c1_ld_n0(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c1_ld_n1(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c1_ld_n2(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c1_ld_n3(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c2_ldub_n0(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c2_ldub_n1(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c2_ldub_n2(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c2_ldub_n3(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c2_lduh_n0(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c2_lduh_n1(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c2_lduh_n2(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c2_lduh_n3(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c4_base(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c4_r13(uint32_t iters, uint32_t ptr);
extern uint32_t bench_c4_r14(uint32_t iters, uint32_t ptr);

extern uint32_t bench_d1_mul_n0(uint32_t iters);
extern uint32_t bench_d1_mul_n1(uint32_t iters);
extern uint32_t bench_d1_mul_n2(uint32_t iters);
extern uint32_t bench_d1_mul_n3(uint32_t iters);
extern uint32_t bench_d1_mul_n4(uint32_t iters);
extern uint32_t bench_d1_mul_n5(uint32_t iters);
extern uint32_t bench_d2_mulu_n0(uint32_t iters);
extern uint32_t bench_d2_mulu_n1(uint32_t iters);
extern uint32_t bench_d2_mulu_n2(uint32_t iters);
extern uint32_t bench_d2_mulu_n3(uint32_t iters);
extern uint32_t bench_d2_mulu_n4(uint32_t iters);
extern uint32_t bench_d2_mulu_n5(uint32_t iters);
extern uint32_t bench_d2_mulh_n0(uint32_t iters);
extern uint32_t bench_d2_mulh_n1(uint32_t iters);
extern uint32_t bench_d2_mulh_n2(uint32_t iters);
extern uint32_t bench_d2_mulh_n3(uint32_t iters);
extern uint32_t bench_d2_mulh_n4(uint32_t iters);
extern uint32_t bench_d2_mulh_n5(uint32_t iters);
extern uint32_t bench_d2_muluh_n0(uint32_t iters);
extern uint32_t bench_d2_muluh_n1(uint32_t iters);
extern uint32_t bench_d2_muluh_n2(uint32_t iters);
extern uint32_t bench_d2_muluh_n3(uint32_t iters);
extern uint32_t bench_d2_muluh_n4(uint32_t iters);
extern uint32_t bench_d2_muluh_n5(uint32_t iters);
extern uint32_t bench_d3_div_full(uint32_t iters);
extern uint32_t bench_d3_div_ctrl(uint32_t iters);
extern uint32_t bench_d3_div1_32(uint32_t iters);

extern uint32_t bench_e1_beq_taken(uint32_t iters);
extern uint32_t bench_e1_beq_ntaken(uint32_t iters);
extern uint32_t bench_e2_beqd_taken(uint32_t iters);
extern uint32_t bench_e2_beqd_ntaken(uint32_t iters);
extern uint32_t bench_e3_bra(uint32_t iters);
extern uint32_t bench_e3_brad(uint32_t iters);
extern uint32_t bench_e4_call_ret(uint32_t iters);
extern uint32_t bench_e4_calld_retd(uint32_t iters);
extern uint32_t bench_e5_call_ind(uint32_t iters);
extern uint32_t bench_e5_calld_ind(uint32_t iters);
extern uint32_t bench_e5_jmp_ind(uint32_t iters);

extern uint32_t bench_f_stm1_1(uint32_t iters, uint32_t sp_or_0);
extern uint32_t bench_f_stm1_4(uint32_t iters, uint32_t sp_or_0);
extern uint32_t bench_f_stm1_7(uint32_t iters, uint32_t sp_or_0);
extern uint32_t bench_f_stm0_1(uint32_t iters, uint32_t sp_or_0);
extern uint32_t bench_f_stm0_4(uint32_t iters, uint32_t sp_or_0);
extern uint32_t bench_f_stm0_8(uint32_t iters, uint32_t sp_or_0);
extern uint32_t bench_f_st1(uint32_t iters, uint32_t sp_or_0);
extern uint32_t bench_f_st4(uint32_t iters, uint32_t sp_or_0);
extern uint32_t bench_f_st8(uint32_t iters, uint32_t sp_or_0);

extern uint32_t bench_call_on_stack(uint32_t new_sp, void (*fn)(void *), void *arg);

/* Mutable scratch strictly in .bss (0 NOR .data) */
static uint32_t g_bench_sdram_data[16] __attribute__((aligned(64)));
static uint8_t  g_bench_sram_backup[BENCH_SRAM_SAVE_BYTES];
static char     g_bench_csv[16384];
static uint32_t g_bench_csv_len;
static volatile uint32_t g_bench_sink;

static void bench_yield(void) {
    if (k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
}

static void csv_append(const char *line) {
    size_t n = strlen(line);
    if (g_bench_csv_len + n + 1U < sizeof(g_bench_csv)) {
        memcpy(g_bench_csv + g_bench_csv_len, line, n);
        g_bench_csv_len += (uint32_t)n;
        g_bench_csv[g_bench_csv_len] = '\0';
    }
}

const char *k10d_core_bench_get_csv(uint32_t *len_out) {
    if (len_out) *len_out = g_bench_csv_len;
    return g_bench_csv;
}

static void csv_row(const char *name, uint32_t iters, uint32_t insns_per_iter,
                    uint32_t ms_k, uint32_t ms_c) {
    char buf[128];
    snprintf(buf, sizeof(buf), "%s,%u,%u,%u,%u\r\n",
             name, (unsigned)iters, (unsigned)insns_per_iter,
             (unsigned)ms_k, (unsigned)ms_c);
    csv_append(buf);
}

static uint32_t scale_iters(uint32_t base, uint32_t div) {
    if (div <= 1U) return base;
    uint32_t v = base / div;
    return v ? v : 1U;
}

static int want_sec(const char *filter, char sec) {
    if (!filter || filter[0] == '\0') return 1;
    if (filter[0] == 'a' || filter[0] == 'A') {
        if (filter[1] == 'l' || filter[1] == 'L') return 1; /* "all" */
    }
    for (const char *p = filter; *p; p++) {
        char c = *p;
        if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
        if (c == sec) return 1;
    }
    return 0;
}

static void run_fn1(const char *name, bench_fn1_t fn, bench_fn1_t ctrl,
                    uint32_t iters, uint32_t insns_per_iter, uint32_t div) {
    uint32_t n = scale_iters(iters, div);
    uint32_t warm = (n > 2000U) ? 2000U : n;
    /* Warm pass 1, timed pass 2 */
    g_bench_sink ^= fn(warm);
    bench_yield();
    uint32_t t0 = k10d_uptime_ms_low();
    g_bench_sink ^= fn(n);
    uint32_t ms_k = k10d_uptime_ms_low() - t0;

    g_bench_sink ^= ctrl(warm);
    bench_yield();
    t0 = k10d_uptime_ms_low();
    g_bench_sink ^= ctrl(n);
    uint32_t ms_c = k10d_uptime_ms_low() - t0;

    csv_row(name, n, insns_per_iter, ms_k, ms_c);
}

static void run_fn2(const char *name, bench_fn2_t fn, uint32_t arg1, bench_fn1_t ctrl,
                    uint32_t iters, uint32_t insns_per_iter, uint32_t div) {
    uint32_t n = scale_iters(iters, div);
    uint32_t warm = (n > 2000U) ? 2000U : n;
    g_bench_sink ^= fn(warm, arg1);
    bench_yield();
    uint32_t t0 = k10d_uptime_ms_low();
    g_bench_sink ^= fn(n, arg1);
    uint32_t ms_k = k10d_uptime_ms_low() - t0;

    g_bench_sink ^= ctrl(warm);
    bench_yield();
    t0 = k10d_uptime_ms_low();
    g_bench_sink ^= ctrl(n);
    uint32_t ms_c = k10d_uptime_ms_low() - t0;

    csv_row(name, n, insns_per_iter, ms_k, ms_c);
}

/* ---- Section G1: Exact Grain loops (byte RMW with GCC @r15 spill vs 32-bit u32) ---- */
static inline int32_t bench_clamp_i(int32_t v, int32_t lo, int32_t hi) {
    return (v < lo) ? lo : (v > hi) ? hi : v;
}

typedef struct {
    uint8_t *py;
    uint8_t *stage;
    uint32_t w;
    uint32_t h;
} bench_grain_ctx_t;

static void __attribute__((noinline)) bench_grain_byte_loop(void *arg) {
    bench_grain_ctx_t *c = (bench_grain_ctx_t *)arg;
    uint8_t *py_base = c->py;
    uint32_t w = c->w, h = c->h;
    int32_t ga = 50, va = 50;
    uint32_t s = 0x51a7c0deU ^ (7U * 0x9e3779b9U);
    int32_t cx = (int32_t)(w >> 1), cy = (int32_t)(h >> 1);
    uint32_t r2_max = (uint32_t)(((cx >> 2) * (cx >> 2)) + ((cy >> 2) * (cy >> 2)));
    if (r2_max == 0U) r2_max = 1U;
    uint32_t inv_r2 = (1U << 24) / r2_max;
    for (uint32_t y = 0U; y < h; y++) {
        int32_t dy = ((int32_t)y - cy) >> 2;
        uint32_t dy2 = (uint32_t)(dy * dy);
        uint8_t *py = py_base + y * w;
        for (uint32_t x = 0U; x < w; x++) {
            int32_t yv = py[x];
            s ^= s << 13; s ^= s >> 17; s ^= s << 5;
            int32_t n0 = (int32_t)((s & 0x3fU) + ((s >> 8) & 0x3fU) + ((s >> 16) & 0x3fU)) - 95;
            int32_t env = (yv * (272 - yv)) >> 7;
            if (env > 144) env = 144;
            yv = bench_clamp_i(yv + ((n0 * ga * env) >> 13), 0, 255);
            int32_t dx = ((int32_t)x - cx) >> 2;
            uint32_t rn2 = (((uint32_t)(dx * dx) + dy2) * inv_r2) >> 16;
            if (rn2 > 256U) rn2 = 256U;
            uint32_t fall = (rn2 * rn2) >> 8;
            int32_t gain = 256 - (int32_t)((fall * (uint32_t)va) >> 8);
            if (gain < 32) gain = 32;
            yv = (yv * gain + 128) >> 8;
            py[x] = (uint8_t)yv;
        }
    }
    g_bench_sink ^= s;
}

static void __attribute__((noinline)) bench_grain_u32_loop(void *arg) {
    bench_grain_ctx_t *c = (bench_grain_ctx_t *)arg;
    uint8_t *py_base = c->py;
    uint8_t *stage = c->stage;
    uint32_t w = c->w, h = c->h, nw = w >> 2;
    int32_t ga = 50, va = 50;
    uint32_t s = 0x51a7c0deU ^ (7U * 0x9e3779b9U);
    int32_t cx = (int32_t)(w >> 1), cy = (int32_t)(h >> 1);
    uint32_t r2_max = (uint32_t)(((cx >> 2) * (cx >> 2)) + ((cy >> 2) * (cy >> 2)));
    if (r2_max == 0U) r2_max = 1U;
    uint32_t inv_r2 = (1U << 24) / r2_max;
    for (uint32_t y = 0U; y < h; y++) {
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
            s ^= s << 13; s ^= s >> 17; s ^= s << 5;
            int32_t n0 = (int32_t)((s & 0x3fU) + ((s >> 6) & 0x3fU) + ((s >> 12) & 0x3fU)) - 95;
            int32_t n1 = (int32_t)(((s >> 14) & 0x3fU) + ((s >> 20) & 0x3fU) + ((s >> 26) & 0x3fU)) - 95;
            int32_t e0 = (y0 * (272 - y0)) >> 7; if (e0 > 144) e0 = 144;
            int32_t e1 = (y1 * (272 - y1)) >> 7; if (e1 > 144) e1 = 144;
            y0 = bench_clamp_i(y0 + ((n0 * ga * e0) >> 13), 0, 255);
            y1 = bench_clamp_i(y1 + ((n1 * ga * e1) >> 13), 0, 255);

            s ^= s << 13; s ^= s >> 17; s ^= s << 5;
            int32_t n2 = (int32_t)((s & 0x3fU) + ((s >> 6) & 0x3fU) + ((s >> 12) & 0x3fU)) - 95;
            int32_t n3 = (int32_t)(((s >> 14) & 0x3fU) + ((s >> 20) & 0x3fU) + ((s >> 26) & 0x3fU)) - 95;
            int32_t e2 = (y2 * (272 - y2)) >> 7; if (e2 > 144) e2 = 144;
            int32_t e3 = (y3 * (272 - y3)) >> 7; if (e3 > 144) e3 = 144;
            y2 = bench_clamp_i(y2 + ((n2 * ga * e2) >> 13), 0, 255);
            y3 = bench_clamp_i(y3 + ((n3 * ga * e3) >> 13), 0, 255);

            int32_t dx = ((int32_t)(x4 << 2) - cx) >> 2;
            uint32_t rn2 = (((uint32_t)(dx * dx) + dy2) * inv_r2) >> 16;
            if (rn2 > 256U) rn2 = 256U;
            uint32_t fall = (rn2 * rn2) >> 8;
            int32_t gain = 256 - (int32_t)((fall * (uint32_t)va) >> 8);
            if (gain < 32) gain = 32;
            y0 = (y0 * gain + 128) >> 8;
            y1 = (y1 * gain + 128) >> 8;
            y2 = (y2 * gain + 128) >> 8;
            y3 = (y3 * gain + 128) >> 8;
            dw[x4] = ((uint32_t)y0 << 24) | ((uint32_t)y1 << 16) | ((uint32_t)y2 << 8) | (uint32_t)y3;
        }
    }
    k10d_lab_fast_memcpy_u32(py_base, stage, (size_t)w * (size_t)h);
    g_bench_sink ^= s;
}

int k10d_core_bench_run(const char *filter, const char *sd_path, uint32_t scale_div) {
    if (scale_div == 0U) scale_div = 1U;
    g_bench_csv_len = 0U;
    g_bench_csv[0] = '\0';

    /* Save on-chip SRAM window (0x6a007000..0x6a007cff) and seed SRAM/SDRAM data words */
    const volatile uint16_t *sram_p = (const volatile uint16_t *)(uintptr_t)BENCH_SRAM_SAVE_BASE;
    uint16_t *bak_p = (uint16_t *)(void *)g_bench_sram_backup;
    for (uint32_t i = 0U; i < BENCH_SRAM_SAVE_BYTES / 2U; i++) bak_p[i] = sram_p[i];

    volatile uint32_t *sram_d = (volatile uint32_t *)(uintptr_t)BENCH_SRAM_DATA_VA;
    for (uint32_t i = 0U; i < 16U; i++) {
        sram_d[i] = 0x11223344U + i;
        g_bench_sdram_data[i] = 0x55667788U + i;
    }

    char hdr[256];
    snprintf(hdr, sizeof(hdr),
             "# K10D_CORE_BENCH a1=0x%08x s16=0x%08x s32=0x%08x s64=0x%08x sram=0x%08x sdram=0x%08x div=%u\r\n"
             "name,iterations,insns_per_iter,ms_kernel,ms_control\r\n",
             (unsigned)(uintptr_t)bench_a1_start,
             (unsigned)(uintptr_t)bench_a2_s16_start,
             (unsigned)(uintptr_t)bench_a2_s32_start,
             (unsigned)(uintptr_t)bench_a2_s64_start,
             (unsigned)BENCH_SRAM_DATA_VA,
             (unsigned)(uintptr_t)g_bench_sdram_data,
             (unsigned)scale_div);
    csv_append(hdr);

    int rows = 0;

    /* ---- SECTION A: Instruction Cache ---- */
    if (want_sec(filter, 'A')) {
        static const uint32_t a1_kbs[9] = { 1, 2, 4, 6, 8, 12, 16, 24, 32 };
        uint32_t a1_end = (uint32_t)(uintptr_t)bench_a1_end;
        for (uint32_t i = 0U; i < 9U; i++) {
            uint32_t kb = a1_kbs[i];
            uint32_t bytes = kb * 1024U;
            uint32_t insns = bytes / 2U; /* add #1,r1 = 2 B */
            /* Target ~20M insns (~240ms if cached, longer if thrashing) */
            uint32_t base_it = (kb <= 8U) ? (20000000U / insns) : (4000000U / insns);
            uint32_t n = scale_iters(base_it, scale_div);
            uint32_t warm = (n > 8U) ? 8U : n;
            uint32_t entry = a1_end - bytes;
            g_bench_sink ^= bench_a1_run(warm, entry);
            bench_yield();
            uint32_t t0 = k10d_uptime_ms_low();
            g_bench_sink ^= bench_a1_run(n, entry);
            uint32_t ms_k = k10d_uptime_ms_low() - t0;

            g_bench_sink ^= bench_a_ctrl(warm);
            bench_yield();
            t0 = k10d_uptime_ms_low();
            g_bench_sink ^= bench_a_ctrl(n);
            uint32_t ms_c = k10d_uptime_ms_low() - t0;

            char nm[32];
            snprintf(nm, sizeof(nm), "A1_straight_%uKB", (unsigned)kb);
            csv_row(nm, n, insns, ms_k, ms_c);
            rows++;
        }

        /* A2 & A3: Strided bra chains (stride 16/32/64 B x region 2/4/8/16/32 KB) */
        const struct { const char *tag; uint32_t stride; uint32_t end_va; } chains[3] = {
            { "s16", 16U, (uint32_t)(uintptr_t)bench_a2_s16_end },
            { "s32", 32U, (uint32_t)(uintptr_t)bench_a2_s32_end },
            { "s64", 64U, (uint32_t)(uintptr_t)bench_a2_s64_end },
        };
        static const uint32_t reg_kbs[5] = { 2, 4, 8, 16, 32 };
        for (uint32_t ci = 0U; ci < 3U; ci++) {
            for (uint32_t ri = 0U; ri < 5U; ri++) {
                uint32_t kb = reg_kbs[ri];
                uint32_t bytes = kb * 1024U;
                uint32_t bras = bytes / chains[ci].stride;
                /* Target ~2M bra steps for small regions, ~400k for 16-32KB (so miss fills stay <1s) */
                uint32_t base_it = (kb <= 8U) ? (2000000U / bras) : (400000U / bras);
                if (base_it < 100U) base_it = 100U;
                uint32_t n = scale_iters(base_it, scale_div);
                uint32_t warm = (n > 8U) ? 8U : n;
                uint32_t entry = chains[ci].end_va - bytes;
                g_bench_sink ^= bench_a1_run(warm, entry);
                bench_yield();
                uint32_t t0 = k10d_uptime_ms_low();
                g_bench_sink ^= bench_a1_run(n, entry);
                uint32_t ms_k = k10d_uptime_ms_low() - t0;

                g_bench_sink ^= bench_a_ctrl(warm);
                bench_yield();
                t0 = k10d_uptime_ms_low();
                g_bench_sink ^= bench_a_ctrl(n);
                uint32_t ms_c = k10d_uptime_ms_low() - t0;

                char nm[32];
                snprintf(nm, sizeof(nm), "A%u_bra_%s_%uKB", (kb == 32U) ? 2U : 3U, chains[ci].tag, (unsigned)kb);
                csv_row(nm, n, bras, ms_k, ms_c);
                rows++;
            }
        }
    }

    /* ---- SECTION B: ALU ---- */
    if (want_sec(filter, 'B')) {
        run_fn1("B1_add_dep",   bench_b1_add_dep,   bench_ctrl_n16, 2000000U, 16U, scale_div); rows++;
        run_fn1("B2_add_indep", bench_b2_add_indep, bench_ctrl_n16, 2000000U, 16U, scale_div); rows++;
        run_fn1("B3_lsl",       bench_b3_lsl,       bench_ctrl_n8,  4000000U,  8U, scale_div); rows++;
        run_fn1("B3_asr",       bench_b3_asr,       bench_ctrl_n8,  4000000U,  8U, scale_div); rows++;
        run_fn1("B3_extub",     bench_b3_extub,     bench_ctrl_n8,  4000000U,  8U, scale_div); rows++;
        run_fn1("B3_extsb",     bench_b3_extsb,     bench_ctrl_n8,  4000000U,  8U, scale_div); rows++;
        run_fn1("B3_extuh",     bench_b3_extuh,     bench_ctrl_n8,  4000000U,  8U, scale_div); rows++;
        run_fn1("B3_extsh",     bench_b3_extsh,     bench_ctrl_n8,  4000000U,  8U, scale_div); rows++;
        run_fn1("B4_ldi8",      bench_b4_ldi8,      bench_ctrl_n8,  4000000U,  8U, scale_div); rows++;
        run_fn1("B4_ldi20",     bench_b4_ldi20,     bench_ctrl_n8,  4000000U,  8U, scale_div); rows++;
        run_fn1("B4_ldi32",     bench_b4_ldi32,     bench_ctrl_n8,  4000000U,  8U, scale_div); rows++;
    }

    /* ---- SECTION C: Load-Use & Addressing Modes ---- */
    if (want_sec(filter, 'C')) {
        uint32_t sram_va  = BENCH_SRAM_DATA_VA;
        uint32_t sdram_va = (uint32_t)(uintptr_t)g_bench_sdram_data;
        run_fn2("C1_ld_sram_n0",   bench_c1_ld_n0,   sram_va,  bench_ctrl_n16, 1500000U, 16U, scale_div); rows++;
        run_fn2("C1_ld_sram_n1",   bench_c1_ld_n1,   sram_va,  bench_ctrl_n24, 1500000U, 24U, scale_div); rows++;
        run_fn2("C1_ld_sram_n2",   bench_c1_ld_n2,   sram_va,  bench_ctrl_n32, 1500000U, 32U, scale_div); rows++;
        run_fn2("C1_ld_sram_n3",   bench_c1_ld_n3,   sram_va,  bench_ctrl_n40, 1500000U, 40U, scale_div); rows++;

        run_fn2("C2_ldub_sram_n0", bench_c2_ldub_n0, sram_va,  bench_ctrl_n16, 1500000U, 16U, scale_div); rows++;
        run_fn2("C2_ldub_sram_n1", bench_c2_ldub_n1, sram_va,  bench_ctrl_n24, 1500000U, 24U, scale_div); rows++;
        run_fn2("C2_ldub_sram_n2", bench_c2_ldub_n2, sram_va,  bench_ctrl_n32, 1500000U, 32U, scale_div); rows++;
        run_fn2("C2_ldub_sram_n3", bench_c2_ldub_n3, sram_va,  bench_ctrl_n40, 1500000U, 40U, scale_div); rows++;

        run_fn2("C2_lduh_sram_n0", bench_c2_lduh_n0, sram_va,  bench_ctrl_n16, 1500000U, 16U, scale_div); rows++;
        run_fn2("C2_lduh_sram_n1", bench_c2_lduh_n1, sram_va,  bench_ctrl_n24, 1500000U, 24U, scale_div); rows++;
        run_fn2("C2_lduh_sram_n2", bench_c2_lduh_n2, sram_va,  bench_ctrl_n32, 1500000U, 32U, scale_div); rows++;
        run_fn2("C2_lduh_sram_n3", bench_c2_lduh_n3, sram_va,  bench_ctrl_n40, 1500000U, 40U, scale_div); rows++;

        run_fn2("C3_ld_sdram_n0",  bench_c1_ld_n0,   sdram_va, bench_ctrl_n16, 1000000U, 16U, scale_div); rows++;
        run_fn2("C3_ld_sdram_n1",  bench_c1_ld_n1,   sdram_va, bench_ctrl_n24, 1000000U, 24U, scale_div); rows++;
        run_fn2("C3_ld_sdram_n2",  bench_c1_ld_n2,   sdram_va, bench_ctrl_n32, 1000000U, 32U, scale_div); rows++;
        run_fn2("C3_ld_sdram_n3",  bench_c1_ld_n3,   sdram_va, bench_ctrl_n40, 1000000U, 40U, scale_div); rows++;

        run_fn2("C4_base_sram",    bench_c4_base,    sram_va,  bench_ctrl_n8,  2500000U,  8U, scale_div); rows++;
        run_fn2("C4_r13_sram",     bench_c4_r13,     sram_va,  bench_ctrl_n8,  2500000U,  8U, scale_div); rows++;
        run_fn2("C4_r14_sram",     bench_c4_r14,     sram_va,  bench_ctrl_n8,  2500000U,  8U, scale_div); rows++;
        run_fn2("C4_base_sdram",   bench_c4_base,    sdram_va, bench_ctrl_n8,  1500000U,  8U, scale_div); rows++;
        run_fn2("C4_r13_sdram",    bench_c4_r13,     sdram_va, bench_ctrl_n8,  1500000U,  8U, scale_div); rows++;
        run_fn2("C4_r14_sdram",    bench_c4_r14,     sdram_va, bench_ctrl_n8,  1500000U,  8U, scale_div); rows++;
    }

    /* ---- SECTION D: Multiply / Divide ---- */
    if (want_sec(filter, 'D')) {
        run_fn1("D1_mul_n0",    bench_d1_mul_n0,    bench_ctrl_n16, 1500000U, 16U, scale_div); rows++;
        run_fn1("D1_mul_n1",    bench_d1_mul_n1,    bench_ctrl_n24, 1500000U, 24U, scale_div); rows++;
        run_fn1("D1_mul_n2",    bench_d1_mul_n2,    bench_ctrl_n32, 1500000U, 32U, scale_div); rows++;
        run_fn1("D1_mul_n3",    bench_d1_mul_n3,    bench_ctrl_n40, 1500000U, 40U, scale_div); rows++;
        run_fn1("D1_mul_n4",    bench_d1_mul_n4,    bench_ctrl_n48, 1500000U, 48U, scale_div); rows++;
        run_fn1("D1_mul_n5",    bench_d1_mul_n5,    bench_ctrl_n56, 1500000U, 56U, scale_div); rows++;

        run_fn1("D2_mulu_n0",   bench_d2_mulu_n0,   bench_ctrl_n16, 1500000U, 16U, scale_div); rows++;
        run_fn1("D2_mulu_n1",   bench_d2_mulu_n1,   bench_ctrl_n24, 1500000U, 24U, scale_div); rows++;
        run_fn1("D2_mulu_n2",   bench_d2_mulu_n2,   bench_ctrl_n32, 1500000U, 32U, scale_div); rows++;
        run_fn1("D2_mulu_n3",   bench_d2_mulu_n3,   bench_ctrl_n40, 1500000U, 40U, scale_div); rows++;
        run_fn1("D2_mulu_n4",   bench_d2_mulu_n4,   bench_ctrl_n48, 1500000U, 48U, scale_div); rows++;
        run_fn1("D2_mulu_n5",   bench_d2_mulu_n5,   bench_ctrl_n56, 1500000U, 56U, scale_div); rows++;

        run_fn1("D2_mulh_n0",   bench_d2_mulh_n0,   bench_ctrl_n16, 1500000U, 16U, scale_div); rows++;
        run_fn1("D2_mulh_n1",   bench_d2_mulh_n1,   bench_ctrl_n24, 1500000U, 24U, scale_div); rows++;
        run_fn1("D2_mulh_n2",   bench_d2_mulh_n2,   bench_ctrl_n32, 1500000U, 32U, scale_div); rows++;
        run_fn1("D2_mulh_n3",   bench_d2_mulh_n3,   bench_ctrl_n40, 1500000U, 40U, scale_div); rows++;
        run_fn1("D2_mulh_n4",   bench_d2_mulh_n4,   bench_ctrl_n48, 1500000U, 48U, scale_div); rows++;
        run_fn1("D2_mulh_n5",   bench_d2_mulh_n5,   bench_ctrl_n56, 1500000U, 56U, scale_div); rows++;

        run_fn1("D2_muluh_n0",  bench_d2_muluh_n0,  bench_ctrl_n16, 1500000U, 16U, scale_div); rows++;
        run_fn1("D2_muluh_n1",  bench_d2_muluh_n1,  bench_ctrl_n24, 1500000U, 24U, scale_div); rows++;
        run_fn1("D2_muluh_n2",  bench_d2_muluh_n2,  bench_ctrl_n32, 1500000U, 32U, scale_div); rows++;
        run_fn1("D2_muluh_n3",  bench_d2_muluh_n3,  bench_ctrl_n40, 1500000U, 40U, scale_div); rows++;
        run_fn1("D2_muluh_n4",  bench_d2_muluh_n4,  bench_ctrl_n48, 1500000U, 48U, scale_div); rows++;
        run_fn1("D2_muluh_n5",  bench_d2_muluh_n5,  bench_ctrl_n56, 1500000U, 56U, scale_div); rows++;

        run_fn1("D3_div_full",  bench_d3_div_full,  bench_d3_div_ctrl, 400000U, 76U, scale_div); rows++;
        run_fn1("D3_div1_32",   bench_d3_div1_32,   bench_ctrl_n32,   1000000U, 32U, scale_div); rows++;
    }

    /* ---- SECTION E: Branches & Calls ---- */
    if (want_sec(filter, 'E')) {
        run_fn1("E1_beq_taken",   bench_e1_beq_taken,   bench_ctrl_n9,  2500000U,  9U, scale_div); rows++;
        run_fn1("E1_beq_ntaken",  bench_e1_beq_ntaken,  bench_ctrl_n9,  2500000U,  9U, scale_div); rows++;
        run_fn1("E2_beqd_taken",  bench_e2_beqd_taken,  bench_ctrl_n17, 2000000U, 17U, scale_div); rows++;
        run_fn1("E2_beqd_ntaken", bench_e2_beqd_ntaken, bench_ctrl_n17, 2000000U, 17U, scale_div); rows++;
        run_fn1("E3_bra",         bench_e3_bra,         bench_ctrl_n8,  2500000U,  8U, scale_div); rows++;
        run_fn1("E3_brad",        bench_e3_brad,        bench_ctrl_n16, 2000000U, 16U, scale_div); rows++;
        run_fn1("E4_call_ret",    bench_e4_call_ret,    bench_ctrl_n16, 1500000U, 16U, scale_div); rows++;
        run_fn1("E4_calld_retd",  bench_e4_calld_retd,  bench_ctrl_n32, 1500000U, 32U, scale_div); rows++;
        run_fn1("E5_call_ind",    bench_e5_call_ind,    bench_ctrl_n16, 1500000U, 16U, scale_div); rows++;
        run_fn1("E5_calld_ind",   bench_e5_calld_ind,   bench_ctrl_n32, 1500000U, 32U, scale_div); rows++;
        run_fn1("E5_jmp_ind",     bench_e5_jmp_ind,     bench_ctrl_n8,  2000000U,  8U, scale_div); rows++;
    }

    /* ---- SECTION F: Multiple Load/Store (SRAM stack vs SDRAM stack) ---- */
    if (want_sec(filter, 'F')) {
        uint32_t sp_sram = BENCH_SRAM_STACK_TOP;
        /* F1: on-chip SRAM stack */
        run_fn2("F1_stm1_1_sram",  bench_f_stm1_1, sp_sram, bench_ctrl_n16, 1000000U, 16U, scale_div); rows++;
        run_fn2("F1_stm1_4_sram",  bench_f_stm1_4, sp_sram, bench_ctrl_n16,  500000U, 16U, scale_div); rows++;
        run_fn2("F1_stm1_7_sram",  bench_f_stm1_7, sp_sram, bench_ctrl_n16,  350000U, 16U, scale_div); rows++;
        run_fn2("F1_stm0_1_sram",  bench_f_stm0_1, sp_sram, bench_ctrl_n16, 1000000U, 16U, scale_div); rows++;
        run_fn2("F1_stm0_4_sram",  bench_f_stm0_4, sp_sram, bench_ctrl_n16,  500000U, 16U, scale_div); rows++;
        run_fn2("F1_stm0_8_sram",  bench_f_stm0_8, sp_sram, bench_ctrl_n16,  350000U, 16U, scale_div); rows++;
        run_fn2("F3_st1_sram",     bench_f_st1,    sp_sram, bench_ctrl_n16, 1000000U, 16U, scale_div); rows++;
        run_fn2("F3_st4_sram",     bench_f_st4,    sp_sram, bench_ctrl_n64,  500000U, 64U, scale_div); rows++;
        run_fn2("F3_st8_sram",     bench_f_st8,    sp_sram, bench_ctrl_n64,  500000U, 64U, scale_div); rows++;

        /* F2: normal SDRAM stack (sp_or_0 = 0) */
        run_fn2("F2_stm1_1_sdram", bench_f_stm1_1, 0U,      bench_ctrl_n16,  300000U, 16U, scale_div); rows++;
        run_fn2("F2_stm1_4_sdram", bench_f_stm1_4, 0U,      bench_ctrl_n16,  150000U, 16U, scale_div); rows++;
        run_fn2("F2_stm1_7_sdram", bench_f_stm1_7, 0U,      bench_ctrl_n16,  100000U, 16U, scale_div); rows++;
        run_fn2("F2_stm0_1_sdram", bench_f_stm0_1, 0U,      bench_ctrl_n16,  300000U, 16U, scale_div); rows++;
        run_fn2("F2_stm0_4_sdram", bench_f_stm0_4, 0U,      bench_ctrl_n16,  150000U, 16U, scale_div); rows++;
        run_fn2("F2_stm0_8_sdram", bench_f_stm0_8, 0U,      bench_ctrl_n16,  100000U, 16U, scale_div); rows++;
        run_fn2("F3_st1_sdram",    bench_f_st1,    0U,      bench_ctrl_n16,  300000U, 16U, scale_div); rows++;
        run_fn2("F3_st4_sdram",    bench_f_st4,    0U,      bench_ctrl_n64,  150000U, 64U, scale_div); rows++;
        run_fn2("F3_st8_sdram",    bench_f_st8,    0U,      bench_ctrl_n64,  150000U, 64U, scale_div); rows++;
    }

    /* ---- SECTION G: Stack Placement Direct Firmware Win (Grain Loop SDRAM vs SRAM Stack) ---- */
    if (want_sec(filter, 'G')) {
        uint32_t stage_cap = 0U;
        uint8_t *stage = k10d_prime_get_usb_stage_buf(&stage_cap);
        uint32_t arena_base = k10d_prime_get_arena_base();
        if (stage && arena_base && stage_cap >= (3872U * 256U)) {
            uint8_t *py = (uint8_t *)(uintptr_t)(arena_base + 0x1000000U);
            uint32_t h_byte = (scale_div > 1U) ? 4U : 128U;  /* 495,616 px (~750ms on silicon) */
            uint32_t h_u32  = (scale_div > 1U) ? 4U : 256U;  /* 991,232 px (~950ms on silicon) */
            memset(py, 128, (size_t)3872U * (size_t)h_u32);

            bench_grain_ctx_t ctx_b = { py, stage, 3872U, h_byte };
            bench_grain_ctx_t ctx_u = { py, stage, 3872U, h_u32 };

            /* Warm + time byte loop on SDRAM stack vs SRAM stack */
            bench_grain_ctx_t ctx_w = { py, stage, 3872U, 4U };
            bench_call_on_stack(0U, bench_grain_byte_loop, &ctx_w);
            bench_yield();
            uint32_t t0 = k10d_uptime_ms_low();
            bench_call_on_stack(0U, bench_grain_byte_loop, &ctx_b);
            uint32_t ms_b_sdram = k10d_uptime_ms_low() - t0;

            memset(py, 128, (size_t)3872U * (size_t)h_byte);
            bench_yield();
            t0 = k10d_uptime_ms_low();
            bench_call_on_stack(BENCH_SRAM_STACK_TOP, bench_grain_byte_loop, &ctx_b);
            uint32_t ms_b_sram = k10d_uptime_ms_low() - t0;
            csv_row("G1_grain_byte_sdram_vs_sram", 3872U * h_byte, 1U, ms_b_sdram, ms_b_sram);
            rows++;

            /* Warm + time Slice #72b 32-bit loop on SDRAM stack vs SRAM stack */
            memset(py, 128, (size_t)3872U * (size_t)h_u32);
            bench_call_on_stack(0U, bench_grain_u32_loop, &ctx_w);
            bench_yield();
            t0 = k10d_uptime_ms_low();
            bench_call_on_stack(0U, bench_grain_u32_loop, &ctx_u);
            uint32_t ms_u_sdram = k10d_uptime_ms_low() - t0;

            memset(py, 128, (size_t)3872U * (size_t)h_u32);
            bench_yield();
            t0 = k10d_uptime_ms_low();
            bench_call_on_stack(BENCH_SRAM_STACK_TOP, bench_grain_u32_loop, &ctx_u);
            uint32_t ms_u_sram = k10d_uptime_ms_low() - t0;
            csv_row("G1_grain_u32_sdram_vs_sram", 3872U * h_u32, 1U, ms_u_sdram, ms_u_sram);
            rows++;
        }
    }

    /* Restore untouched on-chip SRAM window cleanly */
    volatile uint16_t *sram_dst = (volatile uint16_t *)(uintptr_t)BENCH_SRAM_SAVE_BASE;
    const uint16_t *bak_src = (const uint16_t *)(const void *)g_bench_sram_backup;
    for (uint32_t i = 0U; i < BENCH_SRAM_SAVE_BYTES / 2U; i++) sram_dst[i] = bak_src[i];

    if (sd_path && sd_path[0] != '\0' && g_bench_csv_len > 0U) {
        (void)k10d_sdfs_write_buf(sd_path, g_bench_csv, g_bench_csv_len);
    }
    return rows;
}

#endif /* K10D_CORE_BENCH */
