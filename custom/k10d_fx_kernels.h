/*
 * k10d_fx_kernels.h — Single-Source-of-Truth Software FX Kernels for Pentax K10D PentH4X
 *
 * Pure C, zero-libc (only <stdint.h>/<stddef.h>), endian-neutral (bit-identical across
 * FR60 big-endian camera firmware, native x86_64/arm64 CI harnesses, and wasm32 Film Lab).
 *
 * Compiled directly by BOTH:
 *   1. k10d-firmware-c (custom/lvgl-lua-poc -> FR60 camera NOR image)
 *   2. Penth4x/k10d-film-lab (wasm32 browser build + native parity tests)
 */
#ifndef K10D_FX_KERNELS_H
#define K10D_FX_KERNELS_H

#include <stddef.h>
#include <stdint.h>

typedef void (*k10d_fx_yield_fn)(void);
typedef int  (*k10d_fx_abort_fn)(void);
typedef int  (*k10d_fx_copyback_fn)(uint8_t *dst, const uint8_t *src, uint32_t w, uint32_t h);

/* Organic midtone-weighted silver-halide film grain + smooth 75% r^2 + 25% r^4 radial vignette.
 * - stage_buf: optional scratch plane of >= w*h bytes (4-byte aligned). Pass NULL to run
 *   in-place on py_base (safe & zero-extra-RAM on host/WASM; firmware passes USB stage buffer
 *   to avoid uncached FR60 SDRAM read-modify-write thrashing).
 * - copyback_cb: optional fast copy-back (e.g. Dual-RESCON DMA on K10D) when stage_buf != NULL.
 * - yield_cb: optional RTOS yield callback invoked every 128 rows (NULL on host/WASM). */
void k10d_fx_grain_vig(uint8_t *py_base, uint32_t w, uint32_t h,
                       uint16_t grain_amt, uint16_t seed_id, uint16_t vig_amt,
                       uint8_t *stage_buf,
                       k10d_fx_yield_fn yield_cb,
                       k10d_fx_copyback_fn copyback_cb);

/* Fast 2x2-quad radial vignette for 640x480 Layer A preview (75% r^2 + 25% r^4 falloff). */
void k10d_fx_vignette_quad(uint8_t *py_base, uint32_t w, uint32_t h,
                           uint16_t amt, k10d_fx_yield_fn yield_cb);

/* Darktable-style Dark Channel Prior Haze Removal (32x24 coarse grid, 2x 3x3 halo-free smooth,
 * precomputed reciprocal inv_t_q8 = 65536/t, 8-px u32 fast loop). Works on 4:2:2 (is_420=0)
 * and 4:2:0 (is_420=1) planar YCbCr. */
void k10d_fx_dehaze(uint8_t *py_base, uint8_t *pcb_base, uint8_t *pcr_base,
                    uint32_t w, uint32_t h, int is_420,
                    uint16_t strength, uint16_t distance,
                    k10d_fx_abort_fn abort_cb,
                    k10d_fx_yield_fn yield_cb);

/* 90s Quartz Date Back optical amber-red LED imprinter (YY*10000 + MM*100 + DD -> 'YY MM DD). */
void k10d_fx_quartz_date(uint8_t *py_base, uint8_t *pcb_base, uint8_t *pcr_base,
                         uint32_t w, uint32_t h, int is_420, uint32_t ymd);

/* In-place vertical anamorphic desqueeze of a single Y/Cb/Cr plane (2.00x SWAR average +
 * 2-tap lerp for 1.33x/1.50x/1.80x). Used by firmware capture staging and Film Lab. */
void k10d_fx_desqueeze_plane_inplace(uint8_t *plane, uint32_t w,
                                     uint32_t src_h, uint32_t dst_h,
                                     k10d_fx_yield_fn yield_cb);

/* In-place vertical letterboxed anamorphic preview desqueeze on planar YCbCr (desq_idx 1..4:
 * 1.33x, 1.50x, 1.80x, 2.00x). Fills top/bottom bars with black (Y=0, Cb=Cr=128) and optional
 * 1px framing line (bar_line_y > 0, e.g. 200 on camera TFT, 0 for clean black bars). */
void k10d_fx_desqueeze_letterbox(uint8_t *py_base, uint8_t *pcb_base, uint8_t *pcr_base,
                                 uint32_t w, uint32_t h, int is_420,
                                 uint8_t desq_idx, uint8_t bar_line_y);

#endif /* K10D_FX_KERNELS_H */
