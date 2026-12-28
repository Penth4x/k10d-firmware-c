/*
 * Pentax K10D Hotfixable SDRAM FR30 C Image-Processing Kernel Loader (Slice #71)
 *
 * Allows loading position-independent compiled FR30 C binaries (up to 64 KB) into an
 * isolated 16-byte-aligned SDRAM slot over USB or SD, flushing the FR60 I-cache (ICHCR
 * 0x000003E7 = 0x03), and executing them with a rich versioned firmware service table
 * (live RAW / Y / Cb / Cr / 16 MB stage / Layer A pointers + HW 0x400A / Dual-RESCON /
 * fast_memcpy_u32 / uptime_ms / 16 result registers) — ZERO NOR flash wear, ZERO reboot!
 */
#ifndef K10D_RAM_KERNEL_H
#define K10D_RAM_KERNEL_H

#include <stddef.h>
#include <stdint.h>
#include "k10d_photo_lab.h"

#define K10D_RAM_KERNEL_API_VER    1U
#define K10D_RAM_KERNEL_MAX_BYTES  65536U
#define K10D_RAM_KERNEL_OUT_REGS   16U

typedef struct {
    uint32_t api_version;       /* K10D_RAM_KERNEL_API_VER (1) */
    uint32_t struct_size;       /* sizeof(k10d_kernel_api_t) */

    /* Live image buffer pointers (refreshed immediately before every call!) */
    uint8_t *raw_buf;           /* 15,492,096 B 12-bit packed BE RGGB RAW (NULL if unavailable) */
    uint32_t raw_len;
    uint8_t *py;                /* Active YCbCr Y plane (3872x2592 full-res or preview) */
    uint8_t *pcb;               /* Active YCbCr Cb plane (w/2 x h) */
    uint8_t *pcr;               /* Active YCbCr Cr plane (w/2 x h) */
    uint16_t img_w;
    uint16_t img_h;
    uint8_t *stage_buf;         /* Idle 16 MB usb_stage_buf in Pool 1 */
    uint32_t stage_len;
    uint8_t *layer_a_fb;        /* 640x480 YUV420 Layer A framebuffer */
    uint8_t *code_base;         /* Address where this kernel was loaded */
    uint32_t code_len;

    /* 16-word scratch output array readable from Lua via cam.ram_kernel_regs() */
    int32_t *out_regs;

    /* Firmware OS & Hardware DMA Service Table (zero libc bloat in hotfix kernels!) */
    uint32_t (*uptime_ms)(void);
    void     (*yield_rtos)(uint32_t ticks);
    int      (*abort_requested)(void);
    void     (*fast_memcpy)(void *dst, const void *src, size_t n);
    void    *(*memset_fn)(void *dst, int c, size_t n);
    int      (*hw_400a_strip)(uint16_t mode, const void *src_al, void *dst_al,
                              uint16_t src_stride, uint16_t dst_stride,
                              uint16_t width_px, uint16_t height_px);
    int      (*rc_resize_dual)(uint32_t in0, uint32_t out0, uint32_t in1, uint32_t out1,
                               uint16_t in_w, uint16_t in_h, uint16_t in_stride,
                               uint16_t out_w, uint16_t out_h, uint16_t out_stride);
    int      (*rc_shift_x_1to1)(uint32_t in_va, uint32_t out_va, uint16_t stride,
                                uint16_t out_w, uint16_t out_h, uint16_t x_start_q8);
    int      (*measure_bot_ob)(k10d_bot_ob_t *out);
    void     (*get_wb_gains)(uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                             int32_t *out_r, int32_t *out_g, int32_t *out_b);
} k10d_kernel_api_t;

typedef int32_t (*k10d_ram_kernel_fn_t)(const k10d_kernel_api_t *api,
                                        int32_t a0, int32_t a1, int32_t a2, int32_t a3);

void     k10d_ram_kernel_flush_icache(void);
int      k10d_ram_kernel_load_buf(const uint8_t *buf, uint32_t len, const char **err_out);
int      k10d_ram_kernel_call(int32_t a0, int32_t a1, int32_t a2, int32_t a3,
                              int32_t *ret_out, uint32_t *elapsed_ms_out, const char **err_out);
int      k10d_ram_kernel_is_loaded(void);
uint32_t k10d_ram_kernel_addr(void);
uint32_t k10d_ram_kernel_size(void);
const int32_t *k10d_ram_kernel_regs(void);

#endif /* K10D_RAM_KERNEL_H */
