/*
 * Pentax K10D Hotfixable SDRAM FR30 C Image-Processing Kernel Loader (Slice #71)
 * ZERO writable .data globals (all mutable state lives in SDRAM .bss).
 */
#include "k10d_ram_kernel.h"
#include "k10d_prime_media.h"
#include "k10d_rtos_bridge.h"
#include <stdlib.h>
#include <string.h>

extern uint32_t k10d_lvgl_get_layer_a_fb(void);
extern uint32_t k10d_uptime_ms_low(void);
extern void     k10d_ui_op_begin(const char *tag, uint32_t timeout_ms);
extern void     k10d_ui_op_end(void);
extern int      k10d_ui_abort_requested(void);

/* Mutable state strictly in .bss (0 NOR .data) */
static uint8_t *g_rk_alloc;
static uint8_t *g_rk_code;
static uint32_t g_rk_len;
static int32_t  g_rk_regs[K10D_RAM_KERNEL_OUT_REGS];

static void rk_yield_rtos(uint32_t ticks) {
    if (k10d_rtos_dispatch_legal()) {
        check_kernel_call_success_10459fea(ticks ? ticks : 1U);
    }
}

void k10d_ram_kernel_flush_icache(void) {
    /* Fujitsu FR60 ICHCR (0x000003E7): bit0=ENAB, bit1=FLSH (exact stock hw_boot_init.c:205!).
     * Writing 0x03 invalidates all I-cache tags while keeping instruction cache enabled. */
    *(volatile uint8_t *)(uintptr_t)0x000003e7U = 0x03U;
    __asm__ volatile ("nop; nop; nop; nop" ::: "memory");
}

static inline uint32_t rk_rd_be32(const uint8_t *p) {
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  | (uint32_t)p[3];
}
static inline void rk_wr_be32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)((v >> 16) & 0xffU);
    p[2] = (uint8_t)((v >> 8) & 0xffU); p[3] = (uint8_t)(v & 0xffU);
}

static uint32_t g_rk_entry_off;

int k10d_ram_kernel_load_buf(const uint8_t *buf, uint32_t len, const char **err_out) {
    if (err_out) *err_out = NULL;
    if (!buf || len < 2U || (len & 1U) != 0U || len > K10D_RAM_KERNEL_MAX_BYTES) {
        if (err_out) *err_out = "Kernel size must be even and 2..65536 bytes";
        return 0;
    }
    if (!g_rk_alloc) {
        g_rk_alloc = (uint8_t *)malloc(K10D_RAM_KERNEL_MAX_BYTES + 32U);
        if (!g_rk_alloc) {
            if (err_out) *err_out = "OOM allocating 64 KB SDRAM kernel slot";
            return 0;
        }
        g_rk_code = (uint8_t *)(((uintptr_t)g_rk_alloc + 15U) & ~(uintptr_t)15U);
    }

    uint32_t code_len = len;
    uint32_t entry_off = 0U;
    /* Support self-relocating KR30 container (magic 0x4B523330 = "KR30") for large multi-fn C kernels */
    if (len >= 16U && rk_rd_be32(buf) == 0x4b523330U) {
        code_len          = rk_rd_be32(buf + 4U);
        uint32_t n_relocs = rk_rd_be32(buf + 8U);
        entry_off         = rk_rd_be32(buf + 12U);
        if (code_len < 2U || (code_len & 1U) != 0U || code_len > K10D_RAM_KERNEL_MAX_BYTES ||
            entry_off >= code_len || n_relocs > 4096U ||
            16U + code_len + n_relocs * 4U != len) {
            if (err_out) *err_out = "Invalid KR30 header/reloc bounds";
            return 0;
        }
        k10d_lab_fast_memcpy_u32(g_rk_code, buf + 16U, code_len);
        uint32_t base = (uint32_t)(uintptr_t)g_rk_code;
        const uint8_t *rp = buf + 16U + code_len;
        for (uint32_t i = 0U; i < n_relocs; i++, rp += 4U) {
            uint32_t off = rk_rd_be32(rp);
            if (off + 4U > code_len) {
                if (err_out) *err_out = "KR30 relocation offset out of range";
                return 0;
            }
            uint32_t val = rk_rd_be32(g_rk_code + off) + base;
            rk_wr_be32(g_rk_code + off, val);
        }
    } else {
        k10d_lab_fast_memcpy_u32(g_rk_code, buf, code_len);
    }
    g_rk_len = code_len;
    g_rk_entry_off = entry_off;
    memset(g_rk_regs, 0, sizeof(g_rk_regs));
    k10d_sdram_dma_barrier();
    k10d_ram_kernel_flush_icache();
    return 1;
}

int k10d_ram_kernel_call(int32_t a0, int32_t a1, int32_t a2, int32_t a3,
                         int32_t *ret_out, uint32_t *elapsed_ms_out, const char **err_out) {
    if (err_out) *err_out = NULL;
    if (ret_out) *ret_out = 0;
    if (elapsed_ms_out) *elapsed_ms_out = 0U;
    if (!g_rk_code || g_rk_len == 0U) {
        if (err_out) *err_out = "No RAM kernel loaded";
        return 0;
    }

    k10d_kernel_api_t api;
    memset(&api, 0, sizeof(api));
    api.api_version = K10D_RAM_KERNEL_API_VER;
    api.struct_size = (uint32_t)sizeof(api);

    uint32_t raw_len = 0U;
    const uint8_t *raw = k10d_prime_get_raw_buf(&raw_len);
    api.raw_buf = (uint8_t *)(uintptr_t)raw;
    api.raw_len = raw_len;

    uint8_t *py = NULL, *pcb = NULL, *pcr = NULL;
    uint16_t w = 0U, h = 0U;
    if (k10d_prime_get_ycbcr_planes(&py, &pcb, &pcr, &w, &h)) {
        api.py = py; api.pcb = pcb; api.pcr = pcr;
        api.img_w = w; api.img_h = h;
    }
    uint32_t stg_len = 0U;
    api.stage_buf  = k10d_prime_get_usb_stage_buf(&stg_len);
    api.stage_len  = stg_len;
    api.layer_a_fb = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_fb();
    api.code_base  = g_rk_code;
    api.code_len   = g_rk_len;
    api.out_regs   = g_rk_regs;

    api.uptime_ms       = k10d_uptime_ms_low;
    api.yield_rtos      = rk_yield_rtos;
    api.abort_requested = k10d_ui_abort_requested;
    api.fast_memcpy     = k10d_lab_fast_memcpy_u32;
    api.memset_fn       = memset;
    api.hw_400a_strip   = k10d_lab_hw_400a_strip;
    api.rc_resize_dual  = k10d_lab_rc_resize_dual;
    api.rc_shift_x_1to1 = k10d_lab_rc_shift_x_1to1;
    api.measure_bot_ob  = k10d_lab_measure_bot_ob;
    api.get_wb_gains    = k10d_prime_get_wb_gains;

    k10d_ui_op_begin("ram_kern", 30000U);
    /* Slice #73 (Option a, real-silicon verified on Body #1): Temporarily clear bit 7 of
     * undocumented Milbeaut M-4 I-cache non-cacheable region mask 0x000003e0 (0xc0 -> 0x40,
     * preserving bit 6!) while ICHCR (0x000003e7) is disabled, then flush & re-enable (0x03).
     * Runs hot-loaded KR30 SDRAM kernels at full 126 MHz native cached ROM speed (6.74x faster:
     * 79.2 -> 11.75 ns/insn!), and immediately restores 0x3e0 + flushes on return so stock
     * SDRAM code paths (e.g. RAM flasher) can never hit a stale I-cache line. */
    volatile uint8_t *r3e0 = (volatile uint8_t *)(uintptr_t)0x000003e0U;
    volatile uint8_t *r3e7 = (volatile uint8_t *)(uintptr_t)0x000003e7U;
    uint8_t saved_3e0 = *r3e0;
    *r3e7 = 0x00U;
    __asm__ volatile ("nop; nop; nop; nop" ::: "memory");
    *r3e0 = (uint8_t)(saved_3e0 & (uint8_t)~0x80U);
    __asm__ volatile ("nop; nop; nop; nop" ::: "memory");
    *r3e7 = 0x03U;
    __asm__ volatile ("nop; nop; nop; nop" ::: "memory");

    uint32_t t0 = k10d_uptime_ms_low();
    k10d_ram_kernel_fn_t fn = (k10d_ram_kernel_fn_t)(uintptr_t)(g_rk_code + g_rk_entry_off);
    int32_t rc = fn(&api, a0, a1, a2, a3);
    uint32_t dt = k10d_uptime_ms_low() - t0;

    *r3e7 = 0x00U;
    __asm__ volatile ("nop; nop; nop; nop" ::: "memory");
    *r3e0 = saved_3e0;
    __asm__ volatile ("nop; nop; nop; nop" ::: "memory");
    *r3e7 = 0x03U;
    __asm__ volatile ("nop; nop; nop; nop" ::: "memory");
    k10d_ui_op_end();

    if (ret_out) *ret_out = rc;
    if (elapsed_ms_out) *elapsed_ms_out = dt;
    return 1;
}

int      k10d_ram_kernel_is_loaded(void) { return (g_rk_code && g_rk_len > 0U) ? 1 : 0; }
uint32_t k10d_ram_kernel_addr(void)      { return (uint32_t)(uintptr_t)g_rk_code; }
uint32_t k10d_ram_kernel_size(void)      { return g_rk_len; }
const int32_t *k10d_ram_kernel_regs(void){ return g_rk_regs; }
