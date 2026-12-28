/* Bare-Metal FR60 SDRAM Geometry & Latency Micro-Probe (Ferro's Decisive Measurement!)
 * Hot-loadable via cam.ram_kernel_load / cam.ram_kernel_load_hex with ZERO NOR reflash!
 *
 * Modes (a0):
 *   a0 = 0 : Ping-pong read A vs A + (1 << k) for k = a1..a1+15 (default k=10..25),
 *            runs 2 passes per stride and times ONLY the 2nd pass (FR60 I-cache warm!).
 *            a2 = iterations per pass (default 200000 -> 400000 loads per pass).
 *            Stores elapsed ms for each k into out_regs[0..15]!
 *   a0 = 1 : Micro-benchmarks (a1 = iterations, default 500000):
 *            out_regs[0] = seq rd8  ms
 *            out_regs[1] = seq rd32 ms
 *            out_regs[2] = seq wr8  ms
 *            out_regs[3] = seq wr32 ms
 *            out_regs[4] = 24 KB random rd16 ms (replicates Y&S 4K-LUT pattern!)
 *            out_regs[5] = base address used (api->stage_buf)
 */
#include "k10d_ram_kernel.h"

__attribute__((section(".text.entry"), used))
int32_t kernel_entry(const k10d_kernel_api_t *api, int32_t a0, int32_t a1, int32_t a2, int32_t a3) {
    (void)a3;
    if (!api || !api->stage_buf || api->stage_len < 1048576U) return -1;
    uint32_t base = (uint32_t)(uintptr_t)api->stage_buf;

    if (a0 == 0) {
        int32_t k_start = (a1 >= 6 && a1 <= 20) ? a1 : 10;
        uint32_t iters  = (a2 > 0) ? (uint32_t)a2 : 200000U;
        uint32_t acc = 0U;
        for (int32_t idx = 0; idx < 16; idx++) {
            int32_t k = k_start + idx;
            uint32_t off = 1U << (uint32_t)k;
            /* Keep both pointers strictly inside valid 256 MiB SDRAM [0x80000000..0x8FFFFFFF]!
             * Read-only ping-pong so we never disturb RTOS/image memory above stage_buf! */
            uint32_t addr_a = base;
            uint32_t addr_b = base ^ off;
            if (addr_b < 0x80000000U || addr_b >= 0x8ffff000U) {
                api->out_regs[idx] = -1;
                continue;
            }
            const volatile uint32_t *pa = (const volatile uint32_t *)(uintptr_t)addr_a;
            const volatile uint32_t *pb = (const volatile uint32_t *)(uintptr_t)addr_b;
            /* Pass 1: warm FR60 I-cache; Pass 2: measure! */
            uint32_t t0 = 0U, t1 = 0U;
            for (int pass = 0; pass < 2; pass++) {
                if (pass == 1) t0 = api->uptime_ms();
                uint32_t s = acc;
                for (uint32_t i = 0U; i < iters; i++) {
                    s += *pa;
                    s += *pb;
                }
                acc = s;
                if (pass == 1) t1 = api->uptime_ms();
            }
            api->out_regs[idx] = (int32_t)(t1 - t0);
            api->yield_rtos(1U);
        }
        return (int32_t)(acc & 0x7fffffffU);
    }

    if (a0 == 1) {
        uint32_t iters = (a1 > 0) ? (uint32_t)a1 : 500000U;
        uint32_t acc = 0U;
        volatile uint8_t  *b8  = (volatile uint8_t  *)(uintptr_t)base;
        volatile uint32_t *b32 = (volatile uint32_t *)(uintptr_t)base;
        volatile uint16_t *b16 = (volatile uint16_t *)(uintptr_t)base;
        uint32_t t0 = 0U, t1 = 0U;

        /* 0: seq rd8 (64 KB ring) */
        for (int pass = 0; pass < 2; pass++) {
            if (pass == 1) t0 = api->uptime_ms();
            uint32_t s = acc;
            for (uint32_t i = 0U; i < iters; i++) s += b8[i & 0xffffU];
            acc = s;
            if (pass == 1) t1 = api->uptime_ms();
        }
        api->out_regs[0] = (int32_t)(t1 - t0);

        /* 1: seq rd32 (256 KB ring) */
        for (int pass = 0; pass < 2; pass++) {
            if (pass == 1) t0 = api->uptime_ms();
            uint32_t s = acc;
            for (uint32_t i = 0U; i < iters; i++) s += b32[i & 0xffffU];
            acc = s;
            if (pass == 1) t1 = api->uptime_ms();
        }
        api->out_regs[1] = (int32_t)(t1 - t0);

        /* 2: seq wr8 (64 KB ring) */
        for (int pass = 0; pass < 2; pass++) {
            if (pass == 1) t0 = api->uptime_ms();
            for (uint32_t i = 0U; i < iters; i++) b8[i & 0xffffU] = (uint8_t)i;
            if (pass == 1) t1 = api->uptime_ms();
        }
        api->out_regs[2] = (int32_t)(t1 - t0);

        /* 3: seq wr32 (256 KB ring) */
        for (int pass = 0; pass < 2; pass++) {
            if (pass == 1) t0 = api->uptime_ms();
            for (uint32_t i = 0U; i < iters; i++) b32[i & 0xffffU] = i;
            if (pass == 1) t1 = api->uptime_ms();
        }
        api->out_regs[3] = (int32_t)(t1 - t0);

        /* 4: 24 KB random rd16 (LCG index across 12288 uint16_t = 24 KB!) */
        for (int pass = 0; pass < 2; pass++) {
            if (pass == 1) t0 = api->uptime_ms();
            uint32_t s = acc, rng = 0x12345678U;
            for (uint32_t i = 0U; i < iters; i++) {
                rng = rng * 1664525U + 1013904223U;
                uint32_t idx = (rng >> 18) & 0x3fffU;
                if (idx >= 12288U) idx -= 12288U;
                s += b16[idx];
            }
            acc = s;
            if (pass == 1) t1 = api->uptime_ms();
        }
        api->out_regs[4] = (int32_t)(t1 - t0);
        api->out_regs[5] = (int32_t)base;
        return (int32_t)(acc & 0x7fffffffU);
    }
    return -2;
}
