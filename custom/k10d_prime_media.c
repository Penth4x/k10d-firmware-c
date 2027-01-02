/*
 * Pentax K10D Real Milbeaut M-4 Hardware Capture, JPEG Codec (0x40030000),
 * and Standard DCF/EXIF Media Pipeline.
 *
 * Drives the real Milbeaut M-4 hardware register blocks:
 *   - 0x400D0000: 2-field CCD Deinterlace -> 12-bit packed RGGB RAW (3936x2624)
 *   - 0x40100000 / 0x40128000: B2Y Bayer->YCbCr 4:2:2 Develop (honors live
 *     3x3 Film Recipe CCM at 0x40100402..0x40100412 & WB gains at 0x40100140)
 *   - 0x40030000: Hardware JPEG Codec (AnalyzeMarker / Decode -> Layer A 4:2:0 / Encode)
 *
 * All SDRAM scratch regions are allocated legitimately as a single contiguous
 * 256-byte-aligned ~52.5 MB arena from OG Pool 1 via mempool_get_block(..., 0):
 *   +0x0000000 (16 MB): 12-bit packed RAW (3936 x 2624 x 3/2 = 15.49 MB)
 *   +0x1000000 (10 MB): Planar YCbCr422 Y  plane (3872 x 2592)
 *   +0x1A00000 ( 5 MB): Planar YCbCr422 Cb plane (1936 x 2592)
 *   +0x1F00000 ( 5 MB): Planar YCbCr422 Cr plane (1936 x 2592)
 *   +0x2400000 ( 4 MB): Hardware JPEG encoder raw output
 *   +0x2800000 ( 4 MB): Packaged EXIF JPEG ready for DCF write
 *   +0x2C00000 ( 8 MB): Playback JPEG input buffer (top 64 KB = header scratch)
 *   +0x3400000 (512 KB): Clean 1x Layer A snapshot for playback zoom/pan
 */
#include "k10d_prime_media.h"
#include "k10d_fx_kernels.h"
#include "k10d_rtos_bridge.h"
#include "k10d_shooting.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

extern void    *get_system_heap(void);
extern uint32_t mempool_get_block(void *heap, void *size, int pool_idx);
extern uint32_t k10d_lvgl_get_layer_a_fb(void);
extern uint32_t k10d_lvgl_get_layer_a_draw_fb(void);
extern void     k10d_lab_hot_pixel_restore_raw12(void);
extern int      k10d_lab_rc_resize_dual(uint32_t in0, uint32_t out0, uint32_t in1, uint32_t out1,
                                        uint16_t in_w, uint16_t in_h, uint16_t in_stride,
                                        uint16_t out_w, uint16_t out_h, uint16_t out_stride);

#define K10D_FB_CB_OFF       0x4b000U
#define K10D_FB_CR_OFF       0x5dc00U
#define K10D_LAYER_A_BYTES   0x70800U     /* Y (0x4b000) + Cb (0x12c00) + Cr (0x12c00) */

#define K10D_PRIME_OFF_RAW       0x0000000U
#define K10D_PRIME_OFF_Y         0x1000000U
#define K10D_PRIME_OFF_CB        0x1a00000U
#define K10D_PRIME_OFF_CR        0x1f00000U
/* Slice #77h+: 24 MB shared JPEG/Playback region (0x2400000..0x3C00000):
 *   - Capture encode writes raw JPEG at +0x2410000 (64 KB EXIF+IFD1 prepend headroom -> 15.5 MB max!)
 *   - EXIF APP1 (including embedded 320x208 IFD1 thumbnail) is prepended in-place right before raw_jpg+2!
 *   - Playback loads up to 15.94 MB JPEGs at +0x2C00000..0x3BF0000 (+ 64 KB hdr scratch)
 *   - Contact-sheet / thumb-save scratch uses +0x2C00000 (1920x1440 encode < 2 MB -> zero overlap!) */
#define K10D_PRIME_OFF_JPG_RAW   0x2410000U
#define K10D_PRIME_OFF_JPG_FINAL 0x2c00000U
#define K10D_PRIME_OFF_PLAY_JPG  0x2c00000U
#define K10D_PRIME_OFF_PLAY_ORIG 0x3c00000U
#define K10D_PRIME_OFF_DEINT_SCR 0x3c80000U /* 256 KB scratch for 0x400d002c stats/defect */
#define K10D_PRIME_OFF_THUMB_RGB 0x3cc0000U /* 512 KB Film Lab 320x240x3 u16 linear RGB cache */
#define K10D_PRIME_ARENA_BYTES   0x3d40000U /* 61.25 MB */

#define K10D_JPG_MAX_BYTES   (15U * 1024U * 1024U + 512U * 1024U) /* 15.5 MB (< 16 MB HW 0x40030f24 cap) */
#define K10D_PLAY_MAX_BYTES  (16U * 1024U * 1024U - 65536U)       /* 15.94 MB playback decode cap */

static uint32_t g_prime_arena_base = 0U;
static uint32_t g_kdc_cache_base = 0U; /* Lazy 16 MB Pool 1 cache for HW IMGP Engine C KDC2 2D frame */
volatile uint32_t g_k10d_sdram_dma_fence[16] __attribute__((aligned(64))); /* .bss in SDRAM */
static uint16_t g_b2y_active_w;    /* .bss in SDRAM (never .data in NOR ROM!); 0 -> 3872U */
static uint16_t g_b2y_active_h;    /* .bss in SDRAM (never .data in NOR ROM!); 0 -> 2592U */
static uint8_t  g_cap_ycbcr_valid; /* 1 while K10D_CAP_Y/CB/CR holds valid planar 4:2:2 */

uint32_t k10d_prime_get_arena_base(void) {
    if (!k10d_prime_ensure_buffers()) return 0U;
    return g_prime_arena_base;
}

uint32_t k10d_prime_get_arena_size(void) {
    return K10D_PRIME_ARENA_BYTES;
}

uint16_t *k10d_prime_get_thumb_rgb_buf(void) {
    if (!k10d_prime_ensure_buffers()) return NULL;
    return (uint16_t *)(uintptr_t)(g_prime_arena_base + K10D_PRIME_OFF_THUMB_RGB);
}

/* Slice #62: Reuses the 512 KB 256B-aligned THUMB_RGB Pool 1 slot for the 488 KB
 * 672x496 packed-12-bit BE RGGB mini-RAW (zero extra SDRAM allocation!). */
uint8_t *k10d_prime_get_mini_raw_buf(void) {
    if (!k10d_prime_ensure_buffers()) return NULL;
    return (uint8_t *)(uintptr_t)(g_prime_arena_base + K10D_PRIME_OFF_THUMB_RGB);
}

/* Slice #62: 20 MB contiguous Y+Cb+Cr arena (idle BEFORE B2Y runs), used as
 * zero-heap scratch for 4-plane 1936x1296 Hardware-0x400A Raw-Domain GAT! */
uint8_t *k10d_prime_get_ycbcr_scratch_buf(uint32_t *bytes_out) {
    if (!k10d_prime_ensure_buffers()) {
        if (bytes_out) *bytes_out = 0U;
        return NULL;
    }
    g_cap_ycbcr_valid = 0U; /* Gear 2 4-plane Bayer scratch reuses CAP_Y/CB/CR */
    if (bytes_out) *bytes_out = (20U * 1024U * 1024U);
    return (uint8_t *)(uintptr_t)(g_prime_arena_base + K10D_PRIME_OFF_Y);
}

/* Lazy 16 MB 256B-aligned Pool 1 buffer holding the pre-packed 12-bit KDC2 2D subtractive
 * frame for zero-CPU-loop (~25 ms) Milbeaut M-4 IMGP Engine C (0x400600C0 mode 0x00) subtraction. */
uint8_t *k10d_prime_get_kdc_cache_buf(uint32_t *bytes_out) {
    if (g_kdc_cache_base == 0U) {
        if (!k10d_prime_ensure_buffers()) {
            if (bytes_out) *bytes_out = 0U;
            return NULL;
        }
        void *hp = get_system_heap();
        if (!hp) {
            if (bytes_out) *bytes_out = 0U;
            return NULL;
        }
        uint32_t blk = mempool_get_block(hp, (void *)(uintptr_t)(16U * 1024U * 1024U + 256U), 0);
        if (blk < 0x80100000U || blk > 0x8e800000U) {
            if (bytes_out) *bytes_out = 0U;
            return NULL;
        }
        g_kdc_cache_base = (blk + 255U) & ~255U;
    }
    if (bytes_out) *bytes_out = (16U * 1024U * 1024U);
    return (uint8_t *)(uintptr_t)g_kdc_cache_base;
}

int k10d_prime_ensure_buffers(void) {
    if (g_prime_arena_base != 0U) return 1;
    void *hp = get_system_heap();
    if (!hp) return 0;
    uint32_t blk = mempool_get_block(hp, (void *)(uintptr_t)(K10D_PRIME_ARENA_BYTES + 256U), 0);
    if (blk < 0x80100000U || blk > 0x8c000000U) return 0;
    g_prime_arena_base = (blk + 255U) & ~255U;
    return 1;
}

uint8_t *k10d_prime_get_play_buf(uint32_t *max_len_out) {
    if (!k10d_prime_ensure_buffers()) {
        if (max_len_out) *max_len_out = 0U;
        return NULL;
    }
    if (max_len_out) *max_len_out = K10D_PLAY_MAX_BYTES;
    return (uint8_t *)(uintptr_t)(g_prime_arena_base + K10D_PRIME_OFF_PLAY_JPG);
}

/* Slice #58: 24 MB contiguous SDRAM staging buffer (JPG_RAW + JPG_FINAL + PLAY_JPG = 0x2400000..0x3c00000)
 * disjoint from CAP_RAW, CAP_Y/CB/CR, PLAY_ORIG, and THUMB_RGB for full-speed RAM-staged USB !put! */
uint8_t *k10d_prime_get_usb_stage_buf(uint32_t *max_len_out) {
    if (!k10d_prime_ensure_buffers()) {
        if (max_len_out) *max_len_out = 0U;
        return NULL;
    }
    if (max_len_out) *max_len_out = (24U * 1024U * 1024U);
    return (uint8_t *)(uintptr_t)(g_prime_arena_base + K10D_PRIME_OFF_JPG_RAW);
}

const uint8_t *k10d_prime_get_play_orig_buf(void) {
    if (!k10d_prime_ensure_buffers()) return NULL;
    return (const uint8_t *)(uintptr_t)(g_prime_arena_base + K10D_PRIME_OFF_PLAY_ORIG);
}

uint8_t *k10d_prime_get_hdr_scratch(void) {
    if (!k10d_prime_ensure_buffers()) return NULL;
    return (uint8_t *)(uintptr_t)(g_prime_arena_base + K10D_PRIME_OFF_PLAY_JPG + K10D_PLAY_MAX_BYTES);
}

#define K10D_LAYER_A_BASE    (k10d_lvgl_get_layer_a_fb())
#define K10D_CAP_RAW_BUF     (g_prime_arena_base + K10D_PRIME_OFF_RAW)
#define K10D_CAP_Y_BUF       (g_prime_arena_base + K10D_PRIME_OFF_Y)
#define K10D_CAP_CB_BUF      (g_prime_arena_base + K10D_PRIME_OFF_CB)
#define K10D_CAP_CR_BUF      (g_prime_arena_base + K10D_PRIME_OFF_CR)
#define K10D_CAP_JPG_RAW     (g_prime_arena_base + K10D_PRIME_OFF_JPG_RAW)
#define K10D_CAP_JPG_FINAL   (g_prime_arena_base + K10D_PRIME_OFF_JPG_FINAL)
#define K10D_PLAY_JPG_BUF    (g_prime_arena_base + K10D_PRIME_OFF_PLAY_JPG)
#define K10D_PLAY_ORIG_BUF   (g_prime_arena_base + K10D_PRIME_OFF_PLAY_ORIG)
#define K10D_DEINT_SCR_BUF   (g_prime_arena_base + K10D_PRIME_OFF_DEINT_SCR)

extern uint32_t k10d_shooting_get_ccd_buf(void);

/* Volatile MMIO helpers (big-endian FR30 bus) */
static inline void mmio_wr8(uint32_t addr, uint8_t v) {
    *(volatile uint8_t *)(uintptr_t)addr = v;
}
static inline uint8_t mmio_rd8(uint32_t addr) {
    return *(volatile uint8_t *)(uintptr_t)addr;
}
static inline void mmio_wr16(uint32_t addr, uint16_t v) {
    *(volatile uint16_t *)(uintptr_t)addr = v;
}
static inline uint16_t mmio_rd16(uint32_t addr) {
    return *(volatile uint16_t *)(uintptr_t)addr;
}
static inline void mmio_wr32(uint32_t addr, uint32_t v) {
    *(volatile uint32_t *)(uintptr_t)addr = v;
}

/* FR30/MB91683 ICR priority 0x1f = masked (disabled) */
#define K10D_ICR_B2Y    0x00000452U  /* vec 34: B2Y develop */
#define K10D_ICR_IMGP   0x00000453U  /* vec 35: IMGP Engine A/B/C */
#define K10D_ICR_JPEG   0x00000456U  /* vec 38: PRIME JPEG codec */
#define K10D_ICR_PEF    0x00000459U  /* vec 41: 0x40090000 PEF lossless RAW codec */
#define K10D_ICR_DEINT  0x0000045aU  /* vec 42: CCD deinterlace */

static int wait_u16_mask(uint32_t addr, uint16_t mask, uint32_t timeout_ms);

extern void k10d_layer_a_normalize_hist(const uint32_t bins[16], uint8_t hist16[16]);

/* Standard Annex K JPEG luminance & chrominance quantization tables */
static const uint8_t k_qtable_luma[64] = {
    16, 11, 10, 16, 24, 40, 51, 61,
    12, 12, 14, 19, 26, 58, 60, 55,
    14, 13, 16, 24, 40, 57, 69, 56,
    14, 17, 22, 29, 51, 87, 80, 62,
    18, 22, 37, 56, 68,109,103, 77,
    24, 35, 55, 64, 81,104,113, 92,
    49, 64, 78, 87,103,121,120,101,
    72, 92, 95, 98,112,100,103, 99
};

static const uint8_t k_qtable_chroma[64] = {
    17, 18, 24, 47, 99, 99, 99, 99,
    18, 21, 26, 66, 99, 99, 99, 99,
    24, 26, 56, 99, 99, 99, 99, 99,
    47, 66, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99,
    99, 99, 99, 99, 99, 99, 99, 99
};

static void load_jpeg_quant_tables(uint8_t quality_idx) {
    /* Slice #77h+ (16 MB HW ceiling + mastering-grade 4:2:2 JPEGs for modern high-DPI displays):
     *   0 = *** Best   (q~98 ->  4% Annex K: DC/low=1, mid=1..2, high=4..5, chroma=1..4)
     *   1 = **  Better (q~95 -> 10% Annex K: auto-fallback if extreme noise ever nears 15.5 MB)
     *   2 = *   Good   (q~89 -> 22% Annex K) */
    uint32_t scale = (quality_idx == 0U) ? 4U : (quality_idx == 1U) ? 10U : 22U;
    for (uint32_t i = 0; i < 64U; i++) {
        uint32_t ql = ((uint32_t)k_qtable_luma[i] * scale + 50U) / 100U;
        uint32_t qc = ((uint32_t)k_qtable_chroma[i] * scale + 50U) / 100U;
        if (ql < 1U) ql = 1U; else if (ql > 255U) ql = 255U;
        if (qc < 1U) qc = 1U; else if (qc > 255U) qc = 255U;
        mmio_wr8(0x40030100U + i, (uint8_t)ql);
        mmio_wr8(0x40030140U + i, (uint8_t)qc);
    }
}

/* Load all 4 standard Annex K JPEG Huffman tables + component table selectors into
 * Milbeaut M-4 PRIME JPEG core (matching stock initialize_white_balance_tables @ 0x105007ea
 * and prime_jpeg_core_104536e2 @ 0x104536e2 slots 4..11). */
static void load_jpeg_huffman_tables(void) {
    static const uint8_t dc_luma_bits[16] = {
        0, 1, 5, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0
    };
    static const uint8_t dc_luma_vals[12] = {
        0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11
    };
    static const uint8_t ac_luma_bits[16] = {
        0, 2, 1, 3, 3, 2, 4, 3, 5, 5, 4, 4, 0, 0, 1, 0x7d
    };
    static const uint8_t dc_chroma_bits[16] = {
        0, 3, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0
    };
    static const uint8_t ac_chroma_bits[16] = {
        0, 2, 1, 2, 4, 4, 3, 4, 7, 5, 4, 4, 0, 1, 2, 0x77
    };
    for (uint32_t i = 0; i < 16U; i++) {
        mmio_wr8(0x40030200U + i, dc_luma_bits[i]);
        mmio_wr8(0x40030220U + i, ac_luma_bits[i]);
        mmio_wr8(0x40030300U + i, dc_chroma_bits[i]);
        mmio_wr8(0x40030320U + i, ac_chroma_bits[i]);
    }
    for (uint32_t i = 0; i < 12U; i++) {
        mmio_wr8(0x40030210U + i, dc_luma_vals[i]);
        mmio_wr8(0x40030310U + i, dc_luma_vals[i]);
    }
    /* Stock ROM standard Annex K AC Huffman value tables (162 bytes each):
     * 0x105d4afe = AC Luma values, 0x105d4bce = AC Chroma values. */
    const uint8_t *rom_ac_luma   = (const uint8_t *)(uintptr_t)0x105d4afeU;
    const uint8_t *rom_ac_chroma = (const uint8_t *)(uintptr_t)0x105d4bceU;
    for (uint32_t i = 0; i < 162U; i++) {
        mmio_wr8(0x40030230U + i, rom_ac_luma[i]);
        mmio_wr8(0x40030330U + i, rom_ac_chroma[i]);
    }
    /* Component table selection matching prime_jpeg_core_104534d2/350a/3546(0, 1, 1, 1) */
    mmio_wr8(0x40030003U, 0x54U); /* Quant table select: Y->0, Cb->1, Cr->1, comp3->1 */
    mmio_wr8(0x40030004U, 0xfcU); /* Huffman DC/AC select: Y->0/0, Cb->1/1, Cr->1/1 */
}

/* Milbeaut M-4 PRIME JPEG Interface (0x40030400) soft-reset & enable handshake,
 * matching stock configure_sensor_readout_params_10500602 @ 0x10500602 and
 * configure_and_start_sensor_readout @ 0x1050133c. */
static void prime_jpeg_if_prepare(int is_encode) {
    /* Pulse bit 13 reset (prime_jpeg_if_10453156 @ 0x10453156) */
    mmio_wr16(0x40030400U, 0x2000U);
    mmio_wr16(0x40030400U, 0x0000U);
    for (uint32_t i = 0; i < 4096U; i++) {
        if ((mmio_rd16(0x40030400U) & 0x2000U) == 0U) break;
    }
    /* Enable bit 14 and wait for hardware ready bit 15 (0xc000, prime_jpeg_if_1045312e) */
    mmio_wr16(0x40030400U, 0x4000U);
    for (uint32_t i = 0; i < 4096U; i++) {
        if ((mmio_rd16(0x40030400U) & 0xc000U) == 0xc000U) break;
    }
    /* Direction bit 12 (prime_jpeg_if_104531a2 @ 0x104531a2): 0=encode, 1=decode */
    uint16_t cur = mmio_rd16(0x40030400U) & 0xe83fU;
    if (!is_encode) cur |= 0x1000U;
    mmio_wr16(0x40030400U, cur);
}

/* Clean PRIME JPEG DMA + Core + IF teardown (matching stock toggle_pointer_field_flags @ 0x105004a4) */
static void prime_jpeg_teardown(void) {
    mmio_wr16(0x40030f00U, mmio_rd16(0x40030f00U) & 0x03fdU);
    mmio_wr16(0x40030f20U, mmio_rd16(0x40030f20U) & 0x000fU);
    mmio_wr8(0x40030001U, 0x80U);
    mmio_wr16(0x40030400U, mmio_rd16(0x40030400U) & 0x383fU);
    mmio_wr16(0x40030400U, 0x2000U);
    mmio_wr16(0x40030400U, 0x0000U);
}

static uint8_t g_layer_a_has_orig = 0U;

void k10d_layer_a_snapshot_orig(void) {
    if (!k10d_prime_ensure_buffers()) return;
    memcpy((void *)(uintptr_t)K10D_PLAY_ORIG_BUF,
           (const void *)(uintptr_t)k10d_lvgl_get_layer_a_draw_fb(),
           K10D_LAYER_A_BYTES);
    g_layer_a_has_orig = 1U;
}

void k10d_layer_a_apply_zoom(int zoom, int pan_x, int pan_y) {
    if (!k10d_prime_ensure_buffers()) return;
    if (!g_layer_a_has_orig) k10d_layer_a_snapshot_orig();
    if (zoom <= 1) {
        memcpy((void *)(uintptr_t)K10D_LAYER_A_BASE,
               (const void *)(uintptr_t)K10D_PLAY_ORIG_BUF,
               K10D_LAYER_A_BYTES);
        return;
    }
    if (zoom > 20) zoom = 20;
    if (pan_x < -100) pan_x = -100; else if (pan_x > 100) pan_x = 100;
    if (pan_y < -100) pan_y = -100; else if (pan_y > 100) pan_y = 100;

    int cw = (640 / zoom) & ~1;
    int ch = (480 / zoom) & ~1;
    if (cw < 32) cw = 32;
    if (ch < 24) ch = 24;
    int max_x = 640 - cw;
    int max_y = 480 - ch;
    int x0 = (((max_x * (pan_x + 100)) / 200)) & ~1;
    int y0 = (((max_y * (pan_y + 100)) / 200)) & ~1;

    const uint8_t *src_y  = (const uint8_t *)(uintptr_t)K10D_PLAY_ORIG_BUF;
    const uint8_t *src_cb = src_y + K10D_FB_CB_OFF;
    const uint8_t *src_cr = src_y + K10D_FB_CR_OFF;
    uint8_t *dst_y  = (uint8_t *)(uintptr_t)K10D_LAYER_A_BASE;
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    /* Precompute fixed-point x source indices for Y (640) and C (320) */
    uint16_t sx_y[640];
    uint16_t sx_c[320];
    uint32_t step_x = ((uint32_t)cw << 16) / 640U;
    uint32_t acc = (uint32_t)x0 << 16;
    for (int x = 0; x < 640; x++, acc += step_x) sx_y[x] = (uint16_t)(acc >> 16);
    uint32_t step_cx = ((uint32_t)(cw >> 1) << 16) / 320U;
    acc = (uint32_t)(x0 >> 1) << 16;
    for (int x = 0; x < 320; x++, acc += step_cx) sx_c[x] = (uint16_t)(acc >> 16);

    uint32_t step_y = ((uint32_t)ch << 16) / 480U;
    acc = (uint32_t)y0 << 16;
    for (int y = 0; y < 480; y++, acc += step_y) {
        if (y == 160 || y == 320) check_kernel_call_success_10459fea(1U);
        const uint8_t *srow = src_y + (size_t)(acc >> 16) * 640U;
        uint8_t *drow = dst_y + (size_t)y * 640U;
        for (int x = 0; x < 640; x++) drow[x] = srow[sx_y[x]];
    }
    uint32_t step_cy = ((uint32_t)(ch >> 1) << 16) / 240U;
    acc = (uint32_t)(y0 >> 1) << 16;
    for (int y = 0; y < 240; y++, acc += step_cy) {
        size_t sy = (size_t)(acc >> 16) * 320U;
        const uint8_t *scb = src_cb + sy;
        const uint8_t *scr = src_cr + sy;
        uint8_t *dcb = dst_cb + (size_t)y * 320U;
        uint8_t *dcr = dst_cr + (size_t)y * 320U;
        for (int x = 0; x < 320; x++) {
            uint16_t sx = sx_c[x];
            dcb[x] = scb[sx];
            dcr[x] = scr[sx];
        }
    }
}

/* Compute 16-bin luma histogram directly from Layer A (0x8FA7AC00) */
void k10d_layer_a_compute_luma_hist(uint8_t hist16[16]) {
    const uint8_t *ya = (const uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_draw_fb();
    uint32_t bins[16];
    memset(bins, 0, sizeof(bins));
    /* Sample every 2nd row x every 2nd pixel (320x240 = 76800 samples, super fast) */
    for (int y = 0; y < 480; y += 2) {
        const uint8_t *row = ya + (size_t)y * 640U;
        for (int x = 0; x < 640; x += 2) {
            bins[row[x] >> 4]++;
        }
    }
    k10d_layer_a_normalize_hist(bins, hist16);
}

/* ---- Standard EXIF 2.21 APP1 Parser (MM big-endian and II little-endian) ---- */
static uint16_t rd_u16_e(const uint8_t *p, int le) {
    return le ? (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8))
              : (uint16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}
static uint32_t rd_u32_e(const uint8_t *p, int le) {
    return le ? ((uint32_t)p[0] | ((uint32_t)p[1] << 8) |
                 ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24))
              : (((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
                 ((uint32_t)p[2] << 8) | (uint32_t)p[3]);
}

static void copy_exif_str(char *dst, size_t dst_sz, const uint8_t *tiff, uint32_t tiff_len,
                          uint32_t cnt, uint32_t val_off, const uint8_t *val_inline) {
    if (dst_sz == 0) return;
    const uint8_t *src = NULL;
    if (cnt <= 4U) {
        src = val_inline;
    } else if (val_off < tiff_len) {
        if (cnt > tiff_len - val_off) cnt = tiff_len - val_off;
        src = tiff + val_off;
    }
    if (!src) return;
    size_t n = (cnt < dst_sz - 1U) ? (size_t)cnt : (dst_sz - 1U);
    size_t j = 0;
    for (size_t i = 0; i < n; i++) {
        uint8_t c = src[i];
        if (c == 0) break;
        if (c >= 0x20 && c < 0x7f) dst[j++] = (char)c;
    }
    while (j > 0 && dst[j - 1] == ' ') j--;
    dst[j] = '\0';
}

static void parse_ifd(const uint8_t *tiff, uint32_t tiff_len, uint32_t ifd_off,
                      int le, k10d_exif_info_t *out, uint32_t *exif_ifd_out) {
    if (ifd_off + 2U > tiff_len) return;
    uint16_t n = rd_u16_e(tiff + ifd_off, le);
    if (n > 128U) n = 128U;
    uint32_t pos = ifd_off + 2U;
    for (uint16_t i = 0; i < n && pos + 12U <= tiff_len; i++, pos += 12U) {
        uint16_t tag  = rd_u16_e(tiff + pos, le);
        uint16_t type = rd_u16_e(tiff + pos + 2U, le);
        uint32_t cnt  = rd_u32_e(tiff + pos + 4U, le);
        uint32_t val  = rd_u32_e(tiff + pos + 8U, le);
        const uint8_t *vin = tiff + pos + 8U;
        if (tag == 0x010eU && type == 2U) {
            copy_exif_str(out->description, sizeof(out->description), tiff, tiff_len, cnt, val, vin);
        } else if (tag == 0x010fU && type == 2U) {
            copy_exif_str(out->make, sizeof(out->make), tiff, tiff_len, cnt, val, vin);
        } else if (tag == 0x0110U && type == 2U) {
            copy_exif_str(out->model, sizeof(out->model), tiff, tiff_len, cnt, val, vin);
        } else if (tag == 0x0131U && type == 2U) {
            copy_exif_str(out->software, sizeof(out->software), tiff, tiff_len, cnt, val, vin);
        } else if ((tag == 0x0132U || tag == 0x9003U) && type == 2U) {
            if (out->datetime[0] == '\0' || tag == 0x9003U)
                copy_exif_str(out->datetime, sizeof(out->datetime), tiff, tiff_len, cnt, val, vin);
        } else if (tag == 0x013bU && type == 2U) {
            copy_exif_str(out->artist, sizeof(out->artist), tiff, tiff_len, cnt, val, vin);
        } else if (tag == 0xa434U && type == 2U) {
            copy_exif_str(out->lens_model, sizeof(out->lens_model), tiff, tiff_len, cnt, val, vin);
        } else if (tag == 0x8769U && exif_ifd_out) {
            *exif_ifd_out = val;
        } else if (tag == 0x829aU && type == 5U && val + 8U <= tiff_len) {
            out->exp_num = rd_u32_e(tiff + val, le);
            out->exp_den = rd_u32_e(tiff + val + 4U, le);
        } else if (tag == 0x829dU && type == 5U && val + 8U <= tiff_len) {
            out->fnum_num = rd_u32_e(tiff + val, le);
            out->fnum_den = rd_u32_e(tiff + val + 4U, le);
        } else if (tag == 0x8827U && type == 3U) {
            out->iso = rd_u16_e(vin, le);
        } else if (tag == 0x920aU && type == 5U && val + 8U <= tiff_len) {
            out->focal_num = rd_u32_e(tiff + val, le);
            out->focal_den = rd_u32_e(tiff + val + 4U, le);
        } else if (tag == 0xc628U && type == 5U && cnt == 3U && val + 24U <= tiff_len) {
            /* DNG AsShotNeutral: 3 RATIONALs (r_inv, g_inv, b_inv) -> Q8 WB gains relative to G=256 */
            uint32_t rn = rd_u32_e(tiff + val + 0U,  le);
            uint32_t rd = rd_u32_e(tiff + val + 4U,  le);
            uint32_t gn = rd_u32_e(tiff + val + 8U,  le);
            uint32_t gd = rd_u32_e(tiff + val + 12U, le);
            uint32_t bn = rd_u32_e(tiff + val + 16U, le);
            uint32_t bd = rd_u32_e(tiff + val + 20U, le);
            if (rn > 0U && rd > 0U && gn > 0U && gd > 0U && bn > 0U && bd > 0U) {
                uint64_t r_den = (uint64_t)gd * (uint64_t)rn;
                uint64_t b_den = (uint64_t)gd * (uint64_t)bn;
                uint64_t wr = (256ULL * (uint64_t)gn * (uint64_t)rd + (r_den >> 1)) / r_den;
                uint64_t wb = (256ULL * (uint64_t)gn * (uint64_t)bd + (b_den >> 1)) / b_den;
                if (wr < 0x0080ULL) wr = 0x0080ULL; else if (wr > 0x0380ULL) wr = 0x0380ULL;
                if (wb < 0x0080ULL) wb = 0x0080ULL; else if (wb > 0x0380ULL) wb = 0x0380ULL;
                out->as_shot_wb_r = (uint16_t)wr;
                out->as_shot_wb_b = (uint16_t)wb;
            }
        }
    }
}

void k10d_tiff_parse_exif(const uint8_t *tiff, uint32_t tlen, k10d_exif_info_t *out) {
    memset(out, 0, sizeof(*out));
    if (!tiff || tlen < 16U) return;
    int le = (tiff[0] == 'I' && tiff[1] == 'I');
    int be = (tiff[0] == 'M' && tiff[1] == 'M');
    if ((!le && !be) || rd_u16_e(tiff + 2U, le) != 0x002aU) return;
    out->has_exif = 1;
    out->width = 3936U;
    out->height = 2624U;
    uint32_t ifd0 = rd_u32_e(tiff + 4U, le);
    uint32_t exif_ifd = 0;
    if (ifd0 >= 8U && ifd0 < tlen) {
        parse_ifd(tiff, tlen, ifd0, le, out, &exif_ifd);
        if (exif_ifd >= 8U && exif_ifd < tlen && exif_ifd != ifd0)
            parse_ifd(tiff, tlen, exif_ifd, le, out, NULL);
    }
}

static int scan_ifd_for_preview(const uint8_t *tiff, uint32_t tlen, uint32_t ifd_off,
                                int le, uint32_t *jpg_off_out, uint32_t *jpg_len_out,
                                uint32_t *next_ifd_out, uint32_t sub_ifds[2], int *n_sub) {
    if (ifd_off < 8U || ifd_off + 2U > tlen) return 0;
    uint16_t cnt = rd_u16_e(tiff + ifd_off, le);
    if (cnt > 64U) cnt = 64U;
    uint32_t joff = 0U, jlen = 0U;
    uint32_t pos = ifd_off + 2U;
    for (uint16_t i = 0; i < cnt; i++, pos += 12U) {
        if (pos + 12U > tlen) break;
        uint16_t tag = rd_u16_e(tiff + pos, le);
        uint16_t typ = rd_u16_e(tiff + pos + 2U, le);
        uint32_t num = rd_u32_e(tiff + pos + 4U, le);
        uint32_t val = (typ == 3U && num == 1U) ? (uint32_t)rd_u16_e(tiff + pos + 8U, le)
                                                : rd_u32_e(tiff + pos + 8U, le);
        if (tag == 0x0201U) joff = val;
        else if (tag == 0x0202U) jlen = val;
        else if (tag == 0x014aU && sub_ifds && n_sub) {
            if (num == 1U) {
                if (*n_sub < 2) sub_ifds[(*n_sub)++] = val;
            } else if (num >= 2U && val >= 8U && val + 8U <= tlen) {
                for (uint32_t k = 0; k < num && k < 2U && *n_sub < 2; k++)
                    sub_ifds[(*n_sub)++] = rd_u32_e(tiff + val + k * 4U, le);
            }
        }
    }
    if (next_ifd_out) {
        uint32_t noff_pos = ifd_off + 2U + (uint32_t)rd_u16_e(tiff + ifd_off, le) * 12U;
        *next_ifd_out = (noff_pos + 4U <= tlen) ? rd_u32_e(tiff + noff_pos, le) : 0U;
    }
    if (joff >= 8U && jlen >= 128U && jlen <= (4U * 1024U * 1024U)) {
        if (jpg_off_out) *jpg_off_out = joff;
        if (jpg_len_out) *jpg_len_out = jlen;
        return 1;
    }
    return 0;
}

int k10d_tiff_find_preview_jpeg(const uint8_t *tiff, uint32_t tlen,
                                uint32_t *jpg_off_out, uint32_t *jpg_len_out) {
    if (!tiff || tlen < 16U) return 0;
    int le = (tiff[0] == 'I' && tiff[1] == 'I');
    int be = (tiff[0] == 'M' && tiff[1] == 'M');
    if ((!le && !be) || rd_u16_e(tiff + 2U, le) != 0x002aU) return 0;
    uint32_t ifd = rd_u32_e(tiff + 4U, le);
    uint32_t sub_ifds[2] = {0U, 0U};
    int n_sub = 0;
    for (int step = 0; step < 4 && ifd >= 8U && ifd < tlen; step++) {
        uint32_t nxt = 0U;
        if (scan_ifd_for_preview(tiff, tlen, ifd, le, jpg_off_out, jpg_len_out,
                                 &nxt, (step == 0) ? sub_ifds : NULL, (step == 0) ? &n_sub : NULL))
            return 1;
        if (nxt == ifd) break;
        ifd = nxt;
    }
    for (int s = 0; s < n_sub; s++) {
        if (scan_ifd_for_preview(tiff, tlen, sub_ifds[s], le, jpg_off_out, jpg_len_out,
                                 NULL, NULL, NULL))
            return 1;
    }
    return 0;
}

int k10d_tiff_scan_ifd_buf(const uint8_t *buf, uint32_t buf_len, uint32_t buf_file_off,
                           uint32_t ifd_file_off, int le, k10d_tiff_ifd_scan_t *out) {
    if (!buf || !out || ifd_file_off < buf_file_off) return 0;
    uint32_t rel = ifd_file_off - buf_file_off;
    if (rel + 2U > buf_len) return 0;
    memset(out, 0, sizeof(*out));
    uint16_t cnt = rd_u16_e(buf + rel, le);
    uint16_t scan_cnt = (cnt > 96U) ? 96U : cnt;
    uint32_t pos = rel + 2U;
    uint32_t joff = 0U, jlen = 0U;
    uint32_t soff = 0U, slen = 0U, snum = 0U;
    uint32_t img_w = 0U, img_h = 0U, comp = 0U, photo = 0U;
    for (uint16_t i = 0; i < scan_cnt; i++, pos += 12U) {
        if (pos + 12U > buf_len) break;
        uint16_t tag = rd_u16_e(buf + pos, le);
        uint16_t typ = rd_u16_e(buf + pos + 2U, le);
        uint32_t num = rd_u32_e(buf + pos + 4U, le);
        uint32_t val = (typ == 3U && num == 1U) ? (uint32_t)rd_u16_e(buf + pos + 8U, le)
                                                : rd_u32_e(buf + pos + 8U, le);
        if (tag == 0x0100U) img_w = val;
        else if (tag == 0x0101U) img_h = val;
        else if (tag == 0x0103U) comp = val;
        else if (tag == 0x0106U) photo = val;
        else if (tag == 0x0111U) { soff = val; snum = num; }
        else if (tag == 0x0117U) slen = val;
        else if (tag == 0x0201U) joff = val;
        else if (tag == 0x0202U) jlen = val;
        else if (tag == 0x014aU) {
            if (num == 1U) {
                if (out->n_sub < 4) out->sub_ifds[out->n_sub++] = val;
            } else if (num >= 2U && val >= buf_file_off && (val - buf_file_off) + 4U <= buf_len) {
                uint32_t srel = val - buf_file_off;
                for (uint32_t k = 0; k < num && k < 4U && out->n_sub < 4; k++) {
                    if (srel + k * 4U + 4U <= buf_len)
                        out->sub_ifds[out->n_sub++] = rd_u32_e(buf + srel + k * 4U, le);
                }
            }
        }
    }
    uint32_t noff_pos = rel + 2U + (uint32_t)cnt * 12U;
    if (noff_pos + 4U <= buf_len) out->next_ifd = rd_u32_e(buf + noff_pos, le);

    if (joff >= 8U && jlen >= 128U && jlen <= (4U * 1024U * 1024U)) {
        out->jpg_off = joff;
        out->jpg_len = jlen;
    } else if ((comp == 6U || comp == 7U) && photo != 32803U && snum == 1U &&
               soff >= 8U && slen >= 128U && slen <= (4U * 1024U * 1024U)) {
        out->jpg_off = soff;
        out->jpg_len = slen;
    }
    if (comp == 1U && snum == 1U && soff >= 8U &&
        img_w >= 64U && img_w <= 320U && img_h >= 48U && img_h <= 240U &&
        slen == img_w * img_h * 3U) {
        out->rgb_off = soff;
        out->rgb_len = slen;
        out->rgb_w = (uint16_t)img_w;
        out->rgb_h = (uint16_t)img_h;
    }
    if (comp == 1U && snum == 1U && soff >= 8U &&
        img_w >= 3000U && img_w <= 4096U && img_h >= 2000U && img_h <= 3000U &&
        slen >= (img_w * img_h * 3U) / 2U) {
        out->raw_off = soff;
        out->raw_len = slen;
        out->raw_w = (uint16_t)img_w;
        out->raw_h = (uint16_t)img_h;
    }
    return 1;
}

static void parse_pentax_makernote_raw(const uint8_t *tiff, uint32_t tlen,
                                       uint32_t mo, int parent_le, k10d_raw_info_t *out) {
    if (!tiff || !out || mo < 8U || mo + 12U > tlen) return;
    uint32_t ifd_off = 0U, base_shift = 0U;
    int m_le = parent_le;
    if (tiff[mo] == 'A' && tiff[mo + 1U] == 'O' && tiff[mo + 2U] == 'C' && tiff[mo + 3U] == 0U) {
        m_le = (tiff[mo + 4U] == 'I' && tiff[mo + 5U] == 'I');
        ifd_off = mo + 6U;
        base_shift = 0U;
    } else if (tiff[mo] == 'P' && tiff[mo + 1U] == 'E' && tiff[mo + 2U] == 'N' && tiff[mo + 3U] == 'T') {
        m_le = (tiff[mo + 8U] == 'I' && tiff[mo + 9U] == 'I');
        ifd_off = mo + 10U;
        base_shift = mo;
    } else {
        return;
    }
    if (ifd_off + 2U > tlen) return;
    uint16_t cnt = rd_u16_e(tiff + ifd_off, m_le);
    if (cnt > 128U) cnt = 128U;
    uint32_t pos = ifd_off + 2U;
    for (uint16_t i = 0U; i < cnt; i++, pos += 12U) {
        if (pos + 12U > tlen) break;
        uint16_t tag = rd_u16_e(tiff + pos, m_le);
        uint16_t typ = rd_u16_e(tiff + pos + 2U, m_le);
        uint32_t num = rd_u32_e(tiff + pos + 4U, m_le);
        uint32_t val = (typ == 3U && num == 1U) ? (uint32_t)rd_u16_e(tiff + pos + 8U, m_le)
                                                : rd_u32_e(tiff + pos + 8U, m_le);
        if (tag == 0x0201U && num >= 4U) {
            uint32_t off = base_shift + val;
            if (off + 8U <= tlen) {
                uint32_t wr = rd_u16_e(tiff + off, m_le);
                uint32_t wgr = rd_u16_e(tiff + off + 2U, m_le);
                uint32_t wgb = rd_u16_e(tiff + off + 4U, m_le);
                uint32_t wb = rd_u16_e(tiff + off + 6U, m_le);
                if (wgr > 0U && wgb > 0U && wr > 0U && wb > 0U) {
                    uint32_t rq8 = (wr * 256U + (wgr >> 1)) / wgr;
                    uint32_t bq8 = (wb * 256U + (wgb >> 1)) / wgb;
                    if (rq8 >= 128U && rq8 <= 768U && bq8 >= 128U && bq8 <= 768U) {
                        out->wb_r = (uint16_t)rq8;
                        out->wb_b = (uint16_t)bq8;
                        out->has_wb = 1U;
                    }
                }
            }
        } else if (tag == 0x0220U && num >= 53U) {
            uint32_t off = base_shift + val;
            if (off + 53U <= tlen) {
                uint32_t dep = ((uint32_t)rd_u16_e(tiff + off, m_le) + 12U) & 15U;
                if (dep == 13U) {
                    out->huff_init = rd_u16_e(tiff + off + 2U, m_le) & 0x03ffU;
                    for (uint32_t c = 0U; c < 13U; c++) {
                        uint16_t code12 = rd_u16_e(tiff + off + 14U + c * 2U, m_le) & 0x0fffU;
                        uint16_t hlen   = (uint16_t)(tiff[off + 40U + c] & 0x0fU);
                        out->huff_regs[c] = (uint16_t)((code12 << 4) | hlen);
                    }
                    out->has_huff = 1U;
                }
            }
        }
    }
}

static int scan_ifd_for_raw_info(const uint8_t *tiff, uint32_t tlen, uint32_t ifd_off,
                                 int le, k10d_raw_info_t *out, uint32_t *next_ifd_out,
                                 uint32_t sub_ifds[4], int *n_sub, uint32_t *exif_ifd_out) {
    if (ifd_off < 8U || ifd_off + 2U > tlen) return 0;
    uint16_t cnt = rd_u16_e(tiff + ifd_off, le);
    if (cnt > 96U) cnt = 96U;
    uint32_t w = 0U, h = 0U, comp = 1U, bps = 12U, soff = 0U, slen = 0U;
    uint32_t pos = ifd_off + 2U;
    for (uint16_t i = 0; i < cnt; i++, pos += 12U) {
        if (pos + 12U > tlen) break;
        uint16_t tag = rd_u16_e(tiff + pos, le);
        uint16_t typ = rd_u16_e(tiff + pos + 2U, le);
        uint32_t num = rd_u32_e(tiff + pos + 4U, le);
        uint32_t val = (typ == 3U && num == 1U) ? (uint32_t)rd_u16_e(tiff + pos + 8U, le)
                                                : rd_u32_e(tiff + pos + 8U, le);
        if (tag == 0x0100U) w = val;
        else if (tag == 0x0101U) h = val;
        else if (tag == 0x0102U && num == 1U) bps = val;
        else if (tag == 0x0103U) comp = val;
        else if (tag == 0x0111U) soff = val;
        else if (tag == 0x0117U) slen = val;
        else if (tag == 0x8769U && exif_ifd_out) *exif_ifd_out = val;
        else if (tag == 0x927cU && out) parse_pentax_makernote_raw(tiff, tlen, val, le, out);
        else if (tag == 0x014aU && sub_ifds && n_sub) {
            if (num == 1U) {
                if (*n_sub < 4) sub_ifds[(*n_sub)++] = val;
            } else if (num >= 2U && val >= 8U && val + 4U <= tlen) {
                for (uint32_t k = 0; k < num && k < 4U && *n_sub < 4; k++) {
                    if (val + (k + 1U) * 4U <= tlen)
                        sub_ifds[(*n_sub)++] = rd_u32_e(tiff + val + k * 4U, le);
                }
            }
        }
    }
    if (next_ifd_out) {
        uint32_t noff_pos = ifd_off + 2U + (uint32_t)rd_u16_e(tiff + ifd_off, le) * 12U;
        *next_ifd_out = (noff_pos + 4U <= tlen) ? rd_u32_e(tiff + noff_pos, le) : 0U;
    }
    /* Match full-resolution uncompressed 12-bit RAW (comp=1, >=10MB) OR Pentax PEF lossless (comp=65535, >=1MB) */
    int is_uncomp = (comp == 1U && bps == 12U && slen >= 10000000U && (w == 0U || w >= 3000U));
    int is_pef    = (comp == 65535U && slen >= 1000000U && (w == 0U || w >= 3000U));
    if (soff >= 512U && (is_uncomp || is_pef)) {
        if (out) {
            out->strip_off   = soff;
            out->strip_len   = slen;
            out->width       = (uint16_t)(w ? w : 3936U);
            out->height      = (uint16_t)(h ? h : 2624U);
            out->compression = (uint16_t)comp;
        }
        return 1;
    }
    return 0;
}

int k10d_tiff_find_raw_info(const uint8_t *tiff, uint32_t tlen, k10d_raw_info_t *out) {
    if (!tiff || tlen < 16U || !out) return 0;
    memset(out, 0, sizeof(*out));
    int le = (tiff[0] == 'I' && tiff[1] == 'I');
    int be = (tiff[0] == 'M' && tiff[1] == 'M');
    if ((!le && !be) || rd_u16_e(tiff + 2U, le) != 0x002aU) return 0;
    uint32_t ifd = rd_u32_e(tiff + 4U, le);
    uint32_t sub_ifds[4] = {0U, 0U, 0U, 0U};
    uint32_t exif_ifd = 0U;
    int n_sub = 0, found = 0;
    for (int step = 0; step < 4 && ifd >= 8U && ifd < tlen; step++) {
        uint32_t nxt = 0U;
        if (scan_ifd_for_raw_info(tiff, tlen, ifd, le, out, &nxt,
                                  (step == 0) ? sub_ifds : NULL,
                                  (step == 0) ? &n_sub : NULL,
                                  (step == 0) ? &exif_ifd : NULL)) {
            found = 1;
        }
        if (nxt == ifd) break;
        ifd = nxt;
    }
    for (int s = 0; s < n_sub && !found; s++) {
        if (scan_ifd_for_raw_info(tiff, tlen, sub_ifds[s], le, out, NULL, NULL, NULL, NULL))
            found = 1;
    }
    /* Always scan ExifIFD if present so Pentax MakerNote 0x0220 HuffmanTable & 0x0201 WB are parsed */
    if (exif_ifd >= 8U && exif_ifd < tlen) {
        (void)scan_ifd_for_raw_info(tiff, tlen, exif_ifd, le, out, NULL, NULL, NULL, NULL);
    }
    return found;
}

int k10d_tiff_find_raw_strip(const uint8_t *tiff, uint32_t tlen,
                             uint32_t *strip_off_out, uint32_t *strip_len_out) {
    k10d_raw_info_t info;
    if (!k10d_tiff_find_raw_info(tiff, tlen, &info)) return 0;
    if (strip_off_out) *strip_off_out = info.strip_off;
    if (strip_len_out) *strip_len_out = info.strip_len;
    return 1;
}

int k10d_prime_decode_pef_hw(const uint8_t *comp_src, uint32_t comp_len,
                             uint8_t *raw_dst, uint16_t w, uint16_t h,
                             const k10d_raw_info_t *info) {
    /* Stock K10D ROM default 13-category Huffman table (prime_huff_sched_load_tables @ 0x10503d5c) */
    static const uint16_t k_def_huff[13] = {
        0xf005U, 0xc003U, 0x8003U, 0x0002U, 0x4002U, 0xa003U, 0xe004U,
        0xf806U, 0xfc07U, 0xfe08U, 0xff09U, 0xff8aU, 0xffcaU
    };
    if (!comp_src || !raw_dst || comp_len < 64U || !w || !h) return 0;
    uint8_t sv_pef = mmio_rd8(K10D_ICR_PEF);
    mmio_wr8(K10D_ICR_PEF, 0x1fU);

    mmio_wr16(0x40090000U, 0x8000U);
    mmio_wr16(0x40090000U, 0x0000U);
    mmio_wr16(0x40090006U, 0x8000U);
    mmio_wr16(0x40090004U, 0x8000U);
    mmio_wr16(0x40090008U, (uint16_t)(w & 0x1fe0U));
    mmio_wr16(0x4009000aU, (uint16_t)(h & 0x0ffeU));
    mmio_wr32(0x4009000cU, ((uint32_t)(uintptr_t)comp_src) & 0x3ffffff0U);
    mmio_wr32(0x40090010U, ((uint32_t)(uintptr_t)raw_dst)  & 0x3ffffff0U);
    mmio_wr16(0x40090014U, (info && info->has_huff) ? (uint16_t)(info->huff_init & 0x03ffU) : 0x0000U);
    const uint16_t *ht = (info && info->has_huff) ? info->huff_regs : k_def_huff;
    for (uint32_t c = 0U; c < 13U; c++) {
        mmio_wr16(0x40090016U + c * 2U, ht[c]);
    }
    uint32_t max_b = (comp_len + 63U) & 0x03ffffc0U;
    if (max_b < 64U) max_b = 64U;
    mmio_wr32(0x40090030U, max_b);

    k10d_sdram_dma_barrier();
    /* Bit 14 = START, bit 0 = 1 = DECODE (verified against prime_huff_sched_start_decode @ 0x10503c40) */
    mmio_wr16(0x40090002U, 0x4001U);

    int ok = wait_u16_mask(0x40090006U, 0x8000U, 2000U);
    k10d_sdram_dma_barrier();
    mmio_wr16(0x40090006U, 0x8000U);
    mmio_wr16(0x40090004U, 0x0000U);
    mmio_wr16(0x40090002U, 0x0000U);
    mmio_wr8(K10D_ICR_PEF, sv_pef);
    return ok ? 1 : 0;
}

int k10d_prime_imgp_c_run(uint8_t mode, uint8_t phase_d8,
                          const uint8_t *src0, const uint8_t *src1, uint8_t *dst,
                          uint16_t w, uint16_t h,
                          uint16_t s0_px, uint16_t s1_px, uint16_t dst_px,
                          const uint16_t da[4], const uint16_t e2[4],
                          uint16_t clip_max, uint16_t *count_out) {
    if (!src0 || !w || !h) return 0;
    uint8_t sv_imgp = mmio_rd8(K10D_ICR_IMGP);
    mmio_wr8(K10D_ICR_IMGP, 0x1fU);

    uint16_t sv_ien = mmio_rd16(0x40060030U);
    mmio_wr16(0x40060030U, (uint16_t)(sv_ien & 0x0024U)); /* disable Engine C IRQ bit 3 while polling */
    mmio_wr16(0x40060032U, 0x0008U); /* clear Engine C W1C status bit */

    mmio_wr16(0x400600c0U, (uint16_t)mode); /* clear bit 14 before programming & ensure 0->1 start edge */
    mmio_wr16(0x400600c2U, (uint16_t)(w & 0x1ff8U));
    mmio_wr16(0x400600c4U, (uint16_t)(h & 0x0ffeU));
    mmio_wr16(0x400600c6U, (uint16_t)((s0_px ? s0_px : w) & 0x1ff0U));
    mmio_wr16(0x400600c8U, (uint16_t)((s1_px ? s1_px : w) & 0x1ff0U));
    mmio_wr16(0x400600caU, (uint16_t)((dst_px ? dst_px : w) & 0x1ff0U));
    mmio_wr32(0x400600ccU, ((uint32_t)(uintptr_t)src0) & 0x3ffffff0U);
    mmio_wr32(0x400600d0U, src1 ? (((uint32_t)(uintptr_t)src1) & 0x3ffffff0U) : 0U);
    mmio_wr32(0x400600d4U, dst  ? (((uint32_t)(uintptr_t)dst)  & 0x3ffffff0U) : 0U);
    mmio_wr16(0x400600d8U, (uint16_t)(phase_d8 & 0x0003U));
    for (uint32_t i = 0U; i < 4U; i++) {
        mmio_wr16(0x400600daU + i * 2U, da ? da[i] : 0x0080U);
        mmio_wr16(0x400600e2U + i * 2U, e2 ? e2[i] : 0x0000U);
    }
    mmio_wr16(0x400600eaU, clip_max ? (uint16_t)(clip_max & 0x0fffU) : 0x0fffU);
    mmio_wr16(0x400600ecU, 0x0fffU);
    mmio_wr16(0x400600f0U, 0x0000U);
    mmio_wr16(0x400600f2U, 0x0000U);

    k10d_sdram_dma_barrier();
    mmio_wr16(0x400600c0U, (uint16_t)(0x4000U | (uint16_t)mode));

    int ok = wait_u16_mask(0x40060032U, 0x0008U, 1500U);
    mmio_wr16(0x400600c0U, (uint16_t)mode); /* clear run bit 14 after completion (matches stock driver) */
    k10d_sdram_dma_barrier();
    if (count_out) *count_out = mmio_rd16(0x400600f4U);
    mmio_wr16(0x40060032U, 0x0008U);
    mmio_wr16(0x40060030U, (uint16_t)(sv_ien & 0x002cU));
    mmio_wr8(K10D_ICR_IMGP, sv_imgp);
    return ok ? 1 : 0;
}

void k10d_exif_parse(const uint8_t *jpg, uint32_t len, k10d_exif_info_t *out) {
    memset(out, 0, sizeof(*out));
    if (!jpg || len < 4U || jpg[0] != 0xffU || jpg[1] != 0xd8U) return;
    uint32_t off = 2U;
    for (int seg = 0; seg < 64 && off + 4U < len; seg++) {
        while (off < len && jpg[off] != 0xffU) off++;
        while (off < len && jpg[off] == 0xffU) off++;
        if (off >= len) break;
        uint8_t m = jpg[off++];
        if (m == 0xd9U || m == 0xdaU) break;
        if (m >= 0xd0U && m <= 0xd8U) continue;
        if (off + 2U > len) break;
        uint16_t slen = (uint16_t)(((uint16_t)jpg[off] << 8) | jpg[off + 1U]);
        if (slen < 2U || off + slen > len) break;
        const uint8_t *sp = jpg + off + 2U;
        uint32_t pay = (uint32_t)slen - 2U;
        if (m >= 0xc0U && m <= 0xc3U && pay >= 9U) {
            out->sof_marker = m;
            out->height = (uint16_t)(((uint16_t)sp[1] << 8) | sp[2]);
            out->width  = (uint16_t)(((uint16_t)sp[3] << 8) | sp[4]);
            uint8_t sf  = sp[7];
            out->subsampling = (sf == 0x11U) ? 0U : (sf == 0x21U) ? 1U : (sf == 0x22U) ? 2U : 1U;
        } else if (m == 0xe1U && pay > 14U &&
                   sp[0] == 'E' && sp[1] == 'x' && sp[2] == 'i' &&
                   sp[3] == 'f' && sp[4] == 0 && sp[5] == 0) {
            const uint8_t *tiff = sp + 6U;
            uint32_t tlen = pay - 6U;
            int le = (tiff[0] == 'I' && tiff[1] == 'I');
            int be = (tiff[0] == 'M' && tiff[1] == 'M');
            if ((le || be) && rd_u16_e(tiff + 2U, le) == 0x002aU) {
                out->has_exif = 1;
                uint32_t ifd0 = rd_u32_e(tiff + 4U, le);
                uint32_t exif_ifd = 0;
                parse_ifd(tiff, tlen, ifd0, le, out, &exif_ifd);
                if (exif_ifd) parse_ifd(tiff, tlen, exif_ifd, le, out, NULL);
                /* Slice #78: Parse IFD1 (next_ifd after IFD0) for embedded EXIF JPEG preview (0x0201/0x0202) */
                if (ifd0 >= 8U && ifd0 + 2U <= tlen) {
                    uint16_t cnt0 = rd_u16_e(tiff + ifd0, le);
                    uint32_t nxt_pos = ifd0 + 2U + (uint32_t)cnt0 * 12U;
                    if (nxt_pos + 4U <= tlen) {
                        uint32_t ifd1 = rd_u32_e(tiff + nxt_pos, le);
                        if (ifd1 >= 8U && ifd1 + 2U <= tlen) {
                            uint16_t cnt1 = rd_u16_e(tiff + ifd1, le);
                            if (cnt1 > 32U) cnt1 = 32U;
                            uint32_t toff = 0U, tsz = 0U;
                            for (uint16_t k = 0; k < cnt1; k++) {
                                uint32_t ep = ifd1 + 2U + (uint32_t)k * 12U;
                                if (ep + 12U > tlen) break;
                                uint16_t tag = rd_u16_e(tiff + ep, le);
                                uint32_t val = rd_u32_e(tiff + ep + 8U, le);
                                if (tag == 0x0201U) toff = val;
                                else if (tag == 0x0202U) tsz = val;
                            }
                            if (toff >= 8U && tsz > 64U && toff + tsz <= tlen) {
                                out->thumb_off = (uint32_t)(tiff - jpg) + toff;
                                out->thumb_len = tsz;
                            }
                        }
                    }
                }
            }
        }
        off += slen;
    }
}

/* ---- Standard EXIF 2.21 APP1 Builder (Big-Endian 'MM') ---- */
static void wr_be16(uint8_t *p, uint16_t v) { p[0] = (uint8_t)(v >> 8); p[1] = (uint8_t)v; }
static void wr_be32(uint8_t *p, uint32_t v) {
    p[0] = (uint8_t)(v >> 24); p[1] = (uint8_t)(v >> 16);
    p[2] = (uint8_t)(v >> 8);  p[3] = (uint8_t)v;
}

typedef struct {
    uint8_t *tiff;
    uint32_t data_pos;
    uint32_t data_cap;
} exif_wr_t;

static uint32_t exif_add_ascii_max(exif_wr_t *w, const char *s, uint32_t max_chars, uint32_t *cnt_out) {
    uint32_t slen = s ? (uint32_t)strlen(s) : 0U;
    if (max_chars > 0U && slen > max_chars) slen = max_chars;
    uint32_t off = w->data_pos;
    if (w->data_cap > 0U) {
        if (off >= w->data_cap) {
            *cnt_out = 1U;
            return (w->data_cap > 0U) ? (w->data_cap - 1U) : 0U;
        }
        uint32_t avail = w->data_cap - off;
        if (slen + 1U > avail) slen = avail - 1U;
    }
    uint32_t n = slen + 1U;
    *cnt_out = n;
    if (slen > 0U) memcpy(w->tiff + off, s, slen);
    w->tiff[off + slen] = '\0';
    uint32_t step = (n + 1U) & ~1U;
    if (w->data_cap > 0U && off + step > w->data_cap) step = w->data_cap - off;
    w->data_pos += step;
    return off;
}
static uint32_t exif_add_ascii(exif_wr_t *w, const char *s, uint32_t *cnt_out) {
    return exif_add_ascii_max(w, s, 0U, cnt_out);
}
static uint32_t exif_add_rat(exif_wr_t *w, uint32_t num, uint32_t den) {
    if (w->data_cap > 0U && w->data_pos + 8U > w->data_cap) return 0U;
    uint32_t off = w->data_pos;
    wr_be32(w->tiff + off, num);
    wr_be32(w->tiff + off + 4U, den ? den : 1U);
    w->data_pos += 8U;
    return off;
}
static uint32_t exif_add_srat(exif_wr_t *w, int32_t num, int32_t den) {
    if (w->data_cap > 0U && w->data_pos + 8U > w->data_cap) return 0U;
    uint32_t off = w->data_pos;
    wr_be32(w->tiff + off, (uint32_t)num);
    wr_be32(w->tiff + off + 4U, (uint32_t)(den ? den : 1));
    w->data_pos += 8U;
    return off;
}
static void exif_entry(uint8_t *e, uint16_t tag, uint16_t type, uint32_t cnt, uint32_t val) {
    wr_be16(e, tag);
    wr_be16(e + 2U, type);
    wr_be32(e + 4U, cnt);
    wr_be32(e + 8U, val);
}

/* Optional photographer credit embedded as standard EXIF/TIFF tag 0x013B Artist.
 * Stored in .bss (0 NOR .data), loaded at boot from C:\ARTIST.TXT or set via cam.artist(). */
static char s_exif_artist[40];

void k10d_prime_set_artist(const char *name) {
    memset(s_exif_artist, 0, sizeof(s_exif_artist));
    if (!name) return;
    while (*name == ' ' || *name == '\t' || *name == '\r' || *name == '\n') name++;
    size_t n = 0U;
    while (name[n] != '\0' && n + 1U < sizeof(s_exif_artist)) {
        unsigned char c = (unsigned char)name[n];
        if (c == '\r' || c == '\n') break;
        s_exif_artist[n] = (c >= 0x20U && c <= 0x7eU) ? (char)c : ' ';
        n++;
    }
    while (n > 0U && s_exif_artist[n - 1U] == ' ') n--;
    s_exif_artist[n] = '\0';
}

const char *k10d_prime_get_artist(void) {
    return s_exif_artist;
}

/* Pure-integer EXIF APEX value (200 * log2(f_x10 / 10)) for 0x9205 MaxApertureValue (no libm). */
static uint32_t exif_apex_x100_from_fnum_x10(uint16_t fx) {
    static const uint16_t k_fx[] = { 10, 12, 14, 15, 17, 18, 20, 24, 28, 35, 40, 45, 56, 80, 110, 160, 220, 320 };
    static const uint16_t k_ap[] = {  0, 53, 97,117,153,170,200,253,297,361,400,434,497,600, 692, 800, 892,1000 };
    const size_t n = sizeof(k_fx) / sizeof(k_fx[0]);
    if (fx <= k_fx[0]) return k_ap[0];
    if (fx >= k_fx[n - 1U]) return k_ap[n - 1U];
    for (size_t i = 0; i + 1U < n; i++) {
        if (fx <= k_fx[i + 1U]) {
            uint32_t dx = (uint32_t)(k_fx[i + 1U] - k_fx[i]);
            uint32_t dy = (uint32_t)(k_ap[i + 1U] - k_ap[i]);
            return (uint32_t)k_ap[i] + ((uint32_t)(fx - k_fx[i]) * dy + (dx >> 1)) / dx;
        }
    }
    return 297U;
}

/* Build EXIF 2.3 APP1 segment (FF E1 len "Exif\0\0" + TIFF IFD0 + ExifIFD + optional IFD1 JPEG thumbnail).
 * Returns total APP1 segment bytes (including 2-byte FF E1 marker + 2-byte len), or 0 on overflow. */
static uint32_t build_exif_app1(uint8_t *app1, uint32_t app1_cap,
                                const k10d_capture_params_t *p,
                                const uint8_t *thumb_jpg, uint32_t thumb_len,
                                uint32_t pad_align) {
    if (!app1 || app1_cap < 1024U) return 0U;
    int has_thumb = (thumb_jpg != NULL && thumb_len > 64U && thumb_len <= 60000U &&
                     app1_cap >= 1024U + thumb_len);
    uint32_t hdr_zero = has_thumb ? 1024U : app1_cap;
    if (hdr_zero > 1024U) hdr_zero = 1024U;
    memset(app1, 0, hdr_zero);
    app1[0] = 0xffU; app1[1] = 0xe1U;
    memcpy(app1 + 4U, "Exif\0\0", 6U);
    uint8_t *tiff = app1 + 10U;
    tiff[0] = 'M'; tiff[1] = 'M';
    wr_be16(tiff + 2U, 0x002aU);
    wr_be32(tiff + 4U, 8U); /* IFD0 at offset 8 */

    const uint16_t has_artist = (s_exif_artist[0] != '\0') ? 1U : 0U;
    const uint16_t has_lens   = (p && p->lens_model && p->lens_model[0] != '\0') ? 1U : 0U;
    const uint16_t has_maxap  = (p && p->max_ap_x10 > 0U) ? 1U : 0U;
    const uint32_t fl_mm      = (p && p->focal_mm) ? p->focal_mm : 58U;
    const uint32_t fl_min     = (p && p->focal_min_mm) ? (uint32_t)p->focal_min_mm : fl_mm;
    const uint32_t fl_max     = (p && p->focal_max_mm) ? (uint32_t)p->focal_max_mm : fl_mm;
    const uint16_t fl_35mm    = (uint16_t)((fl_mm * 3U + 1U) / 2U);
    const uint16_t n_ifd0     = (uint16_t)(7U + has_artist);
    const uint16_t n_exif     = (uint16_t)(9U + (has_maxap ? 2U : 0U) + has_lens);
    const uint32_t ifd0_off   = 8U;
    const uint32_t exif_off   = ifd0_off + 2U + (uint32_t)n_ifd0 * 12U + 4U;
    const uint32_t ifd1_off   = exif_off + 2U + (uint32_t)n_exif * 12U + 4U;
    exif_wr_t w;
    w.tiff = tiff;
    w.data_pos = has_thumb ? (ifd1_off + 2U + 3U * 12U + 4U) : ifd1_off;
    w.data_cap = 1014U;

    const char *desc = (p && p->description && p->description[0]) ? p->description : "K10D PentH4X";
    const char *dt   = (p && p->datetime && p->datetime[0]) ? p->datetime : "2026:01:01 12:00:00";
    uint32_t c_desc, c_make, c_model, c_sw, c_dt, c_artist = 0U, c_lens = 0U;
    uint32_t o_desc   = exif_add_ascii(&w, desc, &c_desc);
    uint32_t o_make   = exif_add_ascii(&w, "PENTAX Corporation", &c_make);
    uint32_t o_model  = exif_add_ascii(&w, "PENTAX K10D", &c_model);
    uint32_t o_sw     = exif_add_ascii(&w, "K10D PentH4X 1.90 Lua/LVGL", &c_sw);
    uint32_t o_dt     = exif_add_ascii(&w, dt, &c_dt);
    uint32_t o_artist = has_artist ? exif_add_ascii(&w, s_exif_artist, &c_artist) : 0U;
    uint32_t o_lens   = has_lens   ? exif_add_ascii(&w, p->lens_model, &c_lens) : 0U;
    uint32_t o_exp    = exif_add_rat(&w, (p && p->exp_num) ? p->exp_num : 1U, (p && p->exp_den) ? p->exp_den : 250U);
    uint32_t o_fnum   = exif_add_rat(&w, (p && p->fnum_num) ? p->fnum_num : 28U, (p && p->fnum_den) ? p->fnum_den : 10U);
    uint32_t o_ev     = exif_add_srat(&w, p ? (int32_t)p->ev_bias_thirds : 0, 3);
    uint32_t o_maxap  = has_maxap ? exif_add_rat(&w, exif_apex_x100_from_fnum_x10(p->max_ap_x10), 100U) : 0U;
    uint32_t o_focal  = exif_add_rat(&w, fl_mm * 10U, 10U);
    uint32_t o_lspec  = 0U;
    if (has_maxap) {
        o_lspec = w.data_pos;
        exif_add_rat(&w, fl_min, 1U);
        exif_add_rat(&w, fl_max, 1U);
        exif_add_rat(&w, (uint32_t)p->max_ap_x10, 10U);
        exif_add_rat(&w, (uint32_t)p->max_ap_x10, 10U);
    }

    uint8_t *e = tiff + ifd0_off;
    wr_be16(e, n_ifd0); e += 2U;
    exif_entry(e, 0x010eU, 2U, c_desc,  o_desc);  e += 12U;
    exif_entry(e, 0x010fU, 2U, c_make,  o_make);  e += 12U;
    exif_entry(e, 0x0110U, 2U, c_model, o_model); e += 12U;
    exif_entry(e, 0x0112U, 3U, 1U,      1U << 16);e += 12U;
    exif_entry(e, 0x0131U, 2U, c_sw,    o_sw);    e += 12U;
    exif_entry(e, 0x0132U, 2U, c_dt,    o_dt);    e += 12U;
    if (has_artist) {
        exif_entry(e, 0x013bU, 2U, c_artist, o_artist); e += 12U;
    }
    exif_entry(e, 0x8769U, 4U, 1U,      exif_off);e += 12U;
    wr_be32(e, has_thumb ? ifd1_off : 0U); /* next IFD = IFD1 when thumbnail embedded */

    e = tiff + exif_off;
    wr_be16(e, n_exif); e += 2U;
    exif_entry(e, 0x829aU, 5U, 1U, o_exp);  e += 12U;
    exif_entry(e, 0x829dU, 5U, 1U, o_fnum); e += 12U;
    exif_entry(e, 0x8827U, 3U, 1U, ((uint32_t)((p && p->iso) ? p->iso : 200U)) << 16); e += 12U;
    exif_entry(e, 0x9000U, 7U, 4U, 0x30323330U); e += 12U;
    exif_entry(e, 0x9003U, 2U, c_dt, o_dt); e += 12U;
    exif_entry(e, 0x9204U, 10U, 1U, o_ev);  e += 12U;
    if (has_maxap) {
        exif_entry(e, 0x9205U, 5U, 1U, o_maxap); e += 12U;
    }
    exif_entry(e, 0x920aU, 5U, 1U, o_focal);e += 12U;
    exif_entry(e, 0xa001U, 3U, 1U, 1U << 16); e += 12U;
    exif_entry(e, 0xa405U, 3U, 1U, ((uint32_t)fl_35mm) << 16); e += 12U;
    if (has_maxap) {
        exif_entry(e, 0xa432U, 5U, 4U, o_lspec); e += 12U;
    }
    if (has_lens) {
        exif_entry(e, 0xa434U, 2U, c_lens, o_lens); e += 12U;
    }
    wr_be32(e, 0U);

    uint32_t tiff_total = w.data_pos;
    if (has_thumb) {
        uint32_t thumb_off = (tiff_total + 3U) & ~3U;
        e = tiff + ifd1_off;
        wr_be16(e, 3U); e += 2U;
        exif_entry(e, 0x0103U, 3U, 1U, 6U << 16); e += 12U; /* Compression = 6 (JPEG) */
        exif_entry(e, 0x0201U, 4U, 1U, thumb_off); e += 12U; /* JPEGInterchangeFormat */
        exif_entry(e, 0x0202U, 4U, 1U, thumb_len); e += 12U; /* JPEGInterchangeFormatLength */
        wr_be32(e, 0U);
        memcpy(tiff + thumb_off, thumb_jpg, thumb_len);
        tiff_total = thumb_off + thumb_len;
    }
    if (pad_align > 1U) {
        while (((10U + tiff_total) & (pad_align - 1U)) != 0U && tiff_total < w.data_cap) {
            tiff[tiff_total++] = 0U;
        }
    }
    uint32_t app1_len = 2U + 6U + tiff_total;
    if (app1_len > 65533U) return 0U;
    wr_be16(app1 + 2U, (uint16_t)app1_len);
    return 2U + app1_len;
}

/* Package raw hardware JPEG (starting with FF D8) with a standard EXIF 2.3 APP1 header.
 * When dst_buf == NULL, prepends SOI+APP1 in-place right ahead of raw_jpg+2 (requires >=1024 B
 * headroom before raw_jpg, provided by K10D_PRIME_OFF_JPG_RAW=0x2401000) for zero-copy 15.5 MB JPEGs! */
static uint32_t package_jpeg_with_exif_ex(uint8_t *raw_jpg, uint32_t raw_len,
                                          const k10d_capture_params_t *p,
                                          uint8_t *dst_buf, const uint8_t **out_start) {
    if (raw_len < 4U || raw_jpg[0] != 0xffU || raw_jpg[1] != 0xd8U) return 0;

    uint8_t app1[1024];
    uint32_t app1_total = build_exif_app1(app1, sizeof(app1), p, NULL, 0U, (dst_buf == NULL) ? 16U : 0U);
    if (app1_total == 0U || app1_total > 1024U) return 0U;

    if (dst_buf == NULL) {
        /* Zero-copy in-place prepend using the 4 KB headroom before K10D_CAP_JPG_RAW! */
        uint8_t *start = raw_jpg - app1_total;
        start[0] = 0xffU; start[1] = 0xd8U;
        memcpy(start + 2U, app1, app1_total);
        if (out_start) *out_start = start;
        return raw_len + app1_total;
    }

    /* Copy SOI (FF D8) + APP1 + rest of hardware JPEG bitstream */
    dst_buf[0] = 0xffU; dst_buf[1] = 0xd8U;
    memcpy(dst_buf + 2U, app1, app1_total);
    memcpy(dst_buf + 2U + app1_total, raw_jpg + 2U, raw_len - 2U);
    if (out_start) *out_start = dst_buf;
    return raw_len + app1_total;
}

/* ---- Hybrid Fast-Poll + Wall-Clock RTOS-Tick Hardware Completion Polls ----
 * Fast-polls volatile MMIO for immediate QEMU/fast ops, then yields in 2 ms RTOS
 * ticks up to timeout_ms so real 10MP silicon operations have realistic deadlines
 * without starving Companion CPUCOM/USB tasks or hanging forever on HW faults. */
static int wait_u16_mask(uint32_t addr, uint16_t mask, uint32_t timeout_ms) {
    for (uint32_t i = 0; i < 4096U; i++) {
        uint16_t v = mmio_rd16(addr);
        if ((v & mask) != 0U && v != 0xffffU) return 1;
    }
    for (uint32_t elapsed = 0; elapsed < timeout_ms; elapsed += 2U) {
        if (k10d_ui_abort_requested()) return 0;
        if (k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(2U);
        uint16_t v = mmio_rd16(addr);
        if ((v & mask) != 0U && v != 0xffffU) return 1;
    }
    return 0;
}

static uint8_t wait_u8_mask_val(uint32_t addr, uint8_t mask, uint32_t timeout_ms) {
    for (uint32_t i = 0; i < 4096U; i++) {
        uint8_t v = mmio_rd8(addr);
        if ((v & mask) != 0U && v != 0xffU) return v;
    }
    for (uint32_t elapsed = 0; elapsed < timeout_ms; elapsed += 2U) {
        if (k10d_ui_abort_requested()) return 0U;
        if (k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(2U);
        uint8_t v = mmio_rd8(addr);
        if ((v & mask) != 0U && v != 0xffU) return v;
    }
    return 0U;
}

/* Downsample arbitrary planar YCbCr 4:2:0 (src_w x src_h, strides ystr/cstr) into 640x480 Layer A/orig */
static void downsample_420_to_640x480(const uint8_t *src_y, const uint8_t *src_cb, const uint8_t *src_cr,
                                      uint32_t src_w, uint32_t src_h, uint32_t ystr, uint32_t cstr,
                                      uint32_t dst_fb) {
    uint8_t *dst_y  = (uint8_t *)(uintptr_t)dst_fb;
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    uint16_t sx_y[640];
    uint16_t sx_c[320];
    uint32_t step_x = (src_w << 16) / 640U;
    uint32_t acc = 0U;
    for (int x = 0; x < 640; x++, acc += step_x) {
        uint32_t xi = acc >> 16;
        sx_y[x] = (uint16_t)((xi < src_w) ? xi : (src_w - 1U));
    }
    uint32_t cw = (src_w + 1U) >> 1;
    uint32_t ch = (src_h + 1U) >> 1;
    uint32_t step_cx = (cw << 16) / 320U;
    acc = 0U;
    for (int x = 0; x < 320; x++, acc += step_cx) {
        uint32_t xi = acc >> 16;
        sx_c[x] = (uint16_t)((xi < cw) ? xi : (cw - 1U));
    }

    uint32_t step_y = (src_h << 16) / 480U;
    acc = 0U;
    for (int y = 0; y < 480; y++, acc += step_y) {
        if ((y & 63) == 63 && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t sy = acc >> 16;
        if (sy >= src_h) sy = src_h - 1U;
        const uint8_t *srow = src_y + (size_t)sy * ystr;
        uint8_t *drow = dst_y + (size_t)y * 640U;
        for (int x = 0; x < 640; x += 4) {
            drow[x]     = srow[sx_y[x]];
            drow[x + 1] = srow[sx_y[x + 1]];
            drow[x + 2] = srow[sx_y[x + 2]];
            drow[x + 3] = srow[sx_y[x + 3]];
        }
    }

    uint32_t step_cy = (ch << 16) / 240U;
    acc = 0U;
    for (int y = 0; y < 240; y++, acc += step_cy) {
        if ((y & 63) == 63 && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t sy = acc >> 16;
        if (sy >= ch) sy = ch - 1U;
        const uint8_t *scb = src_cb + (size_t)sy * cstr;
        const uint8_t *scr = src_cr + (size_t)sy * cstr;
        uint8_t *dcb = dst_cb + (size_t)y * 320U;
        uint8_t *dcr = dst_cr + (size_t)y * 320U;
        for (int x = 0; x < 320; x += 4) {
            uint16_t s0 = sx_c[x], s1 = sx_c[x + 1], s2 = sx_c[x + 2], s3 = sx_c[x + 3];
            dcb[x]     = scb[s0]; dcr[x]     = scr[s0];
            dcb[x + 1] = scb[s1]; dcr[x + 1] = scr[s1];
            dcb[x + 2] = scb[s2]; dcr[x + 2] = scr[s2];
            dcb[x + 3] = scb[s3]; dcr[x + 3] = scr[s3];
        }
    }
}

/* Direct 1-pass downsample from decoded planar YCbCr 4:2:0 (src_w x src_h) straight into
 * a thumbnail rectangle (dx, dy, dw, dh) on dst_fb (640x480 YCbCr 4:2:0) — ~10x less work
 * than downsampling 3872x2592 -> 640x480 -> 274x118! */
static void downsample_420_to_rect(const uint8_t *src_y, const uint8_t *src_cb, const uint8_t *src_cr,
                                   uint32_t src_w, uint32_t src_h, uint32_t ystr, uint32_t cstr,
                                   uint32_t dst_fb, int dx, int dy, int dw, int dh) {
    dx &= ~1; dy &= ~1; dw &= ~1; dh &= ~1;
    if (dx < 0) dx = 0;
    if (dy < 0) dy = 0;
    if (dw < 4 || dh < 4 || src_w < 2U || src_h < 2U) return;
    if (dx + dw > 640) dw = (640 - dx) & ~1;
    if (dy + dh > 480) dh = (480 - dy) & ~1;

    uint8_t *dst_y  = (uint8_t *)(uintptr_t)dst_fb;
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    uint16_t sx_y[640];
    uint16_t sx_c[320];
    uint32_t step_x = (src_w << 16) / (uint32_t)dw;
    uint32_t acc = 0U;
    for (int x = 0; x < dw; x++, acc += step_x) {
        uint32_t xi = acc >> 16;
        sx_y[x] = (uint16_t)((xi < src_w) ? xi : (src_w - 1U));
    }
    uint32_t cw = (src_w + 1U) >> 1;
    uint32_t ch = (src_h + 1U) >> 1;
    int dcw = dw >> 1, dch = dh >> 1, dcx = dx >> 1, dcy = dy >> 1;
    uint32_t step_cx = (cw << 16) / (uint32_t)dcw;
    acc = 0U;
    for (int x = 0; x < dcw; x++, acc += step_cx) {
        uint32_t xi = acc >> 16;
        sx_c[x] = (uint16_t)((xi < cw) ? xi : (cw - 1U));
    }

    uint32_t step_y = (src_h << 16) / (uint32_t)dh;
    acc = 0U;
    for (int y = 0; y < dh; y++, acc += step_y) {
        if ((y & 63) == 63 && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t sy = acc >> 16;
        if (sy >= src_h) sy = src_h - 1U;
        const uint8_t *srow = src_y + (size_t)sy * ystr;
        uint8_t *drow = dst_y + (size_t)(dy + y) * 640U + dx;
        for (int x = 0; x < dw; x++) drow[x] = srow[sx_y[x]];
    }

    uint32_t step_cy = (ch << 16) / (uint32_t)dch;
    acc = 0U;
    for (int y = 0; y < dch; y++, acc += step_cy) {
        uint32_t sy = acc >> 16;
        if (sy >= ch) sy = ch - 1U;
        const uint8_t *scb = src_cb + (size_t)sy * cstr;
        const uint8_t *scr = src_cr + (size_t)sy * cstr;
        uint8_t *dcb = dst_cb + (size_t)(dcy + y) * 320U + dcx;
        uint8_t *dcr = dst_cr + (size_t)(dcy + y) * 320U + dcx;
        for (int x = 0; x < dcw; x++) {
            uint16_t sx = sx_c[x];
            dcb[x] = scb[sx];
            dcr[x] = scr[sx];
        }
    }
}

/* Hardware-decode JPEG via Milbeaut M-4 0x40030000 to raw decoded planes (or directly into
 * dst_fb_if_640 when 640x480). Caller can downsample straight to 640x480 or any thumb rect! */
static int prime_hw_jpeg_decode_raw(const uint8_t *jpg, uint32_t jpg_len,
                                    uint32_t dst_fb_if_640, k10d_exif_info_t *info_out,
                                    uint32_t *out_y, uint32_t *out_cb, uint32_t *out_cr,
                                    uint16_t *out_w, uint16_t *out_h,
                                    uint16_t *out_ystr, uint16_t *out_cstr, int *out_direct640) {
    if (!k10d_prime_ensure_buffers()) return 0;
    if (!jpg || jpg_len < 4U || jpg_len > K10D_PLAY_MAX_BYTES) return 0;
    if (jpg[0] != 0xffU || jpg[1] != 0xd8U) return 0;

    uint8_t *sdram_jpg = (uint8_t *)(uintptr_t)K10D_PLAY_JPG_BUF;
    if (jpg != sdram_jpg) {
        memmove(sdram_jpg, jpg, jpg_len);
    }

    k10d_exif_info_t info;
    k10d_exif_parse(sdram_jpg, jpg_len, &info);
    if (info.sof_marker != 0U && info.sof_marker != 0xc0U && info.sof_marker != 0xc1U) {
        if (info_out) *info_out = info;
        return 0;
    }
    uint16_t dec_w = info.width;
    uint16_t dec_h = info.height;
    if (dec_w > 4096U && info.thumb_off > 0U && info.thumb_len > 64U &&
        info.thumb_off + info.thumb_len <= jpg_len) {
        k10d_exif_info_t full_info = info;
        int ok_th = prime_hw_jpeg_decode_raw(sdram_jpg + info.thumb_off, info.thumb_len,
                                             dst_fb_if_640, NULL,
                                             out_y, out_cb, out_cr, out_w, out_h,
                                             out_ystr, out_cstr, out_direct640);
        if (info_out) *info_out = full_info;
        return ok_th;
    }
    if (dec_w < 16U || dec_h < 16U || dec_w > 4096U || dec_h > 3072U) {
        if (info_out) *info_out = info;
        return 0;
    }

    uint16_t ystr = (uint16_t)((dec_w + 15U) & ~15U);
    uint16_t cstr = (uint16_t)((((dec_w + 1U) >> 1) + 15U) & ~15U);
    if ((uint32_t)ystr * (uint32_t)dec_h > (10U * 1024U * 1024U)) {
        if (info_out) *info_out = info;
        return 0;
    }
    int direct_640 = (dst_fb_if_640 != 0U && dec_w == 640U && dec_h == 480U);
    if (!direct_640) g_cap_ycbcr_valid = 0U;
    uint32_t dec_y  = direct_640 ? dst_fb_if_640 : K10D_CAP_Y_BUF;
    uint32_t dec_cb = direct_640 ? (dst_fb_if_640 + K10D_FB_CB_OFF) : K10D_CAP_CB_BUF;
    uint32_t dec_cr = direct_640 ? (dst_fb_if_640 + K10D_FB_CR_OFF) : K10D_CAP_CR_BUF;
    if (direct_640) { ystr = 640U; cstr = 320U; }

    uint16_t lim_blocks = (uint16_t)(((jpg_len + 511U) >> 9) + 1U);
    if (lim_blocks == 0U) lim_blocks = 1U;

    uint8_t saved_icr = mmio_rd8(K10D_ICR_JPEG);
    mmio_wr8(K10D_ICR_JPEG, 0x1fU);

    uint8_t sub = info.subsampling & 0x07U;
    mmio_wr16(0x40030f00U, 0x0001U);
    mmio_wr16(0x40030f20U, 0x0001U);
    mmio_wr16(0x40030f00U, (sub == 1U) ? 0x00c1U : 0x0101U);
    mmio_wr8(0x4003000fU, 0x00U);
    mmio_wr16(0x40030402U, 0x00ffU);
    mmio_wr16(0x40030ff4U, 0x4000U);
    mmio_wr16(0x40030ff6U, 0xe000U);
    mmio_wr8(0x4003000eU, 0x00U);
    mmio_wr16(0x40030f02U, ystr);
    mmio_wr16(0x40030f08U, cstr);
    mmio_wr16(0x40030f04U, dec_w);
    mmio_wr16(0x40030f06U, dec_h);
    mmio_wr32(0x40030f10U, dec_y  & 0x3ffffff0U);
    mmio_wr32(0x40030f14U, dec_cb & 0x3ffffff0U);
    mmio_wr32(0x40030f18U, dec_cr & 0x3ffffff0U);
    mmio_wr32(0x40030f28U, K10D_PLAY_JPG_BUF & 0x3ffffff0U);
    mmio_wr16(0x40030f24U, lim_blocks & 0x7fffU);
    prime_jpeg_if_prepare(0);
    mmio_wr16(0x40030402U, 0x80bcU);
    mmio_wr8(0x40030001U, 0x80U);
    mmio_wr8(0x40030000U, (uint8_t)(0x08U | sub));
    mmio_wr8(0x40030001U, 0x04U);
    mmio_wr8(0x40030000U, (uint8_t)(0x88U | sub));
    mmio_wr8(0x40030012U, 0x02U);
    mmio_wr8(0x4003000eU, 0xe0U);
    k10d_sdram_dma_barrier();
    mmio_wr16(0x40030f00U, (mmio_rd16(0x40030f00U) & 0x03fdU) | 0x4000U);
    mmio_wr16(0x40030f20U, (mmio_rd16(0x40030f20U) & 0x000fU) | 0x4000U);
    mmio_wr8(0x40030001U, 0x01U);

    uint8_t st = wait_u8_mask_val(0x4003000fU, (uint8_t)(0x40U | 0x80U | 0x20U | 0x04U), 1500U);
    k10d_sdram_dma_barrier();
    uint16_t st402 = mmio_rd16(0x40030402U);
    int ok = (((st & (0x40U | 0x80U)) != 0U) || ((st402 & 0x0080U) != 0U)) &&
             ((st & (0x20U | 0x04U)) == 0U);
    mmio_wr8(0x4003000fU, 0x00U);
    mmio_wr16(0x40030402U, 0x00ffU);
    mmio_wr16(0x40030ff4U, 0x0000U);
    mmio_wr16(0x40030ff6U, 0xe000U);
    mmio_wr8(0x4003000eU, 0x00U);
    prime_jpeg_teardown();
    mmio_wr8(K10D_ICR_JPEG, saved_icr);
    if (!ok) return 0;

    if (out_y) *out_y = dec_y;
    if (out_cb) *out_cb = dec_cb;
    if (out_cr) *out_cr = dec_cr;
    if (out_w) *out_w = dec_w;
    if (out_h) *out_h = dec_h;
    if (out_ystr) *out_ystr = ystr;
    if (out_cstr) *out_cstr = cstr;
    if (out_direct640) *out_direct640 = direct_640;
    if (info_out) *info_out = info;
    return 1;
}

static int prime_hw_jpeg_decode_to_fb(const uint8_t *jpg, uint32_t jpg_len,
                                      uint32_t dst_fb, k10d_exif_info_t *info_out) {
    uint32_t dy = 0U, dcb = 0U, dcr = 0U;
    uint16_t dw = 0U, dh = 0U, ystr = 0U, cstr = 0U;
    int direct_640 = 0;
    if (!prime_hw_jpeg_decode_raw(jpg, jpg_len, dst_fb, info_out,
                                  &dy, &dcb, &dcr, &dw, &dh, &ystr, &cstr, &direct_640)) {
        return 0;
    }
    if (!direct_640) {
        downsample_420_to_640x480((const uint8_t *)(uintptr_t)dy,
                                  (const uint8_t *)(uintptr_t)dcb,
                                  (const uint8_t *)(uintptr_t)dcr,
                                  dw, dh, ystr, cstr, dst_fb);
    }
    return 1;
}

/* Blit 640x480 YCbCr420 from K10D_PLAY_ORIG_BUF into a rectangle (dx,dy,dw,dh) on Layer A */
static void layer_a_blit_from_orig_rect(int dx, int dy, int dw, int dh) {
    dx &= ~1; dy &= ~1; dw &= ~1; dh &= ~1;
    if (dx < 0) dx = 0;
    if (dy < 0) dy = 0;
    if (dw < 4 || dh < 4) return;
    if (dx + dw > 640) dw = (640 - dx) & ~1;
    if (dy + dh > 480) dh = (480 - dy) & ~1;

    const uint8_t *src_y  = (const uint8_t *)(uintptr_t)K10D_PLAY_ORIG_BUF;
    const uint8_t *src_cb = src_y + K10D_FB_CB_OFF;
    const uint8_t *src_cr = src_y + K10D_FB_CR_OFF;
    uint8_t *dst_y  = (uint8_t *)(uintptr_t)K10D_LAYER_A_BASE;
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    uint16_t sx_y[640];
    uint16_t sx_c[320];
    uint32_t step_x = (640U << 16) / (uint32_t)dw;
    uint32_t acc = 0U;
    for (int x = 0; x < dw; x++, acc += step_x) sx_y[x] = (uint16_t)(acc >> 16);
    int cw = dw >> 1, ch = dh >> 1, cx = dx >> 1, cy = dy >> 1;
    uint32_t step_cx = (320U << 16) / (uint32_t)cw;
    acc = 0U;
    for (int x = 0; x < cw; x++, acc += step_cx) sx_c[x] = (uint16_t)(acc >> 16);

    uint32_t step_y = (480U << 16) / (uint32_t)dh;
    acc = 0U;
    for (int y = 0; y < dh; y++, acc += step_y) {
        if ((y & 127) == 127 && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        const uint8_t *srow = src_y + (size_t)(acc >> 16) * 640U;
        uint8_t *drow = dst_y + (size_t)(dy + y) * 640U + dx;
        if (dw == 640 && dx == 0) {
            memcpy(drow, srow, 640U);
        } else {
            for (int x = 0; x < dw; x++) drow[x] = srow[sx_y[x]];
        }
    }
    uint32_t step_cy = (240U << 16) / (uint32_t)ch;
    acc = 0U;
    for (int y = 0; y < ch; y++, acc += step_cy) {
        size_t sy = (size_t)(acc >> 16) * 320U;
        const uint8_t *scb = src_cb + sy;
        const uint8_t *scr = src_cr + sy;
        uint8_t *dcb = dst_cb + (size_t)(cy + y) * 320U + cx;
        uint8_t *dcr = dst_cr + (size_t)(cy + y) * 320U + cx;
        if (cw == 320 && cx == 0) {
            memcpy(dcb, scb, 320U);
            memcpy(dcr, scr, 320U);
        } else {
            for (int x = 0; x < cw; x++) {
                uint16_t sx = sx_c[x];
                dcb[x] = scb[sx];
                dcr[x] = scr[sx];
            }
        }
    }
}

/* ---- Hardware JPEG Decode (0x40030000) -> Layer A (640x480 YCbCr 4:2:0) ----
 * Automatically letterboxes wide pixel-desqueezed anamorphic JPEGs (width/height > 1.7)
 * to preserve true cinema aspect ratio on the 4:3 rear LCD! */
int k10d_prime_decode_jpeg_to_layer_a(const uint8_t *jpg, uint32_t jpg_len,
                                      k10d_exif_info_t *info_out,
                                      uint8_t hist16_out[16]) {
    k10d_exif_info_t probe;
    k10d_exif_parse(jpg, jpg_len, &probe);
    int is_wide = (probe.width > 0U && probe.height > 0U &&
                   (uint32_t)probe.width * 10U > (uint32_t)probe.height * 17U);
    int is_narrow = (probe.width > 0U && probe.height > 0U &&
                     (uint32_t)probe.width * 10U < (uint32_t)probe.height * 12U);
    if (is_wide) {
        if (!prime_hw_jpeg_decode_to_fb(jpg, jpg_len, K10D_PLAY_ORIG_BUF, info_out)) return 0;
        int dh = (int)(((uint32_t)640U * probe.height + (probe.width >> 1)) / probe.width) & ~1;
        if (dh < 120) dh = 120;
        if (dh > 480) dh = 480;
        int y0 = ((480 - dh) >> 1) & ~1;
        k10d_layer_a_clear_dark();
        layer_a_blit_from_orig_rect(0, y0, 640, dh);
    } else if (is_narrow) {
        if (!prime_hw_jpeg_decode_to_fb(jpg, jpg_len, K10D_PLAY_ORIG_BUF, info_out)) return 0;
        int dw = (int)(((uint32_t)480U * probe.width + (probe.height >> 1)) / probe.height) & ~1;
        if (dw < 160) dw = 160;
        if (dw > 640) dw = 640;
        int x0 = ((640 - dw) >> 1) & ~1;
        k10d_layer_a_clear_dark();
        layer_a_blit_from_orig_rect(x0, 0, dw, 480);
    } else {
        if (!prime_hw_jpeg_decode_to_fb(jpg, jpg_len, K10D_LAYER_A_BASE, info_out)) return 0;
    }
    k10d_layer_a_snapshot_orig();
    if (hist16_out) k10d_layer_a_compute_luma_hist(hist16_out);
    return 1;
}

void k10d_layer_a_clear_dark(void) {
    uint8_t *base = (uint8_t *)(uintptr_t)K10D_LAYER_A_BASE;
    memset(base, 14, K10D_FB_CB_OFF);
    memset(base + K10D_FB_CB_OFF, 128, 0x25800U);
}

/* Slice #50: Direct planar 4:2:2 (K10D_CAP_Y/CB/CR) -> Layer A 640x480 4:2:0 blit (~15 ms). */
static void downsample_422_to_640x480(const uint8_t *src_y, const uint8_t *src_cb, const uint8_t *src_cr,
                                      uint32_t src_w, uint32_t src_h, uint32_t dst_fb) {
    uint8_t *dst_y  = (uint8_t *)(uintptr_t)dst_fb;
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;
    uint32_t cw = (src_w + 1U) >> 1;

    uint16_t sx_y[640];
    uint16_t sx_c[320];
    uint32_t step_x = (src_w << 16) / 640U;
    uint32_t acc = 0U;
    for (int x = 0; x < 640; x++, acc += step_x) {
        uint32_t xi = acc >> 16;
        sx_y[x] = (uint16_t)((xi < src_w) ? xi : (src_w - 1U));
    }
    uint32_t step_cx = (cw << 16) / 320U;
    acc = 0U;
    for (int x = 0; x < 320; x++, acc += step_cx) {
        uint32_t xi = acc >> 16;
        sx_c[x] = (uint16_t)((xi < cw) ? xi : (cw - 1U));
    }

    uint32_t step_y = (src_h << 16) / 480U;
    acc = 0U;
    for (int y = 0; y < 480; y++, acc += step_y) {
        if ((y & 63) == 63 && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t sy = acc >> 16;
        if (sy >= src_h) sy = src_h - 1U;
        const uint8_t *srow = src_y + (size_t)sy * src_w;
        uint8_t *drow = dst_y + (size_t)y * 640U;
        for (int x = 0; x < 640; x++) drow[x] = srow[sx_y[x]];
    }

    /* Planar 4:2:2 chroma has full vertical resolution (src_h rows), subsampled 2:1 into 240 rows. */
    uint32_t step_cy = (src_h << 16) / 240U;
    acc = 0U;
    for (int y = 0; y < 240; y++, acc += step_cy) {
        if ((y & 63) == 63 && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t sy = acc >> 16;
        if (sy >= src_h) sy = src_h - 1U;
        const uint8_t *scb = src_cb + (size_t)sy * cw;
        const uint8_t *scr = src_cr + (size_t)sy * cw;
        uint8_t *dcb = dst_cb + (size_t)y * 320U;
        uint8_t *dcr = dst_cr + (size_t)y * 320U;
        for (int x = 0; x < 320; x++) {
            uint16_t sx = sx_c[x];
            dcb[x] = scb[sx];
            dcr[x] = scr[sx];
        }
    }
}

int k10d_prime_has_cap_ycbcr(void) {
    return (g_cap_ycbcr_valid != 0U) ? 1 : 0;
}

/* Slice #53: Apply real-time Digital Preview assists (anamorphic de-squeeze matte,
 * 2x center MF loupe, red focus peaking, 90%+ highlight zebras, and 16-bin luma histogram)
 * directly onto a REAL captured photo stored in K10D_PLAY_ORIG_BUF -> Layer A! */
void k10d_layer_a_apply_preview_assist(int assist_mode, int desq_idx, int zoom2x, uint8_t hist16[16]) {
    if (!k10d_prime_ensure_buffers()) return;
    if (!g_layer_a_has_orig) k10d_layer_a_snapshot_orig();

    static const int32_t y_scale_q8[5] = { 256, 341, 384, 458, 512 };
    static const int32_t matte_top[5]  = {   0,  60,  80, 106, 120 };
    static const int32_t matte_bot[5]  = { 480, 420, 400, 374, 360 };
    if (desq_idx < 0) desq_idx = 0; else if (desq_idx > 4) desq_idx = 4;
    int32_t y_scale = y_scale_q8[desq_idx];
    int32_t m_top   = matte_top[desq_idx];
    int32_t m_bot   = matte_bot[desq_idx];

    const uint8_t *sy  = (const uint8_t *)(uintptr_t)K10D_PLAY_ORIG_BUF;
    const uint8_t *scb = sy + K10D_FB_CB_OFF;
    const uint8_t *scr = sy + K10D_FB_CR_OFF;
    uint8_t *dy  = (uint8_t *)(uintptr_t)K10D_LAYER_A_BASE;
    uint8_t *dcb = dy + K10D_FB_CB_OFF;
    uint8_t *dcr = dy + K10D_FB_CR_OFF;

    uint32_t bins[16];
    memset(bins, 0, sizeof(bins));
    uint8_t prev_row_y[320];
    memset(prev_row_y, 0, sizeof(prev_row_y));

    for (int32_t y = 0; y < 480; y += 2) {
        uint8_t *y0 = dy + (size_t)y * 640U;
        uint8_t *y1 = y0 + 640U;
        uint8_t *cb = dcb + (size_t)(y >> 1) * 320U;
        uint8_t *cr = dcr + (size_t)(y >> 1) * 320U;
        int in_matte = (y < m_top || y >= m_bot);
        uint8_t prev_yv = 0;

        int32_t src_y0 = in_matte ? 0 : (((y - m_top) * y_scale) >> 8);
        if (zoom2x) src_y0 = 240 + ((src_y0 - 240) >> 1);
        if (src_y0 < 0) src_y0 = 0; else if (src_y0 > 478) src_y0 = 478;
        int32_t src_y1 = (src_y0 + 1 < 480) ? (src_y0 + 1) : 479;
        const uint8_t *srow0 = sy  + (size_t)src_y0 * 640U;
        const uint8_t *srow1 = sy  + (size_t)src_y1 * 640U;
        const uint8_t *scbr  = scb + (size_t)(src_y0 >> 1) * 320U;
        const uint8_t *scrr  = scr + (size_t)(src_y0 >> 1) * 320U;

        for (int32_t x = 0; x < 640; x += 2) {
            int32_t hx = x >> 1;
            if (in_matte) {
                y0[x] = 12; y0[x + 1] = 12; y1[x] = 12; y1[x + 1] = 12;
                cb[hx] = 128; cr[hx] = 128;
                prev_yv = 12; prev_row_y[hx] = 12;
                continue;
            }
            int32_t sx0 = zoom2x ? (320 + ((x - 320) >> 1)) : x;
            if (sx0 < 0) sx0 = 0; else if (sx0 > 638) sx0 = 638;
            int32_t sx1 = zoom2x ? sx0 : (sx0 + 1);
            uint8_t y00 = srow0[sx0], y01 = srow0[sx1];
            uint8_t y10 = srow1[sx0], y11 = srow1[sx1];
            uint8_t yv  = y00;
            uint8_t cbv = scbr[sx0 >> 1];
            uint8_t crv = scrr[sx0 >> 1];
            bins[yv >> 4]++;

            if (assist_mode == 1 && x > 0 && y > m_top) {
                int32_t gx = (int32_t)yv - (int32_t)prev_yv;
                if (gx < 0) gx = -gx;
                int32_t gy = (int32_t)yv - (int32_t)prev_row_y[hx];
                if (gy < 0) gy = -gy;
                if (gx + gy > 26) {
                    y00 = y01 = y10 = y11 = 92;
                    cbv = 80; crv = 250;
                }
            } else if (assist_mode == 2 && yv >= 224) {
                uint8_t zv = (((x + y) & 8) == 0) ? 248 : 24;
                y00 = y01 = y10 = y11 = zv;
                cbv = 128; crv = 128;
            }
            prev_yv = yv;
            prev_row_y[hx] = yv;
            y0[x] = y00; y0[x + 1] = y01;
            y1[x] = y10; y1[x + 1] = y11;
            cb[hx] = cbv; cr[hx] = crv;
        }
    }
    if (hist16) k10d_layer_a_normalize_hist(bins, hist16);
}

int k10d_prime_blit_cap_ycbcr_to_layer_a(void) {
    if (!g_cap_ycbcr_valid || !k10d_prime_ensure_buffers()) return 0;
    uint32_t w = (g_b2y_active_w >= 640U && g_b2y_active_w <= 3872U) ? g_b2y_active_w : 3872U;
    uint32_t h = (g_b2y_active_h >= 240U && g_b2y_active_h <= 2592U) ? g_b2y_active_h : 2592U;
    const uint8_t *sy  = (const uint8_t *)(uintptr_t)K10D_CAP_Y_BUF;
    const uint8_t *scb = (const uint8_t *)(uintptr_t)K10D_CAP_CB_BUF;
    const uint8_t *scr = (const uint8_t *)(uintptr_t)K10D_CAP_CR_BUF;

    int is_wide   = (w * 10U > h * 17U);
    int is_narrow = (w * 10U < h * 12U);
    if (is_wide) {
        downsample_422_to_640x480(sy, scb, scr, w, h, K10D_PLAY_ORIG_BUF);
        int dh = (int)((640U * h + (w >> 1)) / w) & ~1;
        if (dh < 120) dh = 120;
        if (dh > 480) dh = 480;
        int y0 = ((480 - dh) >> 1) & ~1;
        k10d_layer_a_clear_dark();
        layer_a_blit_from_orig_rect(0, y0, 640, dh);
    } else if (is_narrow) {
        downsample_422_to_640x480(sy, scb, scr, w, h, K10D_PLAY_ORIG_BUF);
        int dw = (int)((480U * w + (h >> 1)) / h) & ~1;
        if (dw < 160) dw = 160;
        if (dw > 640) dw = 640;
        int x0 = ((640 - dw) >> 1) & ~1;
        k10d_layer_a_clear_dark();
        layer_a_blit_from_orig_rect(x0, 0, dw, 480);
    } else {
        downsample_422_to_640x480(sy, scb, scr, w, h, K10D_LAYER_A_BASE);
    }
    k10d_layer_a_snapshot_orig();
    return 1;
}

/* Hardware-decode a JPEG and directly 1-pass downsample into (dx,dy,dw,dh) on Layer A. */
int k10d_prime_decode_jpeg_to_thumb(const uint8_t *jpg, uint32_t jpg_len,
                                    int dx, int dy, int dw, int dh) {
    if (!k10d_prime_ensure_buffers()) return 0;
    dx &= ~1; dy &= ~1; dw &= ~1; dh &= ~1;
    if (dx < 0) dx = 0;
    if (dy < 0) dy = 0;
    if (dw < 4 || dh < 4) return 0;
    if (dx + dw > 640) dw = (640 - dx) & ~1;
    if (dy + dh > 480) dh = (480 - dy) & ~1;

    k10d_exif_info_t info;
    uint32_t src_y = 0U, src_cb = 0U, src_cr = 0U;
    uint16_t dec_w = 0U, dec_h = 0U, ystr = 0U, cstr = 0U;
    int direct_640 = 0;
    if (!prime_hw_jpeg_decode_raw(jpg, jpg_len, 0U, &info,
                                  &src_y, &src_cb, &src_cr, &dec_w, &dec_h,
                                  &ystr, &cstr, &direct_640)) {
        return 0;
    }

    /* Preserve wide cinema aspect ratio inside thumbnail tiles for desqueezed shots */
    if (info.width > 0U && info.height > 0U &&
        (uint32_t)info.width * 10U > (uint32_t)info.height * 17U) {
        int th = (int)(((uint32_t)dw * info.height + (info.width >> 1)) / info.width) & ~1;
        if (th >= 24 && th < dh) {
            dy += ((dh - th) >> 1) & ~1;
            dh = th;
        }
    }
    downsample_420_to_rect((const uint8_t *)(uintptr_t)src_y,
                           (const uint8_t *)(uintptr_t)src_cb,
                           (const uint8_t *)(uintptr_t)src_cr,
                           dec_w, dec_h, ystr, cstr, K10D_LAYER_A_BASE,
                           dx, dy, dw, dh);
    return 1;
}

/* Fast fixed-point BT.601 RGB24 -> YCbCr 4:2:0 direct thumbnail blitter for Stock K10D DNG
 * IFD0 160x120 uncompressed thumbnails (~3 ms on FR30 silicon, zero 16 MB RAW read!). */
int k10d_layer_a_draw_rgb24_thumb(const uint8_t *rgb, int sw, int sh,
                                  int dx, int dy, int dw, int dh) {
    if (!rgb || sw < 16 || sh < 16 || sw > 640 || sh > 480) return 0;
    dx &= ~1; dy &= ~1; dw &= ~1; dh &= ~1;
    if (dx < 0) dx = 0;
    if (dy < 0) dy = 0;
    if (dw < 4 || dh < 4) return 0;
    if (dx + dw > 640) dw = (640 - dx) & ~1;
    if (dy + dh > 480) dh = (480 - dy) & ~1;

    uint8_t *dst_y  = (uint8_t *)(uintptr_t)K10D_LAYER_A_BASE;
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    uint16_t sx_map[640];
    uint32_t step_x = ((uint32_t)sw << 16) / (uint32_t)dw;
    uint32_t acc = 0U;
    for (int x = 0; x < dw; x++, acc += step_x) {
        uint32_t xi = acc >> 16;
        if (xi >= (uint32_t)sw) xi = (uint32_t)(sw - 1);
        sx_map[x] = (uint16_t)(xi * 3U);
    }

    uint32_t step_y = ((uint32_t)sh << 16) / (uint32_t)dh;
    uint32_t row_stride = (uint32_t)sw * 3U;
    acc = 0U;
    for (int y = 0; y < dh; y++, acc += step_y) {
        uint32_t sy = acc >> 16;
        if (sy >= (uint32_t)sh) sy = (uint32_t)(sh - 1);
        const uint8_t *srow = rgb + (size_t)sy * row_stride;
        uint8_t *drow = dst_y + (size_t)(dy + y) * 640U + dx;
        if ((y & 1) == 0) {
            uint8_t *dcb = dst_cb + (size_t)((dy + y) >> 1) * 320U + (dx >> 1);
            uint8_t *dcr = dst_cr + (size_t)((dy + y) >> 1) * 320U + (dx >> 1);
            for (int x = 0; x < dw; x += 2) {
                const uint8_t *p0 = srow + sx_map[x];
                const uint8_t *p1 = srow + sx_map[x + 1];
                int32_t r0 = p0[0], g0 = p0[1], b0 = p0[2];
                int32_t r1 = p1[0], g1 = p1[1], b1 = p1[2];
                drow[x]     = (uint8_t)((77 * r0 + 150 * g0 + 29 * b0) >> 8);
                drow[x + 1] = (uint8_t)((77 * r1 + 150 * g1 + 29 * b1) >> 8);
                int32_t cb = ((-43 * r0 - 85 * g0 + 128 * b0) >> 8) + 128;
                int32_t cr = ((128 * r0 - 107 * g0 - 21 * b0) >> 8) + 128;
                dcb[x >> 1] = (uint8_t)(cb < 0 ? 0 : (cb > 255 ? 255 : cb));
                dcr[x >> 1] = (uint8_t)(cr < 0 ? 0 : (cr > 255 ? 255 : cr));
            }
        } else {
            for (int x = 0; x < dw; x++) {
                const uint8_t *p = srow + sx_map[x];
                drow[x] = (uint8_t)((77 * (int32_t)p[0] + 150 * (int32_t)p[1] + 29 * (int32_t)p[2]) >> 8);
            }
        }
    }
    return 1;
}

/* ---- 64-Slot (~3.1 MB Pool-1 SDRAM) LRU Gallery Thumbnail Cache ----
 * Caches up to 64 decoded YCbCr 4:2:0 tiles (16 full 4-up gallery pages!) keyed by
 * (FNV-1a 64-bit path hash, file_size, dw, dh). Zero writable .data in NOR ROM! */
#define K10D_TCACHE_SLOTS      64
#define K10D_TCACHE_SLOT_BYTES 50176U /* fits 274x118 (48,498 B) .. 280x118 (49,560 B) */

typedef struct {
    uint64_t hash;
    uint32_t file_size;
    uint32_t lru;
    uint16_t dw;
    uint16_t dh;
    uint8_t  valid;
    uint8_t  pad[3];
} k10d_tcache_meta_t;

static uint32_t           g_tcache_base;       /* .bss: Pool-1 SDRAM base (3.06 MB) */
static uint8_t            g_tcache_failed;     /* .bss: 1 if Pool-1 alloc failed */
static uint32_t           g_tcache_tick;       /* .bss: monotonic LRU counter */
static k10d_tcache_meta_t g_tcache_meta[K10D_TCACHE_SLOTS]; /* .bss: 1.5 KB */

static uint64_t tcache_hash_path(const char *s) {
    uint64_t h = 0xcbf29ce484222325ULL;
    if (!s) return 0ULL;
    while (*s) {
        uint8_t c = (uint8_t)*s++;
        if (c >= 'a' && c <= 'z') c = (uint8_t)(c - 32U);
        h ^= (uint64_t)c;
        h *= 0x100000001b3ULL;
    }
    return h;
}

static int tcache_ensure(void) {
    if (g_tcache_base != 0U) return 1;
    if (g_tcache_failed) return 0;
    void *hp = get_system_heap();
    if (!hp) { g_tcache_failed = 1U; return 0; }
    uint32_t want = (uint32_t)K10D_TCACHE_SLOTS * K10D_TCACHE_SLOT_BYTES + 256U;
    uint32_t blk = mempool_get_block(hp, (void *)(uintptr_t)want, 0);
    if (blk < 0x80100000U || blk > 0x8f000000U) { g_tcache_failed = 1U; return 0; }
    g_tcache_base = (blk + 255U) & ~255U;
    return 1;
}

int k10d_thumb_cache_blit(const char *path, uint32_t file_size, int dx, int dy, int dw, int dh) {
    if (!path || g_tcache_base == 0U) return 0;
    dx &= ~1; dy &= ~1; dw &= ~1; dh &= ~1;
    if (dx < 0 || dy < 0 || dw < 4 || dh < 4 || dx + dw > 640 || dy + dh > 480) return 0;
    uint32_t need = (uint32_t)dw * (uint32_t)dh + 2U * (uint32_t)(dw >> 1) * (uint32_t)(dh >> 1);
    if (need > K10D_TCACHE_SLOT_BYTES) return 0;

    uint64_t h = tcache_hash_path(path);
    int hit = -1;
    for (int i = 0; i < K10D_TCACHE_SLOTS; i++) {
        if (g_tcache_meta[i].valid &&
            g_tcache_meta[i].hash == h &&
            g_tcache_meta[i].dw == (uint16_t)dw &&
            g_tcache_meta[i].dh == (uint16_t)dh &&
            (file_size == 0U || g_tcache_meta[i].file_size == file_size)) {
            hit = i;
            break;
        }
    }
    if (hit < 0) return 0;
    g_tcache_meta[hit].lru = ++g_tcache_tick;

    const uint8_t *src = (const uint8_t *)(uintptr_t)(g_tcache_base + (uint32_t)hit * K10D_TCACHE_SLOT_BYTES);
    uint8_t *dst_y  = (uint8_t *)(uintptr_t)K10D_LAYER_A_BASE;
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;
    for (int y = 0; y < dh; y++) {
        memcpy(dst_y + (size_t)(dy + y) * 640U + dx, src, (size_t)dw);
        src += dw;
    }
    int cw = dw >> 1, ch = dh >> 1, cx = dx >> 1, cy = dy >> 1;
    for (int y = 0; y < ch; y++) {
        memcpy(dst_cb + (size_t)(cy + y) * 320U + cx, src, (size_t)cw);
        src += cw;
    }
    for (int y = 0; y < ch; y++) {
        memcpy(dst_cr + (size_t)(cy + y) * 320U + cx, src, (size_t)cw);
        src += cw;
    }
    return 1;
}

void k10d_thumb_cache_store(const char *path, uint32_t file_size, int dx, int dy, int dw, int dh) {
    if (!path || !tcache_ensure()) return;
    dx &= ~1; dy &= ~1; dw &= ~1; dh &= ~1;
    if (dx < 0 || dy < 0 || dw < 4 || dh < 4 || dx + dw > 640 || dy + dh > 480) return;
    uint32_t need = (uint32_t)dw * (uint32_t)dh + 2U * (uint32_t)(dw >> 1) * (uint32_t)(dh >> 1);
    if (need > K10D_TCACHE_SLOT_BYTES) return;

    uint64_t h = tcache_hash_path(path);
    int slot = -1;
    uint32_t best_lru = 0xffffffffU;
    for (int i = 0; i < K10D_TCACHE_SLOTS; i++) {
        if (g_tcache_meta[i].valid && g_tcache_meta[i].hash == h &&
            g_tcache_meta[i].dw == (uint16_t)dw && g_tcache_meta[i].dh == (uint16_t)dh) {
            slot = i;
            break;
        }
        if (!g_tcache_meta[i].valid) {
            slot = i;
            best_lru = 0U;
            break;
        }
        if (g_tcache_meta[i].lru < best_lru) {
            best_lru = g_tcache_meta[i].lru;
            slot = i;
        }
    }
    if (slot < 0) slot = 0;

    uint8_t *dst = (uint8_t *)(uintptr_t)(g_tcache_base + (uint32_t)slot * K10D_TCACHE_SLOT_BYTES);
    const uint8_t *src_y  = (const uint8_t *)(uintptr_t)K10D_LAYER_A_BASE;
    const uint8_t *src_cb = src_y + K10D_FB_CB_OFF;
    const uint8_t *src_cr = src_y + K10D_FB_CR_OFF;
    for (int y = 0; y < dh; y++) {
        memcpy(dst, src_y + (size_t)(dy + y) * 640U + dx, (size_t)dw);
        dst += dw;
    }
    int cw = dw >> 1, ch = dh >> 1, cx = dx >> 1, cy = dy >> 1;
    for (int y = 0; y < ch; y++) {
        memcpy(dst, src_cb + (size_t)(cy + y) * 320U + cx, (size_t)cw);
        dst += cw;
    }
    for (int y = 0; y < ch; y++) {
        memcpy(dst, src_cr + (size_t)(cy + y) * 320U + cx, (size_t)cw);
        dst += cw;
    }
    g_tcache_meta[slot].hash = h;
    g_tcache_meta[slot].file_size = file_size;
    g_tcache_meta[slot].dw = (uint16_t)dw;
    g_tcache_meta[slot].dh = (uint16_t)dh;
    g_tcache_meta[slot].lru = ++g_tcache_tick;
    g_tcache_meta[slot].valid = 1U;
}

void k10d_thumb_cache_invalidate(const char *path) {
    if (!path) {
        memset(g_tcache_meta, 0, sizeof(g_tcache_meta));
        return;
    }
    uint64_t h = tcache_hash_path(path);
    for (int i = 0; i < K10D_TCACHE_SLOTS; i++) {
        if (g_tcache_meta[i].valid && g_tcache_meta[i].hash == h) {
            g_tcache_meta[i].valid = 0U;
        }
    }
}

/* Slice #37: Save/restore Layer A around on-demand 12-bit RAW Filmic thumbnail rendering
 * so Compare 2-Up and 4-Up Gallery display live thumbnails for pure 12-bit DNG/PEF files. */
int k10d_layer_a_thumb_save(void) {
    if (!k10d_prime_ensure_buffers()) return 0;
    memcpy((void *)(uintptr_t)K10D_CAP_JPG_FINAL,
           (const void *)(uintptr_t)K10D_LAYER_A_BASE,
           K10D_LAYER_A_BYTES);
    return 1;
}

int k10d_layer_a_thumb_commit(int dx, int dy, int dw, int dh) {
    if (!k10d_prime_ensure_buffers()) return 0;
    memcpy((void *)(uintptr_t)K10D_PLAY_ORIG_BUF,
           (const void *)(uintptr_t)K10D_LAYER_A_BASE,
           K10D_LAYER_A_BYTES);
    memcpy((void *)(uintptr_t)K10D_LAYER_A_BASE,
           (const void *)(uintptr_t)K10D_CAP_JPG_FINAL,
           K10D_LAYER_A_BYTES);
    dx &= ~1; dy &= ~1; dw &= ~1; dh &= ~1;
    if (dx < 0) dx = 0;
    if (dy < 0) dy = 0;
    if (dw < 4 || dh < 4) return 0;
    if (dx + dw > 640) dw = (640 - dx) & ~1;
    if (dy + dh > 480) dh = (480 - dy) & ~1;
    layer_a_blit_from_orig_rect(dx, dy, dw, dh);
    return 1;
}

static const uint8_t *g_last_final_jpg_ptr;
static uint32_t       g_last_final_jpg_len;

const uint8_t *k10d_prime_get_last_final_jpeg(uint32_t *len_out) {
    if (len_out) *len_out = g_last_final_jpg_len;
    return (g_last_final_jpg_len > 0U && g_last_final_jpg_ptr != NULL && g_prime_arena_base != 0U)
        ? g_last_final_jpg_ptr : NULL;
}

/* ---- Stage 1: CCD 2-Field Deinterlace (0x400D0000) -> 3936x2624 12-bit packed RAW ---- */
static void prime_deint_write_common_regs(void) {
    mmio_wr16(0x400d0040U, 0x0000U);
    mmio_wr16(0x400d0042U, 0x0000U);
    mmio_wr16(0x400d0044U, 0x0000U);
    mmio_wr16(0x400d0046U, 0x0000U);
    mmio_wr16(0x400d0048U, 0x0100U);
    mmio_wr16(0x400d004aU, 0x0100U);
    mmio_wr16(0x400d004cU, 0x0100U);
    mmio_wr16(0x400d004eU, 0x0100U);
    mmio_wr16(0x400d0070U, 0x2526U);
    mmio_wr16(0x400d0072U, 0x250eU);
    mmio_wr16(0x400d0050U, 0xffffU);
    mmio_wr16(0x400d0052U, 0xf000U);
    mmio_wr16(0x400d0060U, 0xffffU);
    mmio_wr16(0x400d0062U, 0xffffU);
    mmio_wr16(0x400d0064U, 0xffffU);
    mmio_wr16(0x400d0066U, 0xfff0U);
    mmio_wr16(0x400d0068U, 0x0000U);
    mmio_wr16(0x400d006aU, 0x0000U);
    mmio_wr16(0x400d006cU, 0x0000U);
    mmio_wr16(0x400d006eU, 0x0000U);
    mmio_wr8(0x400d0074U, 0xfeU);
    mmio_wr8(0x400d0075U, 0xfeU);
    mmio_wr8(0x400d0076U, 0xfeU);
    mmio_wr8(0x400d0077U, 0xfeU);
    mmio_wr8(0x400d0078U, 0x01U);
    mmio_wr8(0x400d0079U, 0x01U);
    mmio_wr8(0x400d007aU, 0x01U);
    mmio_wr8(0x400d007bU, 0x01U);
}

static int k10d_prime_stage_deint_passes(int pass_mask, uint16_t ccd_lines,
                                         uint32_t *raw_addr_out,
                                         uint16_t *w_out, uint16_t *h_out,
                                         const char **err_out) {
    if (!k10d_prime_ensure_buffers()) {
        if (err_out) *err_out = "Pool 1 media buffer alloc failed";
        return 0;
    }
    uint8_t sv_deint = mmio_rd8(K10D_ICR_DEINT);
    mmio_wr8(K10D_ICR_DEINT, 0x1fU);

    const uint32_t is_fast    = (ccd_lines == 480U) ? 1U : 0U;
    const uint32_t raw_w      = is_fast ? 1920U : 3936U;
    const uint32_t half_w     = is_fast ? 960U  : 0x07a0U; /* 960 vs 1952 */
    const uint32_t plane_off  = is_fast ? (480U * 3936U) : 0x003a9e00U; /* 0x1cd400 @ 480L (poison-verified on Body #1!) */
    const uint32_t raw_h_half = 1312U;
    const uint32_t raw_stride = (raw_w * 3U) / 2U; /* 2880 or 5904 B/line */
    uint32_t ccd_va = k10d_shooting_get_ccd_buf();
    uint32_t ccd_phys = (ccd_va ? ccd_va : K10D_CAP_RAW_BUF) & 0x3ffffff0U;
    uint32_t scr_phys = K10D_DEINT_SCR_BUF & 0x3ffffff0U;

    /* Exact Stock 1.31 0x400D0000 2-pass sequence (scales linearly: 95ms @ 976L -> 22ms/pass @ 480L).
     * Poison-verified on live Body #1: when cls_1059d9d0 height = 480, PRIME packs all 4 DMA planes
     * tightly at stride plane_off = 480 * 3936 = 0x1cd400 (+0, +0x1cd400, +0x39a800, +0x567c00). */
    if (pass_mask & 1) {
        mmio_wr16(0x400d0000U, 0x0000U);
        mmio_wr16(0x400d0002U, 0x0003U);
        mmio_wr16(0x400d0010U, (uint16_t)raw_h_half);
        mmio_wr16(0x400d0012U, (uint16_t)half_w);
        mmio_wr32(0x400d0014U, ccd_phys);
        mmio_wr32(0x400d0018U, (ccd_phys + plane_off) & 0x3ffffff0U);
        mmio_wr16(0x400d0020U, (uint16_t)raw_w);
        mmio_wr32(0x400d0024U, K10D_CAP_RAW_BUF & 0x3ffffff0U);
        mmio_wr32(0x400d0028U, (K10D_CAP_RAW_BUF + raw_stride * 2U) & 0x3ffffff0U);
        mmio_wr32(0x400d002cU, scr_phys);
        prime_deint_write_common_regs();
        mmio_wr16(0x400d0006U, 0x8000U);
        mmio_wr16(0x400d0004U, 0x8000U);
        mmio_wr16(0x400d0002U, 0x0001U);
        if (!wait_u16_mask(0x400d0006U, 0x8000U, 800U)) {
            mmio_wr16(0x400d0006U, 0x8000U);
            mmio_wr16(0x400d0004U, 0x0000U);
            mmio_wr16(0x400d0002U, 0x0000U);
            mmio_wr8(K10D_ICR_DEINT, sv_deint);
            if (err_out) *err_out = "PRIME deint inactive (enable FRN_CAP_MODEL=1)";
            return 0;
        }
        mmio_wr16(0x400d0006U, 0x8000U);
        mmio_wr16(0x400d0004U, 0x0000U);
        mmio_wr16(0x400d0002U, 0x0000U);
    }

    /* Field 1 (odd rows) — used alone in Fast 480L MONO+PK (22 ms) for clean Gb Green! */
    if (pass_mask & 2) {
        mmio_wr16(0x400d0002U, 0x0600U);
        mmio_wr16(0x400d0010U, (uint16_t)raw_h_half);
        mmio_wr16(0x400d0012U, (uint16_t)half_w);
        mmio_wr32(0x400d0014U, (ccd_phys + plane_off * 3U) & 0x3ffffff0U);
        mmio_wr32(0x400d0018U, (ccd_phys + plane_off * 2U) & 0x3ffffff0U);
        mmio_wr16(0x400d0020U, (uint16_t)raw_w);
        mmio_wr32(0x400d0024U, (K10D_CAP_RAW_BUF + raw_stride) & 0x3ffffff0U);
        mmio_wr32(0x400d0028U, (K10D_CAP_RAW_BUF + raw_stride * 3U) & 0x3ffffff0U);
        mmio_wr32(0x400d002cU, scr_phys);
        prime_deint_write_common_regs();
        mmio_wr16(0x400d0006U, 0x8000U);
        mmio_wr16(0x400d0004U, 0x8000U);
        mmio_wr16(0x400d0002U, 0x0601U);
        if (!wait_u16_mask(0x400d0006U, 0x8000U, 800U)) {
            mmio_wr16(0x400d0006U, 0x8000U);
            mmio_wr16(0x400d0004U, 0x0000U);
            mmio_wr16(0x400d0002U, 0x0600U);
            mmio_wr8(K10D_ICR_DEINT, sv_deint);
            if (err_out) *err_out = "PRIME deint field 1 timeout";
            return 0;
        }
        mmio_wr16(0x400d0006U, 0x8000U);
        mmio_wr16(0x400d0004U, 0x0000U);
        mmio_wr16(0x400d0002U, 0x0600U);
    }
    mmio_wr8(K10D_ICR_DEINT, sv_deint);

    if (raw_addr_out) *raw_addr_out = K10D_CAP_RAW_BUF;
    if (w_out) *w_out = (uint16_t)raw_w;
    if (h_out) *h_out = (uint16_t)(raw_h_half * 2U);
    return 1;
}

int k10d_prime_stage_deint(uint32_t *raw_addr_out, uint16_t *w_out, uint16_t *h_out,
                           const char **err_out) {
    return k10d_prime_stage_deint_passes(3, 976U, raw_addr_out, w_out, h_out, err_out);
}

static uint8_t  g_b2y_hw_inited;
static uint16_t g_awb_r_override;
static uint16_t g_awb_b_override;

void k10d_prime_set_awb_gains(uint16_t r_gain, uint16_t b_gain) {
    g_awb_r_override = r_gain;
    g_awb_b_override = b_gain;
}

/* Populate stock-verified B2Y baseline registers & SRAM LUTs once on real silicon so
 * 0x40100000 never reads cold-boot zeroes (live CCM 0x40100402..412 is preserved). */
static void prime_b2y_init_hw_once(void) {
    if (g_b2y_hw_inited) return;
    g_b2y_hw_inited = 1U;

    /* Exact Stock 1.31 B2Y baseline (shooting_mode_ctrl.c:1102 + ae_spi_transfer.c:331):
     * 0x40128202=0x0001 (4:2:2 planar), 0x40128102=0x0000 (RGGB phase 0),
     * cfg[1]=4 -> 0x40128100 bits5:4=0x20, 0x40100002=0x0000 (12-bit packed BE RAW!).
     * Also initialize 0x40100200..21A defect/clip limits cleanly (camera_mode_ops_c.c:438). */
    mmio_wr16(0x40128202U, 0x0001U);
    mmio_wr16(0x40128102U, 0x0000U);
    mmio_wr16(0x40100002U, 0x0000U);
    /* Zero all 5 Stock black-level subtraction banks (0x40100100..0x40100126) */
    for (uint32_t a = 0x40100100U; a <= 0x40100126U; a += 2U) mmio_wr16(a, 0x0000U);
    mmio_wr16(0x40100200U, 0x0055U);
    mmio_wr16(0x40100202U, 0x0fffU);
    mmio_wr16(0x40100204U, 0x0fffU);
    mmio_wr16(0x40100206U, 0x0fffU);
    mmio_wr16(0x40100208U, 0x0fffU);
    mmio_wr16(0x4010020aU, 0x0000U);
    mmio_wr16(0x4010020cU, 0x0000U);
    mmio_wr16(0x4010020eU, 0x0000U);
    mmio_wr16(0x40100210U, 0x0000U);
    mmio_wr16(0x40100212U, 0x0000U);
    mmio_wr16(0x40100214U, 0x0fffU);
    mmio_wr16(0x40100216U, 0x0fffU);
    mmio_wr16(0x40100218U, 0x0fffU);
    mmio_wr16(0x4010021aU, 0x0fffU);
    mmio_wr16(0x40100300U, 0x0008U);
    mmio_wr16(0x40100302U, 0x0900U);
    mmio_wr16(0x40100304U, 0x43ffU);
    mmio_wr16(0x40100700U, 0x7000U);
    /* Slice #53 real-silicon verified: disable synthetic 0x40103000/4000/5000 edge-coring
     * LUTs (0x40100800=0x0000) which otherwise injected heavy HF noise (7.8MB -> clean 1.67MB). */
    mmio_wr16(0x40100800U, 0x0000U);
    mmio_wr16(0x40100802U, 0x0580U);
    mmio_wr16(0x40100804U, 0x0330U);
    mmio_wr16(0x40100806U, 0x0000U);
    mmio_wr16(0x40100808U, 0x0370U);
    mmio_wr16(0x4010080aU, 0x0000U);
    mmio_wr16(0x4010080cU, 0x0000U);
    mmio_wr16(0x4010080eU, 0x0110U);
    mmio_wr16(0x40100900U, 0x001cU);
    mmio_wr16(0x40100902U, 0x0014U);
    mmio_wr16(0x40100904U, 0x0008U);
    mmio_wr16(0x40100906U, 0x000fU);
    mmio_wr16(0x40100908U, 0x0006U);
    mmio_wr16(0x4010090aU, 0x0002U);
    mmio_wr16(0x40100a00U, 0x8800U);
    mmio_wr16(0x40100a02U, 0x0fffU);
    mmio_wr16(0x40100a04U, 0x0fffU);
    mmio_wr16(0x40100a06U, 0x0fffU);
    /* Slice #53 real-silicon verified: 0x40100b00=0x8000 enables 0x40100b02 BT.601 RGB->YCbCr!
     * (0x0000 bypasses it and dumps raw G/B^0x80/R^0x80 into Y/Cb/Cr planes.) */
    mmio_wr16(0x40100b00U, 0x8000U);
    /* Stock display_channel_manager.c:3348 reset_six_config_slots:
     * 0x40100c00 = 0x0800 (bit 11 = 1 converts signed Cb/Cr to unsigned offset-128). */
    mmio_wr16(0x40100c00U, 0x0800U);
    mmio_wr16(0x40100c02U, 0x8080U);
    mmio_wr16(0x40100c04U, 0x0000U);
    mmio_wr16(0x40100c06U, 0x0000U);
    mmio_wr16(0x40100d00U, 0x0011U);
    for (uint32_t a = 0x40100d02U; a <= 0x40100d20U; a += 2U) mmio_wr16(a, 0x0000U);

    /* Enable B2Y 3x3 CCM (0x40100400 bit 8 = 0x0100, verified from stock FRN_CAP_LOG)
     * and seed true Stock K10D Natural sat-0 CCM (ROM 0x105FB546: 393,-121,-16 / -28,354,-70 / -3,-65,324)
     * if no Film Recipe CCM has been loaded yet. (Old 0x105FB402 was Stock sat -3 minimum saturation!) */
    mmio_wr16(0x40100400U, 0x0100U);
    if (mmio_rd16(0x40100402U) == 0U && mmio_rd16(0x4010040aU) == 0U) {
        static const uint16_t k_stock_ccm[9] = {
            0x0189U, 0x0f87U, 0x0ff0U,
            0x0fe4U, 0x0162U, 0x0fbaU,
            0x0ffdU, 0x0fbfU, 0x0144U
        };
        for (uint32_t i = 0U; i < 9U; i++) {
            mmio_wr16(0x40100402U + i * 2U, k_stock_ccm[i]);
        }
    }

    /* BT.601 RGB -> YCbCr matrices at 0x40100500 & 0x40100b02 */
    static const uint16_t k_yc[9] = {
        0x004dU, 0x0096U, 0x001dU, 0x01d5U, 0x01abU, 0x0080U, 0x0080U, 0x0195U, 0x01ebU
    };
    for (uint32_t i = 0U; i < 9U; i++) {
        mmio_wr16(0x40100500U + i * 2U, k_yc[i]);
        mmio_wr16(0x40100b02U + i * 2U, k_yc[i]);
    }
    for (uint32_t a = 0x40100520U; a <= 0x4010053eU; a += 2U) mmio_wr16(a, 0x0000U);
    for (uint32_t a = 0x40100540U; a <= 0x4010054cU; a += 4U) mmio_wr32(a, 0x00000000U);

    /* 12 identity color-sector banks (0x40100560..0x401006dc, stride 0x20) */
    for (uint32_t b = 0U; b < 12U; b++) {
        uint32_t base = 0x40100560U + b * 0x20U;
        for (uint32_t o = 0U; o < 0x1eU; o += 2U) mmio_wr16(base + o, 0x0000U);
        mmio_wr16(base + 0x00U, 0x0400U);
        mmio_wr16(base + 0x08U, 0x0400U);
        mmio_wr16(base + 0x10U, 0x0400U);
    }

    /* Initialize ALL 6 B2Y SRAM LUT regions (prime_b2y_lut_driver.c:898..950, 1881) so no
     * cold-boot SRAM garbage can ever corrupt edges, tone, or color on real silicon:
     *   - 0x40103000..3ffe (2048 x u16) & 0x40104000..4ffe (2048 x u16): edge/NR curves
     *   - 0x40105000..5ffe (2048 x u16): neutral unity curve (0x0100)
     *   - 0x40106000..60ff (256 x u8):   identity 0..255
     *   - 0x4010b000..bfff (4096 x u8):  Stock 0x1060d03c flat 0x80 neutral chroma table
     *   - 0x4010c000..cfff (4096 x u8):  12-bit -> 8-bit sRGB gamma curve */
    for (uint32_t i = 0U; i < 1024U; i++) {
        uint16_t v = (uint16_t)(0x0030U + ((0x00cfU * (1024U - i)) / (1024U + i * 2U)));
        mmio_wr16(0x40103000U + i * 2U, v);
        mmio_wr16(0x40103800U + i * 2U, v);
        mmio_wr16(0x40104000U + i * 2U, v);
        mmio_wr16(0x40104800U + i * 2U, v);
        mmio_wr16(0x40105000U + i * 2U, 0x0100U);
        mmio_wr16(0x40105800U + i * 2U, 0x0100U);
    }
    for (uint32_t i = 0U; i < 256U; i++) {
        mmio_wr8(0x40106000U + i, (uint8_t)i);
    }
    /* Seed 0x4010B000 = 0x80 (1.0x unity linear gain) and 0x4010C000 directly from Stock 1.31 ROM
     * Natural-0 4096-byte tone/gamma curve (0x1061205A: pivots 512->118, +0.35 EV brighter midtones
     * & Pentax filmic highlight rolloff vs flat sRGB!). */
    const volatile uint8_t *stock_nat0_gamma = (const volatile uint8_t *)(uintptr_t)0x1061205aU;
    for (uint32_t i = 0U; i < 4096U; i++) {
        mmio_wr8(0x4010b000U + i, 0x80U);
        mmio_wr8(0x4010c000U + i, stock_nat0_gamma[i]);
    }
}

void k10d_prime_get_wb_gains(uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                             int32_t *out_r, int32_t *out_g, int32_t *out_b) {
    static const uint16_t wb_table[8][2] = {
        { 0x01b8U, 0x018cU }, /* 0: AWB (ICX493AQA Daylight baseline) */
        { 0x01b8U, 0x018cU }, /* 1: Daylight */
        { 0x01e0U, 0x0160U }, /* 2: Shade */
        { 0x01ccU, 0x0174U }, /* 3: Cloudy */
        { 0x0138U, 0x0210U }, /* 4: Tungsten */
        { 0x0190U, 0x01b8U }, /* 5: Fluorescent */
        { 0x01c4U, 0x0180U }, /* 6: Flash */
        { 0x01b8U, 0x018cU }, /* 7: Manual K */
    };
    uint8_t wbi = (wb_mode < 8U) ? wb_mode : 0U;
    int32_t base_r = (wbi == 0U && g_awb_r_override >= 0x80U) ? (int32_t)g_awb_r_override : (int32_t)wb_table[wbi][0];
    int32_t base_b = (wbi == 0U && g_awb_b_override >= 0x80U) ? (int32_t)g_awb_b_override : (int32_t)wb_table[wbi][1];
    int32_t wb_r = base_r + (int32_t)wb_ba * 6 - (int32_t)wb_gm * 4;
    int32_t wb_b = base_b - (int32_t)wb_ba * 6 - (int32_t)wb_gm * 4;
    int32_t wb_g = 0x0100 + (int32_t)wb_gm * 4;
    if (wb_r < 0x80) wb_r = 0x80; else if (wb_r > 0x380) wb_r = 0x380;
    if (wb_b < 0x80) wb_b = 0x80; else if (wb_b > 0x380) wb_b = 0x380;
    if (wb_g < 0x80) wb_g = 0x80; else if (wb_g > 0x200) wb_g = 0x200;
    if (out_r) *out_r = wb_r;
    if (out_g) *out_g = wb_g;
    if (out_b) *out_b = wb_b;
}

void k10d_prime_ensure_b2y_hw_inited(void) {
    prime_b2y_init_hw_once();
}

/* ---- Stage 2: B2Y Bayer -> Planar YCbCr 4:2:2 Develop (0x40100000 / 0x40128000) ---- */
int k10d_prime_stage_b2y_ex(uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                            const k10d_prime_b2y_opts_t *opts,
                            uint16_t *w_out, uint16_t *h_out, const char **err_out) {
    if (!k10d_prime_ensure_buffers()) {
        if (err_out) *err_out = "Pool 1 media buffer alloc failed";
        return 0;
    }
    if (!opts || !opts->skip_init) {
        prime_b2y_init_hw_once();
    }
    uint8_t sv_b2y = mmio_rd8(K10D_ICR_B2Y);
    mmio_wr8(K10D_ICR_B2Y, 0x1fU);

    static const uint16_t wb_table[8][2] = {
        { 0x01b8U, 0x018cU }, /* 0: AWB (ICX493AQA Daylight baseline) */
        { 0x01b8U, 0x018cU }, /* 1: Daylight */
        { 0x01e0U, 0x0160U }, /* 2: Shade */
        { 0x01ccU, 0x0174U }, /* 3: Cloudy */
        { 0x0138U, 0x0210U }, /* 4: Tungsten */
        { 0x0190U, 0x01b8U }, /* 5: Fluorescent */
        { 0x01c4U, 0x0180U }, /* 6: Flash */
        { 0x01b8U, 0x018cU }, /* 7: Manual K */
    };
    uint8_t wbi = (wb_mode < 8U) ? wb_mode : 0U;
    int32_t base_r = (wbi == 0U && g_awb_r_override >= 0x80U) ? (int32_t)g_awb_r_override : (int32_t)wb_table[wbi][0];
    int32_t base_b = (wbi == 0U && g_awb_b_override >= 0x80U) ? (int32_t)g_awb_b_override : (int32_t)wb_table[wbi][1];
    int32_t wb_r = base_r + (int32_t)wb_ba * 6 - (int32_t)wb_gm * 4;
    int32_t wb_b = base_b - (int32_t)wb_ba * 6 - (int32_t)wb_gm * 4;
    int32_t wb_g = 0x0100 + (int32_t)wb_gm * 4;
    if (wb_r < 0x80) wb_r = 0x80; else if (wb_r > 0x380) wb_r = 0x380;
    if (wb_b < 0x80) wb_b = 0x80; else if (wb_b > 0x380) wb_b = 0x380;
    if (wb_g < 0x80) wb_g = 0x80; else if (wb_g > 0x200) wb_g = 0x200;

    if (!opts || !opts->skip_init) {
        mmio_wr16(0x40100140U, (uint16_t)wb_r);
        mmio_wr16(0x40100142U, (uint16_t)wb_b);
        mmio_wr16(0x40100144U, (uint16_t)wb_g);
        mmio_wr16(0x40100146U, (uint16_t)wb_g);
        /* Always ensure B2Y 3x3 CCM enable bit 8 (0x0100) is active before firing B2Y
         * (stock prime_set_ccm helper writes 0x0001 which clears bit 8 on real silicon!).
         * NOTE: Do NOT zero 0x40100100..0106 when raw_va != 0! Slice #68+ programs exact
         * per-channel neutral/sky-calibrated OB offsets into Bank 0 before calling prime_b2y! */
        mmio_wr16(0x40100400U, 0x0100U);
    }

    const uint16_t b2y_w = 3872U;
    const uint16_t b2y_h = 2592U;
    const uint16_t raw_stride = (3936U * 3U) / 2U;

    /* Exact Stock 1.31 Milbeaut M-4 B2Y 4-strip vertical tile geometry
     * (ae_spi_transfer.c:292-329 prime_sensor_readout_ctrl_start_readout):
     * Real silicon has a 1024 px internal line buffer; 3872 px runs as 4 automatic
     * strips: 0x4012810c=0x3340 (3 full strips + 13x64px), 0x40128212=0x6400 (1024px x 3),
     * 0x40128214=0x0320 (800px final strip). Without these, hardware stops at x=1024! */
    uint32_t strips = (uint32_t)b2y_w >> 10;
    uint32_t blocks = (((uint32_t)b2y_w - strips * 1024U) + 63U) >> 6;
    uint32_t in_strips = strips;
    if (blocks == 0U && in_strips > 0U) in_strips--;
    uint32_t strip_w = 1024U;
    while (strip_w > 128U && (uint32_t)b2y_w <= strip_w * in_strips) {
        strip_w -= 128U;
    }
    uint32_t out_strips = in_strips;
    uint32_t last_w = (uint32_t)b2y_w - strip_w * out_strips;
    if (last_w == 0U) {
        if (out_strips > 0U) out_strips--;
        last_w = strip_w;
    }

    /* Exact Stock 1.31 Sensor FE + B2Y LUT control & DMA setup:
     *   shooting_mode_ctrl.c:1102 (cls_1059d9d0.field_0x14=2 -> 8 -> cfg[1]=4, w=stride*2/3=3936):
     *     cfg[1]=4 -> 0x40128100=0x0020->0x4020, 0x40100002=0x0000 (12-bit packed BE RAW!).
     *     (cfg[1]=0 -> 0x4000/0x0300 was proven 8-bit 1B/px via period-3 FFT on Slice #50!)
     *   Optional opts allow live USB register sweeps without reflashing NOR. */
    uint16_t fe_mode  = (opts && opts->fe_8100  >= 0) ? (uint16_t)(opts->fe_8100  & 0x0030) : 0x0020U;
    uint16_t fe_phase = (opts && opts->fe_8102  >= 0) ? (uint16_t)(opts->fe_8102  & 0xc030) : 0x0000U;
    uint16_t lut_mode = (opts && opts->lut_0002 >= 0) ? (uint16_t)(opts->lut_0002 & 0xffff) : 0x0000U;
    uint16_t fe_bord  = (opts && opts->fe_8108  >= 0) ? (uint16_t)(opts->fe_8108  & 0x07ff) : 0x0007U;
    uint16_t b2y_b00  = (opts && opts->b2y_b00  >= 0) ? (uint16_t)(opts->b2y_b00  & 0x8000) : 0x8000U;
    if (opts && opts->b2y_c00 >= 0) {
        mmio_wr16(0x40100c00U, (uint16_t)(opts->b2y_c00 & 0xffff));
    }

    mmio_wr16(0x40128002U, 0x0300U);
    mmio_wr16(0x40128004U, 0x0300U);
    mmio_wr16(0x40128202U, 0x0001U);
    mmio_wr16(0x4012810cU, (uint16_t)((in_strips << 12) | ((blocks & 0x3fU) << 6)));
    mmio_wr16(0x4012810eU, 0x0010U);
    mmio_wr16(0x40128110U, (uint16_t)(16U + b2y_h));
    mmio_wr16(0x40128212U, (uint16_t)((strip_w & 0x0780U) | ((out_strips & 0x7U) << 13)));
    mmio_wr16(0x40128214U, (uint16_t)(last_w & 0x07e0U));
    mmio_wr16(0x40128102U, fe_phase);
    mmio_wr16(0x40128100U, fe_mode);
    mmio_wr16(0x40100002U, lut_mode);
    mmio_wr16(0x40128302U, 0x0000U);
    uint32_t src_raw_va = (opts && opts->raw_va >= 0x80100000U) ? opts->raw_va : K10D_CAP_RAW_BUF;
    mmio_wr32(0x40128104U, src_raw_va & 0x3fffffffU);
    mmio_wr16(0x40128108U, fe_bord);
    mmio_wr16(0x4012810aU, raw_stride & 0x7ff0U);
    mmio_wr32(0x40128204U, K10D_CAP_Y_BUF & 0x3ffffff0U);
    mmio_wr32(0x40128208U, K10D_CAP_CB_BUF & 0x3ffffff0U);
    mmio_wr32(0x4012820cU, K10D_CAP_CR_BUF & 0x3ffffff0U);
    mmio_wr16(0x40128210U, b2y_w & 0x3fe0U);
    /* Slice #53 real-silicon verified: 0x40100b00=0x8000 enables 0x40100b02 RGB->YCbCr! */
    mmio_wr16(0x40100b00U, b2y_b00);
    mmio_wr16(0x40100e00U, 0x8122U);
    mmio_wr16(0x40100d00U, 0x0011U);
    k10d_sdram_dma_barrier();
    mmio_wr16(0x40128200U, 0x4000U);
    mmio_wr16(0x40100000U, 0x0040U);
    mmio_wr16(0x40128100U, (uint16_t)(0x4000U | fe_mode));

    int ok = wait_u16_mask(0x40128004U, 0x0100U, 2000U);
    k10d_sdram_dma_barrier();
    mmio_wr16(0x40128004U, 0x0300U);
    mmio_wr16(0x40128200U, 0x0000U);
    mmio_wr16(0x40128100U, fe_mode);
    mmio_wr16(0x40100000U, 0x0000U);
    mmio_wr8(K10D_ICR_B2Y, sv_b2y);
    /* Slice #72: Always restore non-destructively healed hot pixels back to 12-bit RAW immediately after B2Y! */
    k10d_lab_hot_pixel_restore_raw12();
    if (!ok) {
        if (err_out) *err_out = "PRIME B2Y develop timeout";
        return 0;
    }
    g_b2y_active_w = b2y_w;
    g_b2y_active_h = b2y_h;
    g_cap_ycbcr_valid = 1U;
    if (w_out) *w_out = b2y_w;
    if (h_out) *h_out = b2y_h;
    return 1;
}

int k10d_prime_stage_b2y(uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                         uint16_t *w_out, uint16_t *h_out, const char **err_out) {
    return k10d_prime_stage_b2y_ex(wb_mode, wb_ba, wb_gm, NULL, w_out, h_out, err_out);
}

/* Slice #62: Single-strip 640x480 Real Milbeaut M-4 Hardware B2Y Preview straight to Layer A!
 * Streams 672x496 packed-12-bit BE RGGB mini-RAW (stride 1008 B = 63*16, 16px H / 8px V Bayer guard)
 * through ONE 1024-px B2Y line buffer (in_strips=0, blocks=10, last_w=640):
 *   - Y  (640x480 = 307,200 B) lands ZERO-COPY directly in Layer A Y (0x8FA7AC00)!
 *   - Cb/Cr (320x480 4:2:2) land in idle staging (JPG_RAW) and fold 2:1 vertically -> Layer A 4:2:0 (<0.5ms)!
 * Identical 4:2:2 register contract on BOTH physical K10D silicon AND Ferro strict qemu-frn! */
int k10d_prime_stage_b2y_mini_to_fb(const uint8_t *mini_raw_672x496,
                                    uint32_t dst_ycbcr420_va,
                                    uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                    uint8_t skip_init) {
    if (!mini_raw_672x496 || !k10d_prime_ensure_buffers()) return 0;
    uint32_t layer_a_va = dst_ycbcr420_va ? dst_ycbcr420_va : K10D_LAYER_A_BASE;
    if (layer_a_va < 0x80100000U) return 0;

    if (!skip_init) {
        prime_b2y_init_hw_once();
    }
    uint8_t sv_b2y = mmio_rd8(K10D_ICR_B2Y);
    mmio_wr8(K10D_ICR_B2Y, 0x1fU);

    static const uint16_t wb_table[8][2] = {
        { 0x01b8U, 0x018cU }, { 0x01b8U, 0x018cU }, { 0x01e0U, 0x0160U }, { 0x01ccU, 0x0174U },
        { 0x0138U, 0x0210U }, { 0x0190U, 0x01b8U }, { 0x01c4U, 0x0180U }, { 0x01b8U, 0x018cU },
    };
    uint8_t wbi = (wb_mode < 8U) ? wb_mode : 0U;
    int32_t base_r = (wbi == 0U && g_awb_r_override >= 0x80U) ? (int32_t)g_awb_r_override : (int32_t)wb_table[wbi][0];
    int32_t base_b = (wbi == 0U && g_awb_b_override >= 0x80U) ? (int32_t)g_awb_b_override : (int32_t)wb_table[wbi][1];
    int32_t wb_r = base_r + (int32_t)wb_ba * 6 - (int32_t)wb_gm * 4;
    int32_t wb_b = base_b - (int32_t)wb_ba * 6 - (int32_t)wb_gm * 4;
    int32_t wb_g = 0x0100 + (int32_t)wb_gm * 4;
    if (wb_r < 0x80) wb_r = 0x80; else if (wb_r > 0x380) wb_r = 0x380;
    if (wb_b < 0x80) wb_b = 0x80; else if (wb_b > 0x380) wb_b = 0x380;
    if (wb_g < 0x80) wb_g = 0x80; else if (wb_g > 0x200) wb_g = 0x200;

    mmio_wr16(0x40100140U, (uint16_t)wb_r);
    mmio_wr16(0x40100142U, (uint16_t)wb_b);
    mmio_wr16(0x40100144U, (uint16_t)wb_g);
    mmio_wr16(0x40100146U, (uint16_t)wb_g);
    mmio_wr16(0x40100400U, 0x0100U);

    /* Staging Cb/Cr 4:2:2 (320x480 = 153,600 B each, 256B aligned inside idle JPG_RAW) */
    uint32_t cb422_va = K10D_CAP_JPG_RAW;
    uint32_t cr422_va = K10D_CAP_JPG_RAW + 0x26000U;

    const uint16_t out_w = 640U;
    const uint16_t out_h = 480U;
    const uint16_t raw_stride = (672U * 3U) / 2U; /* 1008 B = 63 * 16 */

    /* Single-strip geometry: in_strips=0, blocks=10 (640/64), strip_w=640, last_w=640 */
    mmio_wr16(0x40128002U, 0x0300U);
    mmio_wr16(0x40128004U, 0x0300U);
    mmio_wr16(0x40128202U, 0x0001U);
    mmio_wr16(0x4012810cU, (uint16_t)(10U << 6));
    mmio_wr16(0x4012810eU, 0x0008U);
    mmio_wr16(0x40128110U, (uint16_t)(8U + out_h));
    mmio_wr16(0x40128212U, out_w & 0x0780U);
    mmio_wr16(0x40128214U, out_w & 0x07e0U);
    mmio_wr16(0x40128102U, 0x0000U);
    mmio_wr16(0x40128100U, 0x0020U);
    mmio_wr16(0x40100002U, 0x0000U);
    mmio_wr16(0x40128302U, 0x0000U);
    mmio_wr32(0x40128104U, ((uint32_t)(uintptr_t)mini_raw_672x496) & 0x3fffffffU);
    mmio_wr16(0x40128108U, 0x0007U);
    mmio_wr16(0x4012810aU, raw_stride & 0x7ff0U);
    mmio_wr32(0x40128204U, layer_a_va & 0x3ffffff0U);
    mmio_wr32(0x40128208U, cb422_va & 0x3ffffff0U);
    mmio_wr32(0x4012820cU, cr422_va & 0x3ffffff0U);
    mmio_wr16(0x40128210U, out_w & 0x3fe0U);
    mmio_wr16(0x40100b00U, 0x8000U);
    mmio_wr16(0x40100e00U, 0x8122U);
    mmio_wr16(0x40100d00U, 0x0011U);
    k10d_sdram_dma_barrier();
    mmio_wr16(0x40128200U, 0x4000U);
    mmio_wr16(0x40100000U, 0x0040U);
    mmio_wr16(0x40128100U, 0x4020U);

    int ok = wait_u16_mask(0x40128004U, 0x0100U, 500U);
    k10d_sdram_dma_barrier();
    mmio_wr16(0x40128004U, 0x0300U);
    mmio_wr16(0x40128200U, 0x0000U);
    mmio_wr16(0x40128100U, 0x0020U);
    mmio_wr16(0x40100000U, 0x0000U);
    mmio_wr8(K10D_ICR_B2Y, sv_b2y);
    if (!ok) return 0;

    /* Fold 320x480 4:2:2 Cb/Cr -> 320x240 4:2:0 Layer A Cb/Cr (<0.5 ms!) */
    const uint8_t *scb = (const uint8_t *)(uintptr_t)cb422_va;
    const uint8_t *scr = (const uint8_t *)(uintptr_t)cr422_va;
    uint8_t *dcb = (uint8_t *)(uintptr_t)(layer_a_va + K10D_FB_CB_OFF);
    uint8_t *dcr = (uint8_t *)(uintptr_t)(layer_a_va + K10D_FB_CR_OFF);
    for (uint32_t y = 0U; y < 240U; y++) {
        const uint8_t *cb0 = scb + (size_t)(y * 2U) * 320U;
        const uint8_t *cb1 = cb0 + 320U;
        const uint8_t *cr0 = scr + (size_t)(y * 2U) * 320U;
        const uint8_t *cr1 = cr0 + 320U;
        uint8_t *ob = dcb + (size_t)y * 320U;
        uint8_t *or_p = dcr + (size_t)y * 320U;
        for (uint32_t x = 0U; x < 320U; x++) {
            ob[x]   = (uint8_t)(((uint32_t)cb0[x] + (uint32_t)cb1[x] + 1U) >> 1);
            or_p[x] = (uint8_t)(((uint32_t)cr0[x] + (uint32_t)cr1[x] + 1U) >> 1);
        }
    }
    return 1;
}

int k10d_prime_stage_b2y_mini_to_layer_a(const uint8_t *mini_raw_672x496,
                                         uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                         uint8_t skip_init) {
    return k10d_prime_stage_b2y_mini_to_fb(mini_raw_672x496, k10d_lvgl_get_layer_a_draw_fb(),
                                           wb_mode, wb_ba, wb_gm, skip_init);
}

/* Direct Hardware B2Y Downscaler (0x40100D00..0D20) + Direct 4:2:0 Output (0x40128202=0, 0x40100E00=0x8101)
 * directly from the full 3936x2624 12-bit RAW buffer into 640x480 Layer A YCbCr 4:2:0!
 * Zero CPU mini-RAW loop and zero CPU 4:2:2->4:2:0 chroma fold! */
int k10d_prime_stage_b2y_downscaled_to_planes(const uint8_t *raw_3936x2624,
                                              uint32_t roi_x, uint32_t roi_y,
                                              uint16_t in_w, uint16_t in_h,
                                              uint8_t hdiv, uint8_t vdiv,
                                              uint32_t dst_y_va, uint32_t dst_cb_va, uint32_t dst_cr_va,
                                              uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                              uint8_t skip_init) {
    if (!raw_3936x2624 || !dst_y_va || !dst_cb_va || !dst_cr_va) return 0;
    if (hdiv != 1U && hdiv != 2U && hdiv != 4U && hdiv != 8U) return 0;
    if (vdiv < 1U || vdiv > 8U) return 0;
    uint32_t out_w = (uint32_t)in_w / (uint32_t)hdiv;
    uint32_t out_h = (uint32_t)in_h / (uint32_t)vdiv;
    if (out_w < 64U || out_w > 1920U || (out_w & 31U) != 0U ||
        out_h < 64U || out_h > 1280U || (out_h & 1U) != 0U) return 0;
    if (!k10d_prime_ensure_buffers()) return 0;
    if (!skip_init) k10d_prime_ensure_b2y_hw_inited();

    uint8_t sv_b2y = mmio_rd8(K10D_ICR_B2Y);
    mmio_wr8(K10D_ICR_B2Y, 0x1fU);

    int32_t wb_r = 0x1b8, wb_g = 0x100, wb_b = 0x18c;
    k10d_prime_get_wb_gains(wb_mode, wb_ba, wb_gm, &wb_r, &wb_g, &wb_b);
    mmio_wr16(0x40100140U, (uint16_t)wb_r);
    mmio_wr16(0x40100142U, (uint16_t)wb_b);
    mmio_wr16(0x40100144U, (uint16_t)wb_g);
    mmio_wr16(0x40100146U, (uint16_t)wb_g);
    mmio_wr16(0x40100400U, 0x0100U);

    /* Align ROI to even RGGB pixel boundary; subtract 8px fixed Milbeaut B2Y demosaic border */
    uint32_t sx = (roi_x >= 8U) ? ((roi_x - 8U) & ~1U) : 0U;
    uint32_t sy = (roi_y >= 8U) ? ((roi_y - 8U) & ~1U) : 0U;
    /* Keep 16-byte DMA alignment on source pointer (32 px = 48 B = 3*16 B) */
    sx &= ~31U;
    const uint32_t raw_stride = 5904U; /* 3936 * 3 / 2 */
    uint32_t src_va = (uint32_t)(uintptr_t)(raw_3936x2624 + (size_t)sy * raw_stride + ((sx >> 1) * 3U));

    /* Input multi-strip config (stock ae_spi_transfer.c:293): full 1024px strips + 64px last-strip blocks */
    uint32_t in_strips = (uint32_t)in_w >> 10;
    uint32_t rem_w = (uint32_t)in_w - (in_strips << 10);
    uint32_t last_blk = (rem_w + 63U) >> 6;
    if (last_blk == 0U && in_strips > 0U) in_strips--;

    uint32_t out_strips = in_strips;
    uint32_t strip_out = 1024U / (uint32_t)hdiv;
    uint32_t last_out = out_w - strip_out * out_strips;
    if (last_out == 0U && out_strips > 0U) { out_strips--; last_out = strip_out; }

    mmio_wr16(0x40128200U, 0x0000U);
    mmio_wr16(0x40128100U, 0x8020U); /* clean Sensor FE reset before programming */
    mmio_wr16(0x40100000U, 0x0000U);
    mmio_wr16(0x40128002U, 0x0300U);
    mmio_wr16(0x40128004U, 0x0300U);
    mmio_wr16(0x40128202U, 0x0000U); /* Direct hardware 4:2:0 output (0=4:2:0, 1=4:2:2, 2=4:4:4 per stock!) */
    mmio_wr16(0x4012810cU, (uint16_t)(((in_strips & 7U) << 12) | ((last_blk & 0x3fU) << 6)));
    mmio_wr16(0x4012810eU, 0x0010U);
    mmio_wr16(0x40128110U, (uint16_t)(0x0010U + in_h));
    mmio_wr16(0x40128212U, (uint16_t)((strip_out & 0x0780U) | ((out_strips & 7U) << 13)));
    mmio_wr16(0x40128214U, (uint16_t)(last_out & 0x07e0U));
    mmio_wr16(0x40128102U, 0x0000U);
    mmio_wr16(0x40128100U, 0x0020U);
    mmio_wr16(0x40100002U, 0x0000U);
    mmio_wr16(0x40128302U, 0x0000U);
    mmio_wr32(0x40128104U, src_va & 0x3ffffff0U);
    mmio_wr16(0x40128108U, 0x0007U);
    mmio_wr16(0x4012810aU, (uint16_t)(raw_stride & 0x7ff0U));
    mmio_wr32(0x40128204U, dst_y_va  & 0x3ffffff0U);
    mmio_wr32(0x40128208U, dst_cb_va & 0x3ffffff0U);
    mmio_wr32(0x4012820cU, dst_cr_va & 0x3ffffff0U);
    mmio_wr16(0x40128210U, (uint16_t)(out_w & 0x3fe0U));
    mmio_wr16(0x40100b00U, 0x8000U);
    mmio_wr16(0x40100e00U, 0x8101U); /* Hardware 4:2:0 vertical+horizontal chroma subsampling */

    /* Program 0x40100D00..0D20 Hardware Rational Downscaler (live Body #2 silicon verified!):
     * 0x40100D00: bit15=enable, bits[6:4]=vdiv-1 (period N_v=1..8), bits[2:0]=hdiv-1 (N_h=1..8).
     * 0x40100D02..0D10 (V) and 0x40100D12..0D20 (H) are M-of-N emit tables (NOT box FIR taps!):
     * each non-zero slot emits 1 output sample per N input samples. Exact stock 0x8001331c table
     * [0x0000, 0x0080, 0, 0, 0, 0, 0, 0] emits 1 of every N samples with unity 0x80 gain. */
    for (uint32_t t = 0U; t < 8U; t++) {
        mmio_wr16(0x40100d02U + t * 2U, 0x0000U);
        mmio_wr16(0x40100d12U + t * 2U, 0x0000U);
    }
    if (hdiv > 1U || vdiv > 1U) {
        mmio_wr16(0x40100d00U, (uint16_t)(0x8000U | (((uint16_t)(vdiv - 1U) & 7U) << 4) | ((uint16_t)(hdiv - 1U) & 7U)));
        mmio_wr16(0x40100d04U, 0x0080U);
        mmio_wr16(0x40100d14U, 0x0080U);
    } else {
        mmio_wr16(0x40100d00U, 0x0011U);
    }

    k10d_sdram_dma_barrier();
    mmio_wr16(0x40128200U, 0x4000U);
    mmio_wr16(0x40100000U, 0x0040U);
    mmio_wr16(0x40128100U, 0x4020U);

    int ok = wait_u16_mask(0x40128004U, 0x0100U, 1500U);
    k10d_sdram_dma_barrier();
    mmio_wr16(0x40128004U, 0x0300U);
    mmio_wr16(0x40128200U, 0x0000U);
    mmio_wr16(0x40128100U, 0x8020U);
    mmio_wr16(0x40100000U, 0x0000U);
    /* Reset downscaler & 4:2:2 defaults so subsequent full-res B2Y passes are unaffected */
    mmio_wr16(0x40100d00U, 0x0011U);
    mmio_wr16(0x40100d04U, 0x0000U);
    mmio_wr16(0x40100d14U, 0x0000U);
    mmio_wr16(0x40128202U, 0x0001U);
    mmio_wr16(0x40100e00U, 0x8122U);
    mmio_wr8(K10D_ICR_B2Y, sv_b2y);
    return ok ? 1 : 0;
}

int k10d_prime_stage_b2y_downscaled_to_fb(const uint8_t *raw_3936x2624,
                                          uint32_t roi_x, uint32_t roi_y,
                                          uint16_t in_w, uint16_t in_h,
                                          uint8_t hdiv, uint8_t vdiv,
                                          uint32_t dst_ycbcr420_va,
                                          uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                          uint8_t skip_init) {
    if (!dst_ycbcr420_va) return 0;
    return k10d_prime_stage_b2y_downscaled_to_planes(raw_3936x2624, roi_x, roi_y, in_w, in_h,
                                                     hdiv, vdiv,
                                                     dst_ycbcr420_va,
                                                     dst_ycbcr420_va + K10D_FB_CB_OFF,
                                                     dst_ycbcr420_va + K10D_FB_CR_OFF,
                                                     wb_mode, wb_ba, wb_gm, skip_init);
}

int k10d_prime_stage_b2y_downscaled_to_layer_a(const uint8_t *raw_3936x2624,
                                               uint32_t roi_x, uint32_t roi_y,
                                               uint16_t in_w, uint16_t in_h,
                                               uint8_t hdiv, uint8_t vdiv,
                                               uint8_t wb_mode, int8_t wb_ba, int8_t wb_gm,
                                               uint8_t skip_init) {
    return k10d_prime_stage_b2y_downscaled_to_fb(raw_3936x2624, roi_x, roi_y, in_w, in_h,
                                                 hdiv, vdiv, k10d_lvgl_get_layer_a_draw_fb(),
                                                 wb_mode, wb_ba, wb_gm, skip_init);
}

/* Slice #29: In-place centered aspect-ratio crop of planar 4:2:2 YCbCr capture buffers
 * (zero extra RAM! Forward memmove is strictly safe since dst_off <= src_off for all rows). */
int k10d_prime_stage_crop_ex(uint16_t crop_w, uint16_t crop_h,
                             int32_t x_off, int32_t y_off,
                             uint16_t *w_out, uint16_t *h_out, const char **err_out) {
    if (!k10d_prime_ensure_buffers()) {
        if (err_out) *err_out = "Pool 1 media buffer alloc failed";
        return 0;
    }
    uint16_t cur_w = (g_b2y_active_w >= 640U && g_b2y_active_w <= 3872U) ? g_b2y_active_w : 3872U;
    uint16_t cur_h = (g_b2y_active_h >= 240U && g_b2y_active_h <= 2592U) ? g_b2y_active_h : 2592U;
    uint16_t cw = (uint16_t)(crop_w & ~15U);
    uint16_t ch = (uint16_t)(crop_h & ~15U);
    if (cw < 640U) cw = 640U;
    if (ch < 240U) ch = 240U;
    if (cw > cur_w) cw = cur_w;
    if (ch > cur_h) ch = cur_h;
    if (cw == cur_w && ch == cur_h) {
        if (w_out) *w_out = cur_w;
        if (h_out) *h_out = cur_h;
        return 1;
    }
    uint32_t max_x0 = (uint32_t)(cur_w - cw);
    uint32_t max_y0 = (uint32_t)(cur_h - ch);
    uint32_t x0 = (x_off < 0) ? (max_x0 >> 1) : (uint32_t)x_off;
    uint32_t y0 = (y_off < 0) ? (max_y0 >> 1) : (uint32_t)y_off;
    if (x0 > max_x0) x0 = max_x0;
    if (y0 > max_y0) y0 = max_y0;
    x0 &= ~1U; /* even for 4:2:2 chroma alignment */
    uint32_t cx0 = x0 >> 1;
    uint32_t scw = cur_w >> 1;
    uint32_t dcw = cw >> 1;
    uint8_t *py  = (uint8_t *)(uintptr_t)K10D_CAP_Y_BUF;
    uint8_t *pcb = (uint8_t *)(uintptr_t)K10D_CAP_CB_BUF;
    uint8_t *pcr = (uint8_t *)(uintptr_t)K10D_CAP_CR_BUF;
    for (uint32_t r = 0U; r < (uint32_t)ch; r++) {
        memmove(py  + r * (uint32_t)cw,  py  + (y0 + r) * (uint32_t)cur_w + x0,  cw);
        memmove(pcb + r * dcw,           pcb + (y0 + r) * scw             + cx0, dcw);
        memmove(pcr + r * dcw,           pcr + (y0 + r) * scw             + cx0, dcw);
    }
    g_b2y_active_w = cw;
    g_b2y_active_h = ch;
    if (w_out) *w_out = cw;
    if (h_out) *h_out = ch;
    return 1;
}

int k10d_prime_stage_crop(uint16_t crop_w, uint16_t crop_h,
                          uint16_t *w_out, uint16_t *h_out, const char **err_out) {
    return k10d_prime_stage_crop_ex(crop_w, crop_h, -1, -1, w_out, h_out, err_out);
}

/* ---- Slice #30/#33: Shared 3x5 Bitmap Typography & 1920x1440 Print Compositors ---- */
static void cs_draw_char_ex(uint8_t *py, uint8_t *pcb, uint8_t *pcr,
                            uint32_t W, uint32_t H, int x0, int y0, char c,
                            int sc, uint8_t cy, uint8_t ccb, uint8_t ccr) {
    /* Compact 3x5 bitmap glyphs (3 bits/row x 5 rows = 15 bits) for 0-9, A-Z, '.', '-', ':', '/', '#' */
    static const uint16_t k_dig[10] = {
        0x7b6f, 0x2492, 0x73e7, 0x73cf, 0x5bc9, 0x79cf, 0x79ef, 0x7249, 0x7bef, 0x7bcf
    };
    static const uint16_t k_alp[26] = {
        0x2bed, 0x6bae, 0x7927, 0x6b6e, 0x79e7, 0x79e4, 0x796f, 0x5bed, 0x7497, 0x126f,
        0x5bad, 0x4927, 0x5fed, 0x7b6d, 0x7b6f, 0x7be4, 0x7b6b, 0x7bad, 0x79cf, 0x7492,
        0x5b6f, 0x5b6a, 0x5b7d, 0x5aad, 0x5aa2, 0x72a7
    };
    uint16_t bits = 0U;
    if (c >= 'a' && c <= 'z') c = (char)(c - 32);
    if (c >= '0' && c <= '9') bits = k_dig[c - '0'];
    else if (c >= 'A' && c <= 'Z') bits = k_alp[c - 'A'];
    else if (c == '.') bits = 0x0002U;
    else if (c == '-') bits = 0x01c0U;
    else if (c == ':') bits = 0x0410U;
    else if (c == '/') bits = 0x12a4U;
    else if (c == '+') bits = 0x05d0U;
    else if (c == '#') bits = 0x5f5fU;
    else return;

    for (int gy = 0; gy < 5; gy++) {
        for (int gx = 0; gx < 3; gx++) {
            int bit = (4 - gy) * 3 + (2 - gx);
            if (!((bits >> bit) & 1U)) continue;
            for (int sy = 0; sy < sc; sy++) {
                int pyi = y0 + gy * sc + sy;
                if (pyi < 0 || (uint32_t)pyi >= H) continue;
                for (int sx = 0; sx < sc; sx++) {
                    int pxi = x0 + gx * sc + sx;
                    if (pxi < 0 || (uint32_t)pxi >= W) continue;
                    py[(size_t)pyi * W + (size_t)pxi] = cy;
                    pcb[(size_t)pyi * (W >> 1) + (size_t)(pxi >> 1)] = ccb;
                    pcr[(size_t)pyi * (W >> 1) + (size_t)(pxi >> 1)] = ccr;
                }
            }
        }
    }
}

static void cs_draw_text_ex(uint8_t *py, uint8_t *pcb, uint8_t *pcr,
                            uint32_t W, uint32_t H, int x0, int y0, const char *s,
                            int sc, uint8_t cy, uint8_t ccb, uint8_t ccr) {
    if (!s) return;
    int adv = sc * 4;
    for (int i = 0; s[i] && i < 64; i++) {
        cs_draw_char_ex(py, pcb, pcr, W, H, x0 + i * adv, y0, s[i], sc, cy, ccb, ccr);
    }
}

static void cs_draw_text(uint8_t *py, uint8_t *pcb, uint8_t *pcr,
                         uint32_t W, uint32_t H, int x0, int y0, const char *s) {
    cs_draw_text_ex(py, pcb, pcr, W, H, x0, y0, s, 4, 204U, 68U, 168U);
}

/* Compose 1920x1440 planar 4:2:2 contact sheet in K10D_CAP_JPG_FINAL (6 MB scratch,
 * 5.53 MB used) so 1:1 HW JPEG decode into K10D_CAP_Y/Cb/Cr never clobbers the matte! */
#define CS_W 1920U
#define CS_H 1440U
#define CS_Y_BYTES  (CS_W * CS_H)
#define CS_C_BYTES  ((CS_W >> 1) * CS_H)

int k10d_prime_contact_sheet_init(uint16_t *w_out, uint16_t *h_out) {
    if (!k10d_prime_ensure_buffers()) return 0;
    const uint32_t W = CS_W, H = CS_H;
    uint8_t *py  = (uint8_t *)(uintptr_t)K10D_CAP_JPG_FINAL;
    uint8_t *pcb = py + CS_Y_BYTES;
    uint8_t *pcr = pcb + CS_C_BYTES;

    memset(py,  16,  CS_Y_BYTES);
    memset(pcb, 128, CS_C_BYTES);
    memset(pcr, 128, CS_C_BYTES);

    /* Authentic 35mm film sprocket holes along top and bottom film edges */
    for (uint32_t sx = 28U; sx + 48U < W; sx += 96U) {
        for (uint32_t y = 14U; y < 40U; y++) {
            memset(py + y * W + sx, 210, 48U);
            memset(py + (H - 14U - (y - 14U) - 1U) * W + sx, 210, 48U);
        }
    }
    /* Warm Pentax Gold film rail hairlines */
    for (uint32_t k = 0U; k < 2U; k++) {
        uint32_t ry_t = 52U + k, ry_b = H - 54U + k;
        memset(py  + ry_t * W,        168, W);
        memset(pcb + ry_t * (W >> 1), 76,  W >> 1);
        memset(pcr + ry_t * (W >> 1), 158, W >> 1);
        memset(py  + ry_b * W,        168, W);
        memset(pcb + ry_b * (W >> 1), 76,  W >> 1);
        memset(pcr + ry_b * (W >> 1), 158, W >> 1);
    }
    cs_draw_text(py, pcb, pcr, W, H, 656, 1358, "PENTAX K10D PENTH4X  2X2 CONTACT SHEET");

    g_b2y_active_w = (uint16_t)W;
    g_b2y_active_h = (uint16_t)H;
    if (w_out) *w_out = (uint16_t)W;
    if (h_out) *h_out = (uint16_t)H;
    return 1;
}

int k10d_prime_contact_sheet_tile(uint8_t slot, const char *caption) {
    if (slot > 3U || !k10d_prime_ensure_buffers()) return 0;
    const uint32_t W = CS_W, H = CS_H;
    uint8_t *dy  = (uint8_t *)(uintptr_t)K10D_CAP_JPG_FINAL;
    uint8_t *dcb = dy + CS_Y_BYTES;
    uint8_t *dcr = dcb + CS_C_BYTES;
    const uint8_t *sy  = (const uint8_t *)(uintptr_t)K10D_LAYER_A_BASE;
    const uint8_t *scb = sy + K10D_FB_CB_OFF;
    const uint8_t *scr = sy + K10D_FB_CR_OFF;

    uint32_t col = slot & 1U;
    uint32_t row = slot >> 1;
    uint32_t tx0 = col ? 992U : 48U;
    uint32_t ty0 = row ? 718U : 68U;
    const uint32_t tw = 880U, th = 600U;

    /* Crisp 2px Pentax Gold hairline border around tile */
    for (uint32_t bx = tx0 - 4U; bx < tx0 + tw + 4U; bx++) {
        for (uint32_t b = 0U; b < 2U; b++) {
            uint32_t yt = ty0 - 4U + b, yb = ty0 + th + 2U + b;
            dy[yt * W + bx] = 196U; dcb[yt * (W >> 1) + (bx >> 1)] = 70U; dcr[yt * (W >> 1) + (bx >> 1)] = 160U;
            dy[yb * W + bx] = 196U; dcb[yb * (W >> 1) + (bx >> 1)] = 70U; dcr[yb * (W >> 1) + (bx >> 1)] = 160U;
        }
    }
    for (uint32_t by = ty0 - 4U; by < ty0 + th + 4U; by++) {
        for (uint32_t b = 0U; b < 2U; b++) {
            uint32_t xl = tx0 - 4U + b, xr = tx0 + tw + 2U + b;
            dy[by * W + xl] = 196U; dcb[by * (W >> 1) + (xl >> 1)] = 70U; dcr[by * (W >> 1) + (xl >> 1)] = 160U;
            dy[by * W + xr] = 196U; dcb[by * (W >> 1) + (xr >> 1)] = 70U; dcr[by * (W >> 1) + (xr >> 1)] = 160U;
        }
    }

    uint16_t map_x[880];
    for (uint32_t x = 0U; x < tw; x++) map_x[x] = (uint16_t)((x * 640U) / tw);

    for (uint32_t y = 0U; y < th; y++) {
        if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t s_y  = (y * 480U) / th;
        uint32_t s_cy = s_y >> 1;
        const uint8_t *syr  = sy  + s_y  * 640U;
        const uint8_t *scbr = scb + s_cy * 320U;
        const uint8_t *scrr = scr + s_cy * 320U;
        uint8_t *dyr  = dy  + (ty0 + y) * W + tx0;
        uint8_t *dcbr = dcb + (ty0 + y) * (W >> 1) + (tx0 >> 1);
        uint8_t *dcrr = dcr + (ty0 + y) * (W >> 1) + (tx0 >> 1);
        for (uint32_t x = 0U; x < tw; x += 2U) {
            uint16_t sx0 = map_x[x];
            uint16_t sx1 = map_x[x + 1U];
            dyr[x]      = syr[sx0];
            dyr[x + 1U] = syr[sx1];
            uint16_t scx = sx0 >> 1;
            dcbr[x >> 1] = scbr[scx];
            dcrr[x >> 1] = scrr[scx];
        }
    }
    if (caption && caption[0]) {
        cs_draw_text(dy, dcb, dcr, W, H, (int)tx0 + 4, (int)(ty0 + th + 12U), caption);
    }
    return 1;
}

int k10d_prime_contact_sheet_commit(void) {
    if (!k10d_prime_ensure_buffers()) return 0;
    const uint8_t *sy  = (const uint8_t *)(uintptr_t)K10D_CAP_JPG_FINAL;
    const uint8_t *scb = sy + CS_Y_BYTES;
    const uint8_t *scr = scb + CS_C_BYTES;
    memcpy((void *)(uintptr_t)K10D_CAP_Y_BUF,  sy,  CS_Y_BYTES);
    memcpy((void *)(uintptr_t)K10D_CAP_CB_BUF, scb, CS_C_BYTES);
    memcpy((void *)(uintptr_t)K10D_CAP_CR_BUF, scr, CS_C_BYTES);
    g_b2y_active_w = (uint16_t)CS_W;
    g_b2y_active_h = (uint16_t)CS_H;
    return 1;
}

/* ---- Slice #33/#34: Aspect-Aware Gallery Matte Frame + EXIF Caption (1920x1440) ----
 * style=0: Museum White archival cotton paper + charcoal hairline + drop shadow
 * style=1: Obsidian Darkroom black matte + Pentax Gold hairline + champagne/silver caption
 * Automatically trims solid letterbox/pillarbox bars from Layer A so 65:24 XPan,
 * 16:9 Cinema, 1:1 Square, and 4:5 Portrait prints are hugged cleanly with zero black bars. */
static int gallery_row_is_bar(const uint8_t *sy, const uint8_t *scb, const uint8_t *scr, uint32_t y) {
    const uint8_t *yr  = sy  + y * 640U;
    const uint8_t *cbr = scb + (y >> 1) * 320U;
    const uint8_t *crr = scr + (y >> 1) * 320U;
    for (uint32_t x = 64U; x < 576U; x += 8U) {
        if (yr[x] > 18U) return 0;
        uint8_t cb = cbr[x >> 1], cr = crr[x >> 1];
        if (cb < 126U || cb > 130U || cr < 126U || cr > 130U) return 0;
    }
    return 1;
}

static int gallery_col_is_bar(const uint8_t *sy, const uint8_t *scb, const uint8_t *scr, uint32_t x) {
    uint32_t cx = x >> 1;
    for (uint32_t y = 48U; y < 432U; y += 8U) {
        if (sy[y * 640U + x] > 18U) return 0;
        uint8_t cb = scb[(y >> 1) * 320U + cx], cr = scr[(y >> 1) * 320U + cx];
        if (cb < 126U || cb > 130U || cr < 126U || cr > 130U) return 0;
    }
    return 1;
}

int k10d_prime_gallery_frame(const char *title, const char *meta, int style,
                             uint16_t *w_out, uint16_t *h_out) {
    if (!k10d_prime_ensure_buffers()) return 0;
    const uint32_t W = CS_W, H = CS_H;
    const int dark = (style != 0);
    uint8_t *dy  = (uint8_t *)(uintptr_t)K10D_CAP_JPG_FINAL;
    uint8_t *dcb = dy + CS_Y_BYTES;
    uint8_t *dcr = dcb + CS_C_BYTES;
    const uint8_t *sy  = (const uint8_t *)(uintptr_t)K10D_LAYER_A_BASE;
    const uint8_t *scb = sy + K10D_FB_CB_OFF;
    const uint8_t *scr = sy + K10D_FB_CR_OFF;

    /* Archival matte paper fill */
    memset(dy,  dark ?  18 : 244, CS_Y_BYTES);
    memset(dcb, dark ? 128 : 126, CS_C_BYTES);
    memset(dcr, dark ? 128 : 130, CS_C_BYTES);

    /* Auto-detect active image bounds inside Layer A (trims XPan/16:9 letterbox & 1:1/4:5 pillarbox) */
    uint32_t sy0 = 0U, sy1 = 480U, sx0 = 0U, sx1 = 640U;
    while (sy0 < 180U && gallery_row_is_bar(sy, scb, scr, sy0)) sy0++;
    while (sy1 > 300U && gallery_row_is_bar(sy, scb, scr, sy1 - 1U)) sy1--;
    while (sx0 < 200U && gallery_col_is_bar(sy, scb, scr, sx0)) sx0++;
    while (sx1 > 440U && gallery_col_is_bar(sy, scb, scr, sx1 - 1U)) sx1--;
    if (sy0 > 0U && sy0 + 2U < sy1) sy0 += 2U;
    if (sy1 < 480U && sy1 > sy0 + 2U) sy1 -= 2U;
    if (sx0 > 0U && sx0 + 2U < sx1) sx0 += 2U;
    if (sx1 < 640U && sx1 > sx0 + 2U) sx1 -= 2U;
    sx0 &= ~1U; sx1 &= ~1U;
    uint32_t sw = (sx1 > sx0) ? (sx1 - sx0) : 640U;
    uint32_t sh = (sy1 > sy0) ? (sy1 - sy0) : 480U;
    if (sw < 160U || sh < 120U) { sx0 = 0U; sy0 = 0U; sw = 640U; sh = 480U; }

    /* Fit active aspect inside gallery safe window (wider 1680px budget for panoramic crops) */
    const uint32_t max_w = (sw * 2U > sh * 3U) ? 1680U : 1560U;
    const uint32_t max_h = 1170U;
    uint32_t tw, th;
    if (sw * max_h >= sh * max_w) {
        tw = max_w;
        th = (max_w * sh) / sw;
    } else {
        th = max_h;
        tw = (max_h * sw) / sh;
    }
    tw &= ~1U;
    if (tw < 200U) tw = 200U;
    if (th < 160U) th = 160U;
    const uint32_t tx0 = ((W - tw) >> 1) & ~1U;
    const uint32_t ty0 = 66U + ((max_h - th) >> 1);

    /* Subtle drop shadow on Museum White; crisp 2px charcoal (White) or Pentax Gold (Obsidian) keyline */
    if (!dark) {
        for (uint32_t y = ty0 + 4U; y < ty0 + th + 6U; y++) {
            memset(dy + y * W + tx0 + tw + 2U, 206, 5U);
        }
        for (uint32_t y = ty0 + th + 2U; y < ty0 + th + 7U; y++) {
            memset(dy + y * W + tx0 + 4U, 206, tw + 3U);
        }
    }
    const uint8_t ky  = dark ? 176U : 64U;
    const uint8_t kcb = dark ?  78U : 128U;
    const uint8_t kcr = dark ? 158U : 128U;
    for (uint32_t b = 0U; b < 2U; b++) {
        uint32_t yt = ty0 - 2U + b, yb = ty0 + th + b;
        memset(dy  + yt * W + tx0 - 2U, ky,  tw + 4U);
        memset(dy  + yb * W + tx0 - 2U, ky,  tw + 4U);
        memset(dcb + yt * (W >> 1) + ((tx0 - 2U) >> 1), kcb, (tw + 4U) >> 1);
        memset(dcb + yb * (W >> 1) + ((tx0 - 2U) >> 1), kcb, (tw + 4U) >> 1);
        memset(dcr + yt * (W >> 1) + ((tx0 - 2U) >> 1), kcr, (tw + 4U) >> 1);
        memset(dcr + yb * (W >> 1) + ((tx0 - 2U) >> 1), kcr, (tw + 4U) >> 1);
    }
    for (uint32_t y = ty0 - 2U; y < ty0 + th + 2U; y++) {
        dy[y * W + tx0 - 2U] = ky; dy[y * W + tx0 - 1U] = ky;
        dy[y * W + tx0 + tw] = ky; dy[y * W + tx0 + tw + 1U] = ky;
        dcb[y * (W >> 1) + ((tx0 - 2U) >> 1)] = kcb;
        dcb[y * (W >> 1) + ((tx0 + tw) >> 1)] = kcb;
        dcr[y * (W >> 1) + ((tx0 - 2U) >> 1)] = kcr;
        dcr[y * (W >> 1) + ((tx0 + tw) >> 1)] = kcr;
    }

    uint16_t map_x[1680];
    for (uint32_t x = 0U; x < tw; x++) map_x[x] = (uint16_t)(sx0 + (x * sw) / tw);

    for (uint32_t y = 0U; y < th; y++) {
        if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t s_y  = sy0 + (y * sh) / th;
        uint32_t s_cy = s_y >> 1;
        const uint8_t *syr  = sy  + s_y  * 640U;
        const uint8_t *scbr = scb + s_cy * 320U;
        const uint8_t *scrr = scr + s_cy * 320U;
        uint8_t *dyr  = dy  + (ty0 + y) * W + tx0;
        uint8_t *dcbr = dcb + (ty0 + y) * (W >> 1) + (tx0 >> 1);
        uint8_t *dcrr = dcr + (ty0 + y) * (W >> 1) + (tx0 >> 1);
        for (uint32_t x = 0U; x < tw; x += 2U) {
            uint16_t sx_0 = map_x[x];
            uint16_t sx_1 = map_x[x + 1U];
            dyr[x]      = syr[sx_0];
            dyr[x + 1U] = syr[sx_1];
            uint16_t scx = sx_0 >> 1;
            dcbr[x >> 1] = scbr[scx];
            dcrr[x >> 1] = scrr[scx];
        }
    }

    /* Centered museum typography on bottom chin */
    if (title && title[0]) {
        int n = (int)strlen(title);
        if (n > 56) n = 56;
        int x_t = ((int)W - n * 20) >> 1;
        if (x_t < 40) x_t = 40;
        cs_draw_text_ex(dy, dcb, dcr, W, H, x_t, 1278, title, 5,
                        dark ? 232U : 28U, dark ? 124U : 128U, dark ? 132U : 128U);
    }
    /* Subtle 220px centered accent hairline */
    memset(dy + 1320U * W + 850U, dark ? 148 : 168, 220U);
    if (dark) {
        memset(dcb + 1320U * (W >> 1) + 425U, 88, 110U);
        memset(dcr + 1320U * (W >> 1) + 425U, 152, 110U);
    }
    if (meta && meta[0]) {
        int n = (int)strlen(meta);
        if (n > 68) n = 68;
        int x_m = ((int)W - n * 12) >> 1;
        if (x_m < 40) x_m = 40;
        cs_draw_text_ex(dy, dcb, dcr, W, H, x_m, 1340, meta, 3,
                        dark ? 172U : 84U, 128U, 128U);
    }

    k10d_prime_contact_sheet_commit();
    if (w_out) *w_out = (uint16_t)W;
    if (h_out) *h_out = (uint16_t)H;
    return 1;
}

/* ---- Slice #36: Side-by-Side Archival Diptych Story Print (1920x1440) ----
 * Composes two paired frames side-by-side (832x1040 safe box each, 88px center gutter)
 * inside K10D_CAP_JPG_FINAL in Museum White (style=0) or Obsidian Dark + Pentax Gold (style=1). */
int k10d_prime_diptych_init(int style, uint16_t *w_out, uint16_t *h_out) {
    if (!k10d_prime_ensure_buffers()) return 0;
    const int dark = (style != 0);
    uint8_t *dy  = (uint8_t *)(uintptr_t)K10D_CAP_JPG_FINAL;
    uint8_t *dcb = dy + CS_Y_BYTES;
    uint8_t *dcr = dcb + CS_C_BYTES;
    memset(dy,  dark ?  18 : 244, CS_Y_BYTES);
    memset(dcb, dark ? 128 : 126, CS_C_BYTES);
    memset(dcr, dark ? 128 : 130, CS_C_BYTES);
    if (w_out) *w_out = (uint16_t)CS_W;
    if (h_out) *h_out = (uint16_t)CS_H;
    return 1;
}

int k10d_prime_diptych_slot(uint8_t slot, int style) {
    if (slot > 1U || !k10d_prime_ensure_buffers()) return 0;
    const uint32_t W = CS_W;
    const int dark = (style != 0);
    uint8_t *dy  = (uint8_t *)(uintptr_t)K10D_CAP_JPG_FINAL;
    uint8_t *dcb = dy + CS_Y_BYTES;
    uint8_t *dcr = dcb + CS_C_BYTES;
    const uint8_t *sy  = (const uint8_t *)(uintptr_t)K10D_LAYER_A_BASE;
    const uint8_t *scb = sy + K10D_FB_CB_OFF;
    const uint8_t *scr = sy + K10D_FB_CR_OFF;

    uint32_t sy0 = 0U, sy1 = 480U, sx0 = 0U, sx1 = 640U;
    while (sy0 < 180U && gallery_row_is_bar(sy, scb, scr, sy0)) sy0++;
    while (sy1 > 300U && gallery_row_is_bar(sy, scb, scr, sy1 - 1U)) sy1--;
    while (sx0 < 200U && gallery_col_is_bar(sy, scb, scr, sx0)) sx0++;
    while (sx1 > 440U && gallery_col_is_bar(sy, scb, scr, sx1 - 1U)) sx1--;
    if (sy0 > 0U && sy0 + 2U < sy1) sy0 += 2U;
    if (sy1 < 480U && sy1 > sy0 + 2U) sy1 -= 2U;
    if (sx0 > 0U && sx0 + 2U < sx1) sx0 += 2U;
    if (sx1 < 640U && sx1 > sx0 + 2U) sx1 -= 2U;
    sx0 &= ~1U; sx1 &= ~1U;
    uint32_t sw = (sx1 > sx0) ? (sx1 - sx0) : 640U;
    uint32_t sh = (sy1 > sy0) ? (sy1 - sy0) : 480U;
    if (sw < 160U || sh < 120U) { sx0 = 0U; sy0 = 0U; sw = 640U; sh = 480U; }

    const uint32_t bx0 = (slot == 0U) ? 84U : 1004U;
    const uint32_t by0 = 140U, max_w = 832U, max_h = 1040U;
    uint32_t tw, th;
    if (sw * max_h >= sh * max_w) {
        tw = max_w;
        th = (max_w * sh) / sw;
    } else {
        th = max_h;
        tw = (max_h * sw) / sh;
    }
    tw &= ~1U;
    if (tw < 160U) tw = 160U;
    if (th < 120U) th = 120U;
    const uint32_t tx0 = (bx0 + ((max_w - tw) >> 1)) & ~1U;
    const uint32_t ty0 = by0 + ((max_h - th) >> 1);

    if (!dark) {
        for (uint32_t y = ty0 + 4U; y < ty0 + th + 6U; y++) {
            memset(dy + y * W + tx0 + tw + 2U, 206, 5U);
        }
        for (uint32_t y = ty0 + th + 2U; y < ty0 + th + 7U; y++) {
            memset(dy + y * W + tx0 + 4U, 206, tw + 3U);
        }
    }
    const uint8_t ky  = dark ? 176U : 64U;
    const uint8_t kcb = dark ?  78U : 128U;
    const uint8_t kcr = dark ? 158U : 128U;
    for (uint32_t b = 0U; b < 2U; b++) {
        uint32_t yt = ty0 - 2U + b, yb = ty0 + th + b;
        memset(dy  + yt * W + tx0 - 2U, ky,  tw + 4U);
        memset(dy  + yb * W + tx0 - 2U, ky,  tw + 4U);
        memset(dcb + yt * (W >> 1) + ((tx0 - 2U) >> 1), kcb, (tw + 4U) >> 1);
        memset(dcb + yb * (W >> 1) + ((tx0 - 2U) >> 1), kcb, (tw + 4U) >> 1);
        memset(dcr + yt * (W >> 1) + ((tx0 - 2U) >> 1), kcr, (tw + 4U) >> 1);
        memset(dcr + yb * (W >> 1) + ((tx0 - 2U) >> 1), kcr, (tw + 4U) >> 1);
    }
    for (uint32_t y = ty0 - 2U; y < ty0 + th + 2U; y++) {
        dy[y * W + tx0 - 2U] = ky; dy[y * W + tx0 - 1U] = ky;
        dy[y * W + tx0 + tw] = ky; dy[y * W + tx0 + tw + 1U] = ky;
        dcb[y * (W >> 1) + ((tx0 - 2U) >> 1)] = kcb;
        dcb[y * (W >> 1) + ((tx0 + tw) >> 1)] = kcb;
        dcr[y * (W >> 1) + ((tx0 - 2U) >> 1)] = kcr;
        dcr[y * (W >> 1) + ((tx0 + tw) >> 1)] = kcr;
    }

    uint16_t map_x[832];
    for (uint32_t x = 0U; x < tw; x++) map_x[x] = (uint16_t)(sx0 + (x * sw) / tw);

    for (uint32_t y = 0U; y < th; y++) {
        if ((y & 127U) == 127U && k10d_rtos_dispatch_legal()) {
            check_kernel_call_success_10459fea(1U);
        }
        uint32_t s_y  = sy0 + (y * sh) / th;
        uint32_t s_cy = s_y >> 1;
        const uint8_t *syr  = sy  + s_y  * 640U;
        const uint8_t *scbr = scb + s_cy * 320U;
        const uint8_t *scrr = scr + s_cy * 320U;
        uint8_t *dyr  = dy  + (ty0 + y) * W + tx0;
        uint8_t *dcbr = dcb + (ty0 + y) * (W >> 1) + (tx0 >> 1);
        uint8_t *dcrr = dcr + (ty0 + y) * (W >> 1) + (tx0 >> 1);
        for (uint32_t x = 0U; x < tw; x += 2U) {
            uint16_t sx_0 = map_x[x];
            uint16_t sx_1 = map_x[x + 1U];
            dyr[x]      = syr[sx_0];
            dyr[x + 1U] = syr[sx_1];
            uint16_t scx = sx_0 >> 1;
            dcbr[x >> 1] = scbr[scx];
            dcrr[x >> 1] = scrr[scx];
        }
    }
    return 1;
}

int k10d_prime_diptych_finish(const char *title, const char *meta, int style) {
    if (!k10d_prime_ensure_buffers()) return 0;
    const uint32_t W = CS_W, H = CS_H;
    const int dark = (style != 0);
    uint8_t *dy  = (uint8_t *)(uintptr_t)K10D_CAP_JPG_FINAL;
    uint8_t *dcb = dy + CS_Y_BYTES;
    uint8_t *dcr = dcb + CS_C_BYTES;

    if (title && title[0]) {
        int n = (int)strlen(title);
        if (n > 56) n = 56;
        int x_t = ((int)W - n * 20) >> 1;
        if (x_t < 40) x_t = 40;
        cs_draw_text_ex(dy, dcb, dcr, W, H, x_t, 1278, title, 5,
                        dark ? 232U : 28U, dark ? 124U : 128U, dark ? 132U : 128U);
    }
    memset(dy + 1320U * W + 850U, dark ? 148 : 168, 220U);
    if (dark) {
        memset(dcb + 1320U * (W >> 1) + 425U, 88, 110U);
        memset(dcr + 1320U * (W >> 1) + 425U, 152, 110U);
    }
    if (meta && meta[0]) {
        int n = (int)strlen(meta);
        if (n > 68) n = 68;
        int x_m = ((int)W - n * 12) >> 1;
        if (x_m < 40) x_m = 40;
        cs_draw_text_ex(dy, dcb, dcr, W, H, x_m, 1340, meta, 3,
                        dark ? 172U : 84U, 128U, 128U);
    }
    k10d_prime_contact_sheet_commit();
    return 1;
}

/* ---- Stage 2b: In-Place Vertical Anamorphic Desqueeze on Planar YCbCr 4:2:2 ----
 * Downscales Y (3872 x 2592) and Cb/Cr (1936 x 2592) strictly top-to-bottom in-place
 * (zero extra SDRAM; since sy0 = floor(dy*src_h/dst_h) >= dy and sy0(dy+1) > dy, no
 * source row is ever overwritten before its last use). Uses 4-pixel SWAR averaging on
 * the 2.00x path (Prominar 8Z / B&L CinemaScope I) and 2-tap lerp on 1.33x/1.50x/1.80x. */
static void prime_desq_yield_cb(void) {
    if (k10d_rtos_dispatch_legal()) {
        check_kernel_call_success_10459fea(1U);
    }
}

static void desqueeze_plane_inplace(uint8_t *plane, uint32_t w,
                                    uint32_t src_h, uint32_t dst_h) {
    k10d_fx_desqueeze_plane_inplace(plane, w, src_h, dst_h, prime_desq_yield_cb);
}

int k10d_prime_stage_desqueeze_ycbcr(uint8_t desq_idx, uint16_t *h_out,
                                     const char **err_out) {
    if (!k10d_prime_ensure_buffers()) {
        if (err_out) *err_out = "Pool 1 media buffer alloc failed";
        return 0;
    }
    /* MCU-16 aligned vertical heights for 3872x2592 sensor output */
    static const uint16_t desq_heights[5] = { 2592U, 1936U, 1728U, 1440U, 1296U };
    if (desq_idx > 4U) desq_idx = 0U;
    uint16_t dst_h = desq_heights[desq_idx];
    uint16_t cur_h = (g_b2y_active_h >= 240U && g_b2y_active_h <= 2592U) ? g_b2y_active_h : 2592U;
    if (desq_idx == 0U || dst_h >= cur_h) {
        if (h_out) *h_out = cur_h;
        return 1;
    }
    uint32_t src_h = cur_h;
    desqueeze_plane_inplace((uint8_t *)(uintptr_t)K10D_CAP_Y_BUF,  3872U, src_h, dst_h);
    desqueeze_plane_inplace((uint8_t *)(uintptr_t)K10D_CAP_CB_BUF, 1936U, src_h, dst_h);
    desqueeze_plane_inplace((uint8_t *)(uintptr_t)K10D_CAP_CR_BUF, 1936U, src_h, dst_h);
    g_b2y_active_h = dst_h;
    if (h_out) *h_out = dst_h;
    return 1;
}

/* Last capture pipeline diagnostics (.bss in SDRAM — never .data in NOR ROM!) */
static uint16_t g_last_jpg_ff6;
static uint16_t g_last_jpg_st402;
static uint32_t g_last_jpg_raw_sz;
static uint8_t  g_last_jpg_hdr[4];
static uint8_t  g_last_jpg_tail[2];
static char     g_last_jpg_err[96];

int k10d_prime_format_cap_diag(char *buf, size_t cap) {
    uint32_t ccd_va = k10d_shooting_get_ccd_buf();
    uint32_t c0 = 0U, c1 = 0U, r0 = 0U, r1 = 0U;
    uint32_t y_min = 255U, y_max = 0U, y_sum = 0U, y_cnt = 0U;
    if (ccd_va >= 0x80100000U && ccd_va < 0x8f000000U) {
        const volatile uint32_t *cp = (const volatile uint32_t *)(uintptr_t)ccd_va;
        c0 = cp[0]; c1 = cp[1];
    }
    if (g_prime_arena_base != 0U) {
        const volatile uint32_t *rp = (const volatile uint32_t *)(uintptr_t)K10D_CAP_RAW_BUF;
        r0 = rp[0]; r1 = rp[1];
        const volatile uint8_t *yp = (const volatile uint8_t *)(uintptr_t)K10D_CAP_Y_BUF;
        for (uint32_t i = 0U; i < 3872U * 64U; i += 64U) {
            uint8_t v = yp[i];
            if (v < y_min) y_min = v;
            if (v > y_max) y_max = v;
            y_sum += v;
            y_cnt++;
        }
    }
    uint32_t y_mean = y_cnt ? (y_sum / y_cnt) : 0U;
    return snprintf(buf, cap,
                    "CAP_DIAG: jpg_sz=%lu ff6=%04X st402=%04X hdr=%02X%02X%02X%02X tail=%02X%02X "
                    "Y[min=%lu max=%lu mean=%lu] RAW=%08lX/%08lX CCD=%08lX/%08lX",
                    (unsigned long)g_last_jpg_raw_sz,
                    (unsigned)g_last_jpg_ff6, (unsigned)g_last_jpg_st402,
                    (unsigned)g_last_jpg_hdr[0], (unsigned)g_last_jpg_hdr[1],
                    (unsigned)g_last_jpg_hdr[2], (unsigned)g_last_jpg_hdr[3],
                    (unsigned)g_last_jpg_tail[0], (unsigned)g_last_jpg_tail[1],
                    (unsigned long)y_min, (unsigned long)y_max, (unsigned long)y_mean,
                    (unsigned long)r0, (unsigned long)r1,
                    (unsigned long)c0, (unsigned long)c1);
}

/* ---- Stage 3: Hardware JPEG Encode (0x40030000) ---- */
static int prime_hw_jpeg_encode_planes(uint32_t y_va, uint32_t cb_va, uint32_t cr_va,
                                       uint16_t stride_y, uint16_t stride_c,
                                       uint16_t ew, uint16_t eh, int is_420,
                                       uint32_t dst_va, uint32_t max_bytes,
                                       uint8_t quality_idx, uint16_t dri_mcus,
                                       int allow_q_bump, uint8_t *used_q_out,
                                       uint32_t *raw_len_out, const char **err_out) {
    uint8_t sv_jpg = mmio_rd8(K10D_ICR_JPEG);
    mmio_wr8(K10D_ICR_JPEG, 0x1fU);

    uint8_t try_q = (quality_idx <= 2U) ? quality_idx : 0U;
    int jpg_ok = 0;
    uint16_t st402 = 0U, ff6 = 0U;
    uint32_t raw_sz = 0U;
    uint16_t dma_en  = is_420 ? 0x4100U : 0x4000U;
    uint8_t  sub_reg = is_420 ? 0x82U   : 0x81U;
    int max_attempts = allow_q_bump ? 3 : 1;
    for (int attempt = 0; attempt < max_attempts; attempt++) {
        mmio_wr16(0x40030f00U, 0x0000U);
        mmio_wr16(0x40030f20U, 0x0000U);
        mmio_wr8(0x4003000fU, 0x00U);
        mmio_wr16(0x40030402U, 0x00bcU);
        mmio_wr16(0x40030ff4U, 0x0000U);
        mmio_wr16(0x40030ff6U, 0xe000U);
        mmio_wr8(0x4003000eU, 0x00U);
        mmio_wr16(0x40030f04U, ew);
        mmio_wr16(0x40030f06U, eh);
        mmio_wr16(0x40030f02U, stride_y);
        mmio_wr16(0x40030f08U, stride_c);
        mmio_wr32(0x40030f10U, y_va & 0x3ffffff0U);
        mmio_wr32(0x40030f14U, cb_va & 0x3ffffff0U);
        mmio_wr32(0x40030f18U, cr_va & 0x3ffffff0U);
        mmio_wr32(0x40030f28U, dst_va & 0x3ffffff0U);
        mmio_wr16(0x40030f24U, (uint16_t)((max_bytes >> 9) & 0x7fffU));
        prime_jpeg_if_prepare(1);
        mmio_wr16(0x40030402U, 0x80bcU);
        mmio_wr8(0x40030001U, 0x80U);
        mmio_wr8(0x40030001U, 0x04U);
        mmio_wr8(0x40030000U, sub_reg);
        load_jpeg_huffman_tables();
        load_jpeg_quant_tables(try_q);
        mmio_wr8(0x40030005U, (uint8_t)(dri_mcus >> 8));
        mmio_wr8(0x40030006U, (uint8_t)(dri_mcus & 0xffU));
        mmio_wr8(0x40030007U, (uint8_t)(eh >> 8));
        mmio_wr8(0x40030008U, (uint8_t)(eh & 0xffU));
        mmio_wr8(0x40030009U, (uint8_t)(ew >> 8));
        mmio_wr8(0x4003000aU, (uint8_t)(ew & 0xffU));
        k10d_sdram_dma_barrier();
        mmio_wr16(0x40030f00U, dma_en);
        mmio_wr16(0x40030f20U, 0x4000U);
        mmio_wr8(0x40030001U, 0x01U);

        jpg_ok = wait_u16_mask(0x40030402U, 0x0080U, 1000U);
        k10d_sdram_dma_barrier();
        st402 = mmio_rd16(0x40030402U);
        ff6   = mmio_rd16(0x40030ff6U);
        raw_sz = ((uint32_t)mmio_rd8(0x4003000bU) << 16) |
                 ((uint32_t)mmio_rd8(0x4003000cU) << 8)  |
                 (uint32_t)mmio_rd8(0x4003000dU);
        mmio_wr16(0x40030402U, 0x00bcU);
        mmio_wr16(0x40030ff6U, 0xe000U);
        mmio_wr8(0x4003000fU, 0x00U);
        prime_jpeg_teardown();

        if (!jpg_ok) break;
        int overflow = ((ff6 & 0x2000U) != 0U) || (raw_sz > max_bytes - 1024U);
        if (!overflow || try_q >= 2U) break;
        try_q++;
    }
    mmio_wr8(K10D_ICR_JPEG, sv_jpg);

    const volatile uint8_t *jb = (const volatile uint8_t *)(uintptr_t)dst_va;
    g_last_jpg_ff6    = ff6;
    g_last_jpg_st402  = st402;
    g_last_jpg_raw_sz = raw_sz;
    g_last_jpg_hdr[0] = jb[0]; g_last_jpg_hdr[1] = jb[1];
    g_last_jpg_hdr[2] = jb[2]; g_last_jpg_hdr[3] = jb[3];
    if (raw_sz >= 2U && raw_sz <= max_bytes) {
        g_last_jpg_tail[0] = jb[raw_sz - 2U];
        g_last_jpg_tail[1] = jb[raw_sz - 1U];
    } else {
        g_last_jpg_tail[0] = 0U;
        g_last_jpg_tail[1] = 0U;
    }

    if (!jpg_ok) {
        snprintf(g_last_jpg_err, sizeof(g_last_jpg_err),
                 "JPEG timeout (st402=%04X ff6=%04X sz=%lu)",
                 (unsigned)st402, (unsigned)ff6, (unsigned long)raw_sz);
        if (err_out) *err_out = g_last_jpg_err;
        return 0;
    }
    if (raw_sz < 128U || raw_sz > max_bytes - 1024U ||
        g_last_jpg_hdr[0] != 0xffU || g_last_jpg_hdr[1] != 0xd8U) {
        snprintf(g_last_jpg_err, sizeof(g_last_jpg_err),
                 "JPEG bad stream (sz=%lu ff6=%04X hdr=%02X%02X)",
                 (unsigned long)raw_sz, (unsigned)ff6,
                 (unsigned)g_last_jpg_hdr[0], (unsigned)g_last_jpg_hdr[1]);
        if (err_out) *err_out = g_last_jpg_err;
        return 0;
    }
    if (used_q_out) *used_q_out = try_q;
    if (raw_len_out) *raw_len_out = raw_sz;
    return 1;
}

int k10d_prime_hw_jpeg_encode_420_buf(uint32_t y_va, uint32_t cb_va, uint32_t cr_va,
                                      uint16_t w, uint16_t h, uint8_t quality_idx,
                                      uint32_t dst_va, uint32_t max_bytes, uint32_t *out_len) {
    if (!y_va || !cb_va || !cr_va || !dst_va || !out_len || max_bytes < 4096U) return 0;
    return prime_hw_jpeg_encode_planes(y_va, cb_va, cr_va, w, (uint16_t)(w >> 1),
                                       w, h, 1, dst_va, max_bytes, quality_idx, 0U, 0,
                                       NULL, out_len, NULL);
}

int k10d_prime_stage_jpeg_encode(uint16_t out_w, uint16_t out_h, uint8_t quality_idx,
                                 uint32_t *raw_len_out, const char **err_out) {
    if (!k10d_prime_ensure_buffers()) {
        if (err_out) *err_out = "Pool 1 media buffer alloc failed";
        return 0;
    }
    const uint16_t b2y_w = (g_b2y_active_w >= 640U && g_b2y_active_w <= 3872U) ? g_b2y_active_w : 3872U;
    const uint16_t b2y_h = (g_b2y_active_h >= 240U && g_b2y_active_h <= 2592U) ? g_b2y_active_h : 2592U;
    uint16_t ew = (out_w >= 640U && out_w <= b2y_w) ? (uint16_t)(out_w & ~15U) : b2y_w;
    uint16_t eh = (out_h >= 240U && out_h <= b2y_h) ? (uint16_t)(out_h & ~7U)  : b2y_h;

    /* Slice #81: Real Milbeaut M-4 JPEG encoder is 1:1 (no built-in scaler), so passing
     * ew < b2y_w (e.g. 6M 3008x2000 or 2M 1824x1216) previously cropped the top-left corner!
     * Downscale the full frame cleanly via Hardware Dual-RESCON into idle JPG_FINAL scratch
     * (+0x2C00000..0x3C00000 = 16 MB; 3008x2000 4:2:2 = 11.47 MB) without touching CAP_Y/CB/CR! */
    if ((ew < b2y_w || eh < b2y_h) && (b2y_w & 15U) == 0U && (b2y_h & 1U) == 0U && (eh & 1U) == 0U) {
        uint32_t y_sz = ((uint32_t)ew * (uint32_t)eh + 255U) & ~255U;
        uint32_t c_sz = ((uint32_t)(ew >> 1) * (uint32_t)eh + 255U) & ~255U;
        if (y_sz + 2U * c_sz <= (15U * 1024U * 1024U)) {
            uint32_t sy_va  = g_prime_arena_base + K10D_PRIME_OFF_JPG_FINAL;
            uint32_t scb_va = sy_va  + y_sz;
            uint32_t scr_va = scb_va + c_sz;
            uint16_t sh0 = (uint16_t)(b2y_h >> 1), dh0 = (uint16_t)(eh >> 1);
            uint32_t soff = (uint32_t)b2y_w * (uint32_t)sh0;
            uint32_t doff = (uint32_t)ew    * (uint32_t)dh0;
            int r_ok = k10d_lab_rc_resize_dual(K10D_CAP_Y_BUF, sy_va,
                                               K10D_CAP_Y_BUF + soff, sy_va + doff,
                                               b2y_w, sh0, b2y_w,
                                               ew,    dh0, ew);
            if (r_ok) {
                r_ok = k10d_lab_rc_resize_dual(K10D_CAP_CB_BUF, scb_va,
                                               K10D_CAP_CR_BUF, scr_va,
                                               (uint16_t)(b2y_w >> 1), b2y_h, (uint16_t)(b2y_w >> 1),
                                               (uint16_t)(ew >> 1),    eh,    (uint16_t)(ew >> 1));
            }
            if (r_ok) {
                /* Cap raw output at 7.9 MB (< 0x2C00000 - 0x2401000) so bitstream never hits scratch */
                return prime_hw_jpeg_encode_planes(sy_va, scb_va, scr_va,
                                                   ew, (uint16_t)(ew >> 1), ew, eh, 0,
                                                   K10D_CAP_JPG_RAW, (7U * 1024U * 1024U + 900U * 1024U),
                                                   quality_idx, 0U, 1, NULL, raw_len_out, err_out);
            }
        }
    }

    return prime_hw_jpeg_encode_planes(K10D_CAP_Y_BUF, K10D_CAP_CB_BUF, K10D_CAP_CR_BUF,
                                       b2y_w, (uint16_t)(b2y_w >> 1), ew, eh, 0,
                                       K10D_CAP_JPG_RAW, K10D_JPG_MAX_BYTES,
                                       quality_idx, 0U, 1, NULL, raw_len_out, err_out);
}

/* ---- Slice #78: Full-Resolution Horizontal Anamorphic Desqueeze (up to 7744x2592 / 20.1 MP!) ----
 * Real-silicon verified on Body #2 (DA465C14): Milbeaut M-4 0x40030005..06 emits valid FF DD (DRI)
 * and exact FF D0..D7 restart markers per MCU row. Splits 3872x2592 into Left & Right halves,
 * horizontally upscales each with C1-continuous 4-tap Catmull-Rom (2px center guard -> zero seam!),
 * hardware-encodes each half with DRI = half_w / 16, and interleaves the 324 MCU rows straight to SD
 * with an embedded 640px EXIF IFD1 preview JPEG for instant on-camera playback! */
typedef struct {
    int16_t i0;
    int16_t w0, w1, w2, w3;
} desq_tap_t;

typedef struct {
    uint32_t off;
    uint32_t len;
} dri_row_t;

typedef struct {
    uint8_t             *buf;
    uint32_t             cap;
    uint32_t             pos;
    uint32_t             total;
    k10d_stream_write_fn cb;
    void                *ctx;
    int                  err;
} stream_wr_t;

static void swr_flush(stream_wr_t *sw) {
    if (sw->err || sw->pos == 0U) return;
    if (!sw->cb(sw->buf, sw->pos, sw->ctx)) sw->err = 1;
    else sw->total += sw->pos;
    sw->pos = 0U;
}

static void swr_write(stream_wr_t *sw, const uint8_t *src, uint32_t len) {
    if (sw->err || len == 0U) return;
    while (len > 0U && !sw->err) {
        uint32_t avail = sw->cap - sw->pos;
        uint32_t take = (len < avail) ? len : avail;
        memcpy(sw->buf + sw->pos, src, take);
        sw->pos += take;
        src += take;
        len -= take;
        if (sw->pos >= sw->cap) swr_flush(sw);
    }
}

static void swr_byte(stream_wr_t *sw, uint8_t b) {
    if (sw->err) return;
    sw->buf[sw->pos++] = b;
    if (sw->pos >= sw->cap) swr_flush(sw);
}

static inline uint8_t clamp_u8_i32(int32_t v) {
    if ((uint32_t)v > 255U) return (v < 0) ? 0U : 255U;
    return (uint8_t)v;
}

typedef struct {
    int16_t i0;
    int16_t w1; /* 0..128 */
} desq_lin_t;

static void build_catmull_cols(desq_tap_t *tbl, uint32_t full_src_w, uint32_t dst_w, int is_right,
                               int32_t *safe_lo_out, int32_t *safe_hi_out) {
    const uint32_t full_dst_w = dst_w * 2U;
    const int32_t  base_src   = is_right ? ((int32_t)(full_src_w >> 1) - 2) : 0;
    const int32_t  max_idx    = (int32_t)(full_src_w >> 1) + 1;
    int32_t safe_lo = (int32_t)dst_w;
    int32_t safe_hi = -1;
    for (uint32_t dx = 0U; dx < dst_w; dx++) {
        uint32_t gx = is_right ? (dst_w + dx) : dx;
        int32_t pos_q8 = (int32_t)((((uint64_t)(2U * gx + 1U) * (uint64_t)full_src_w * 128ULL) /
                                    (uint64_t)full_dst_w)) - 128;
        int32_t gi = pos_q8 >> 8;
        int32_t t  = pos_q8 & 255;
        if (pos_q8 < 0) { gi = 0; t = 0; }
        int32_t li = gi - base_src;
        if (li < 0) { li = 0; t = 0; }
        if (li > max_idx) { li = max_idx; t = 0; }
        int32_t t2 = (t * t) >> 8;
        int32_t t3 = (t2 * t) >> 8;
        int32_t w0 = (-t + 2 * t2 - t3) >> 2;
        int32_t w1 = (512 - 5 * t2 + 3 * t3) >> 2;
        int32_t w2 = (t + 4 * t2 - 3 * t3) >> 2;
        int32_t w3 = 128 - w0 - w1 - w2;
        tbl[dx].i0 = (int16_t)li;
        tbl[dx].w0 = (int16_t)w0;
        tbl[dx].w1 = (int16_t)w1;
        tbl[dx].w2 = (int16_t)w2;
        tbl[dx].w3 = (int16_t)w3;
        if (li >= 1 && li + 2 <= max_idx) {
            if ((int32_t)dx < safe_lo) safe_lo = (int32_t)dx;
            if ((int32_t)dx > safe_hi) safe_hi = (int32_t)dx;
        }
    }
    if (!is_right && safe_lo < 16) safe_lo = 16; /* keep dx 0..15 safely on head[16] */
    if (safe_lo_out) *safe_lo_out = safe_lo;
    if (safe_hi_out) *safe_hi_out = safe_hi;
}

static void build_linear_cols(desq_lin_t *tbl, uint32_t full_src_w, uint32_t dst_w, int is_right,
                              int32_t *safe_lo_out, int32_t *safe_hi_out) {
    const uint32_t full_dst_w = dst_w * 2U;
    const int32_t  base_src   = is_right ? ((int32_t)(full_src_w >> 1) - 2) : 0;
    const int32_t  max_idx    = (int32_t)(full_src_w >> 1) + 1;
    int32_t safe_lo = (int32_t)dst_w;
    int32_t safe_hi = -1;
    for (uint32_t dx = 0U; dx < dst_w; dx++) {
        uint32_t gx = is_right ? (dst_w + dx) : dx;
        int32_t pos_q8 = (int32_t)((((uint64_t)(2U * gx + 1U) * (uint64_t)full_src_w * 128ULL) /
                                    (uint64_t)full_dst_w)) - 128;
        int32_t gi = pos_q8 >> 8;
        int32_t t  = pos_q8 & 255;
        if (pos_q8 < 0) { gi = 0; t = 0; }
        int32_t li = gi - base_src;
        if (li < 0) { li = 0; t = 0; }
        if (li >= max_idx) { li = max_idx - 1; t = 256; }
        tbl[dx].i0 = (int16_t)li;
        tbl[dx].w1 = (int16_t)((t + 1) >> 1); /* 0..128 */
        if (li >= 0 && li + 1 <= max_idx) {
            if ((int32_t)dx < safe_lo) safe_lo = (int32_t)dx;
            if ((int32_t)dx > safe_hi) safe_hi = (int32_t)dx;
        }
    }
    if (!is_right && safe_lo < 16) safe_lo = 16;
    if (safe_lo_out) *safe_lo_out = safe_lo;
    if (safe_hi_out) *safe_hi_out = safe_hi;
}

static void upscale_row_catmull_gen(const uint8_t *src, int32_t src_len, uint8_t *dst,
                                    uint32_t dst_w, const desq_tap_t *tbl,
                                    int32_t safe_lo, int32_t safe_hi, int inplace) {
    const int32_t last = src_len - 1;
    uint8_t head[16];
    if (inplace) memcpy(head, src, 16U);

    for (int32_t dx = (int32_t)dst_w - 1; dx > safe_hi; dx--) {
        const desq_tap_t *c = &tbl[dx];
        int32_t i1 = c->i0;
        int32_t i0 = (i1 > 0) ? (i1 - 1) : 0;
        int32_t i2 = (i1 + 1 <= last) ? (i1 + 1) : last;
        int32_t i3 = (i1 + 2 <= last) ? (i1 + 2) : last;
        int32_t v = (int32_t)src[i0] * c->w0 + (int32_t)src[i1] * c->w1 +
                    (int32_t)src[i2] * c->w2 + (int32_t)src[i3] * c->w3;
        dst[dx] = clamp_u8_i32((v + 64) >> 7);
    }
    for (int32_t dx = safe_hi; dx >= safe_lo; dx--) {
        const desq_tap_t *c = &tbl[dx];
        const uint8_t *p = src + c->i0;
        int32_t v = (int32_t)p[-1] * c->w0 + (int32_t)p[0] * c->w1 +
                    (int32_t)p[1]  * c->w2 + (int32_t)p[2] * c->w3;
        dst[dx] = clamp_u8_i32((v + 64) >> 7);
    }
    const uint8_t *lsrc = inplace ? head : src;
    const int32_t  llast = inplace ? 15 : last;
    for (int32_t dx = safe_lo - 1; dx >= 0; dx--) {
        const desq_tap_t *c = &tbl[dx];
        int32_t i1 = c->i0;
        int32_t i0 = (i1 > 0) ? (i1 - 1) : 0;
        int32_t i2 = (i1 + 1 <= llast) ? (i1 + 1) : llast;
        int32_t i3 = (i1 + 2 <= llast) ? (i1 + 2) : llast;
        int32_t v = (int32_t)lsrc[i0] * c->w0 + (int32_t)lsrc[i1] * c->w1 +
                    (int32_t)lsrc[i2] * c->w2 + (int32_t)lsrc[i3] * c->w3;
        dst[dx] = clamp_u8_i32((v + 64) >> 7);
    }
}

static void upscale_row_linear_gen(const uint8_t *src, uint8_t *dst, uint32_t dst_w,
                                   const desq_lin_t *tbl, int32_t safe_lo, int inplace) {
    uint8_t head[16];
    if (inplace) memcpy(head, src, 16U);
    for (int32_t dx = (int32_t)dst_w - 1; dx >= safe_lo; dx--) {
        const desq_lin_t *c = &tbl[dx];
        const uint8_t *p = src + c->i0;
        int32_t s0 = (int32_t)p[0];
        dst[dx] = (uint8_t)(s0 + ((((int32_t)p[1] - s0) * (int32_t)c->w1 + 64) >> 7));
    }
    const uint8_t *lsrc = inplace ? head : src;
    for (int32_t dx = safe_lo - 1; dx >= 0; dx--) {
        const desq_lin_t *c = &tbl[dx];
        const uint8_t *p = lsrc + c->i0;
        int32_t s0 = (int32_t)p[0];
        dst[dx] = (uint8_t)(s0 + ((((int32_t)p[1] - s0) * (int32_t)c->w1 + 64) >> 7));
    }
}

/* Exact zero-multiply C1 Catmull-Rom 2.00x (t=0.25 & t=0.75, weights [-9,111,29,-3]/128):
 * Left half (is_right=0) runs in-place right-to-left with 8-byte head backup;
 * Right half (is_right=1) reads bk_row (with 2px left guard) into cap_row -> 0-LSB seam! */
static inline uint8_t cr2x_eval(int32_t s0, int32_t s1, int32_t s2, int32_t s3) {
    int32_t v = ((s1 << 7) - (s1 << 4) - s1)
              + ((s2 << 5) - (s2 << 1) - s2)
              - ((s0 << 3) + s0)
              - ((s3 << 1) + s3) + 64;
    return clamp_u8_i32(v >> 7);
}

static void upscale_row_catmull_2x(const uint8_t *src, uint8_t *dst, uint32_t half_src_w, int is_right) {
    if (!is_right) {
        uint8_t head[8];
        memcpy(head, src, 8U);
        int32_t k = (int32_t)half_src_w - 1;
        int32_t e = src[k + 2], d = src[k + 1], c = src[k], b = src[k - 1];
        for (; k >= 3; k--) {
            int32_t a = src[k - 2];
            dst[(k << 1) + 1] = cr2x_eval(b, c, d, e);
            dst[(k << 1)]     = cr2x_eval(d, c, b, a);
            e = d; d = c; c = b; b = a;
        }
        /* k = 2, 1, 0 from head[0..4] */
        dst[5] = cr2x_eval(head[1], head[2], head[3], head[4]);
        dst[4] = cr2x_eval(head[3], head[2], head[1], head[0]);
        dst[3] = cr2x_eval(head[0], head[1], head[2], head[3]);
        dst[2] = cr2x_eval(head[2], head[1], head[0], head[0]);
        dst[1] = cr2x_eval(head[0], head[0], head[1], head[2]);
        dst[0] = head[0];
    } else {
        /* src[j + 2] is sample k; interior j = 0 .. half_src_w - 3 has s-2 >= 0, s+2 <= half_src_w + 1 */
        const int32_t n_int = (int32_t)half_src_w - 2;
        int32_t a = src[0], b = src[1], c = src[2], d = src[3];
        for (int32_t j = 0; j < n_int; j++) {
            int32_t e = src[j + 4];
            dst[(j << 1)]     = cr2x_eval(d, c, b, a);
            dst[(j << 1) + 1] = cr2x_eval(b, c, d, e);
            a = b; b = c; c = d; d = e;
        }
        /* j = half_src_w - 2 (s = half_src_w): clamp right edge to d = src[half_src_w + 1] */
        int32_t j1 = n_int;
        dst[(j1 << 1)]     = cr2x_eval(d, c, b, a);
        dst[(j1 << 1) + 1] = cr2x_eval(b, c, d, d);
        /* j = half_src_w - 1 (s = half_src_w + 1) */
        int32_t j2 = n_int + 1;
        dst[(j2 << 1)]     = cr2x_eval(d, d, c, b);
        dst[(j2 << 1) + 1] = (uint8_t)d;
    }
}

static void upscale_row_linear_2x(const uint8_t *src, uint8_t *dst, uint32_t half_src_w, int is_right) {
    if (!is_right) {
        uint8_t head[4];
        memcpy(head, src, 4U);
        int32_t k = (int32_t)half_src_w - 1;
        int32_t d = src[k + 1], c = src[k];
        for (; k >= 2; k--) {
            int32_t b = src[k - 1];
            int32_t c3 = (c << 1) + c + 2;
            dst[(k << 1) + 1] = (uint8_t)((c3 + d) >> 2);
            dst[(k << 1)]     = (uint8_t)((c3 + b) >> 2);
            d = c; c = b;
        }
        dst[3] = (uint8_t)((head[1] * 3 + head[2] + 2) >> 2);
        dst[2] = (uint8_t)((head[1] * 3 + head[0] + 2) >> 2);
        dst[1] = (uint8_t)((head[0] * 3 + head[1] + 2) >> 2);
        dst[0] = head[0];
    } else {
        const int32_t n_int = (int32_t)half_src_w - 1;
        int32_t b = src[1], c = src[2];
        for (int32_t j = 0; j < n_int; j++) {
            int32_t d = src[j + 3];
            int32_t c3 = (c << 1) + c + 2;
            dst[(j << 1)]     = (uint8_t)((c3 + b) >> 2);
            dst[(j << 1) + 1] = (uint8_t)((c3 + d) >> 2);
            b = c; c = d;
        }
        dst[(n_int << 1)]     = (uint8_t)((c * 3 + b + 2) >> 2);
        dst[(n_int << 1) + 1] = (uint8_t)c;
    }
}

static uint32_t parse_dri_jpeg_rows(const uint8_t *jpg, uint32_t len,
                                    uint32_t *hdr_end_out, uint32_t *sof_w_off_out,
                                    dri_row_t *rows, uint32_t max_rows) {
    if (!jpg || len < 64U || jpg[0] != 0xffU || jpg[1] != 0xd8U) return 0U;
    uint32_t off = 2U;
    uint32_t sof_w_off = 0U;
    uint32_t ecs_start = 0U;
    while (off + 4U < len) {
        while (off < len && jpg[off] != 0xffU) off++;
        while (off < len && jpg[off] == 0xffU) off++;
        if (off >= len) break;
        uint8_t m = jpg[off++];
        if (m == 0xd9U) break;
        if (m >= 0xd0U && m <= 0xd8U) continue;
        if (off + 2U > len) break;
        uint16_t slen = (uint16_t)(((uint16_t)jpg[off] << 8) | jpg[off + 1U]);
        if (slen < 2U || off + slen > len) break;
        if ((m == 0xc0U || m == 0xc1U) && slen >= 11U) {
            sof_w_off = off + 5U;
        }
        off += slen;
        if (m == 0xdaU) { ecs_start = off; break; }
    }
    if (ecs_start == 0U || sof_w_off == 0U) return 0U;
    if (hdr_end_out) *hdr_end_out = ecs_start;
    if (sof_w_off_out) *sof_w_off_out = sof_w_off;

    uint32_t n = 0U;
    uint32_t seg_start = ecs_start;
    uint32_t i = ecs_start;
    while (i + 1U < len) {
        if (jpg[i] == 0xffU) {
            uint8_t b = jpg[i + 1U];
            if (b == 0x00U) { i += 2U; continue; }
            if (b >= 0xd0U && b <= 0xd7U) {
                if (n < max_rows) {
                    rows[n].off = seg_start;
                    rows[n].len = i - seg_start;
                }
                n++;
                i += 2U;
                seg_start = i;
                continue;
            }
            if (b == 0xd9U) {
                if (n < max_rows) {
                    rows[n].off = seg_start;
                    rows[n].len = i - seg_start;
                }
                n++;
                break;
            }
            if (b == 0xffU) { i++; continue; }
        }
        i++;
    }
    return n;
}

int k10d_prime_desqueeze_encode_and_stream(uint8_t desq_idx, uint8_t quality_idx,
                                           const k10d_capture_params_t *p,
                                           k10d_stream_write_fn write_cb, void *ctx,
                                           uint16_t *out_w_out, uint16_t *out_h_out,
                                           uint32_t *total_bytes_out, const char **err_out) {
    if (!k10d_prime_ensure_buffers() || !write_cb) {
        if (err_out) *err_out = "Pool 1 media buffer alloc failed";
        return 0;
    }
    static const uint16_t k_half_w[5]  = { 1936U, 2576U, 2912U, 3488U, 3872U };
    static const uint16_t k_thumb_h[5] = {  432U,  320U,  288U,  240U,  208U };
    if (desq_idx < 1U || desq_idx > 4U) {
        if (err_out) *err_out = "Invalid desq_idx";
        return 0;
    }

    const uint16_t src_w = 3872U;
    const uint16_t src_h = 2592U;
    const uint16_t half_w = k_half_w[desq_idx];
    const uint16_t thumb_h = k_thumb_h[desq_idx];
    const uint16_t dri_mcus = (uint16_t)(half_w >> 4);
    const uint32_t expect_rows = src_h >> 3; /* 324 4:2:2 MCU rows */

    uint8_t *cap_y  = (uint8_t *)(uintptr_t)K10D_CAP_Y_BUF;
    uint8_t *cap_cb = (uint8_t *)(uintptr_t)K10D_CAP_CB_BUF;
    uint8_t *cap_cr = (uint8_t *)(uintptr_t)K10D_CAP_CR_BUF;

    /* Phase 0: Crisp 640 x thumb_h desqueezed preview JPEG in DEINT_SCR (<= 58 KB) for EXIF IFD1 */
    uint8_t *th_y  = (uint8_t *)(uintptr_t)K10D_PLAY_ORIG_BUF;
    uint8_t *th_cb = th_y + 0x4b000U;
    uint8_t *th_cr = th_y + 0x5dc00U;
    uint16_t sx_y[640], sx_c[320];
    for (uint32_t tx = 0U; tx < 640U; tx++) {
        uint32_t sx = (tx * src_w + 320U) / 640U;
        sx_y[tx] = (uint16_t)((sx < src_w) ? sx : (src_w - 1U));
    }
    for (uint32_t cx = 0U; cx < 320U; cx++) {
        uint32_t scx = (cx * (src_w >> 1) + 160U) / 320U;
        sx_c[cx] = (uint16_t)((scx < (src_w >> 1)) ? scx : ((src_w >> 1) - 1U));
    }
    for (uint32_t ty = 0U; ty < thumb_h; ty++) {
        uint32_t sy = (ty * src_h + (thumb_h >> 1)) / thumb_h;
        if (sy >= src_h) sy = src_h - 1U;
        const uint8_t *srow_y = cap_y + sy * src_w;
        uint8_t       *drow_y = th_y  + ty * 640U;
        for (uint32_t tx = 0U; tx < 640U; tx++) drow_y[tx] = srow_y[sx_y[tx]];
        if ((ty & 1U) == 0U) {
            const uint8_t *srow_cb = cap_cb + sy * (src_w >> 1);
            const uint8_t *srow_cr = cap_cr + sy * (src_w >> 1);
            uint8_t *drow_cb = th_cb + (ty >> 1) * 320U;
            uint8_t *drow_cr = th_cr + (ty >> 1) * 320U;
            for (uint32_t cx = 0U; cx < 320U; cx++) {
                uint16_t scx = sx_c[cx];
                drow_cb[cx] = srow_cb[scx];
                drow_cr[cx] = srow_cr[scx];
            }
        }
    }
    uint32_t thumb_va = g_prime_arena_base + K10D_PRIME_OFF_DEINT_SCR;
    uint32_t thumb_sz = 0U;
    int has_thumb = prime_hw_jpeg_encode_planes((uint32_t)(uintptr_t)th_y,
                                                (uint32_t)(uintptr_t)th_cb,
                                                (uint32_t)(uintptr_t)th_cr,
                                                640U, 320U, 640U, thumb_h, 1,
                                                thumb_va, 60000U, 2U, 0U, 0, NULL, &thumb_sz, NULL);
    if (!has_thumb || thumb_sz > 58000U) { has_thumb = 0; thumb_sz = 0U; }

    /* Phase 1: Back up Right Half (with 2-pixel left guard) to arena + 0x3200000 (9.59 MB) */
    const uint32_t r_y_w = (src_w >> 1) + 2U; /* 1938 */
    const uint32_t r_c_w = (src_w >> 2) + 2U; /*  970 */
    uint8_t *bk_y  = (uint8_t *)(uintptr_t)(g_prime_arena_base + 0x3200000U);
    uint8_t *bk_cb = bk_y  + (uint32_t)src_h * r_y_w;
    uint8_t *bk_cr = bk_cb + (uint32_t)src_h * r_c_w;
    for (uint32_t y = 0U; y < src_h; y++) {
        memcpy(bk_y  + y * r_y_w, cap_y  + y * src_w + ((src_w >> 1) - 2U), r_y_w);
        memcpy(bk_cb + y * r_c_w, cap_cb + y * (src_w >> 1) + ((src_w >> 2) - 2U), r_c_w);
        memcpy(bk_cr + y * r_c_w, cap_cr + y * (src_w >> 1) + ((src_w >> 2) - 2U), r_c_w);
    }

    desq_tap_t *taps = (desq_tap_t *)(uintptr_t)(g_prime_arena_base + K10D_PRIME_OFF_DEINT_SCR + 0x10000U);
    desq_lin_t *ltap = (desq_lin_t *)(uintptr_t)(g_prime_arena_base + K10D_PRIME_OFF_DEINT_SCR + 0x20000U);

    /* Phase 2: Upscale Left Half IN-PLACE + HW JPEG DRI Encode into arena + 0x2400000 (max 11.5 MB) */
    if (desq_idx == 4U) {
        for (uint32_t y = 0U; y < src_h; y++) {
            if ((y & 255U) == 255U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            uint8_t *row = cap_y + y * src_w;
            upscale_row_catmull_2x(row, row, src_w >> 1, 0);
        }
        for (uint32_t y = 0U; y < src_h; y++) {
            if ((y & 255U) == 255U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            uint8_t *rcb = cap_cb + y * (src_w >> 1);
            uint8_t *rcr = cap_cr + y * (src_w >> 1);
            upscale_row_linear_2x(rcb, rcb, src_w >> 2, 0);
            upscale_row_linear_2x(rcr, rcr, src_w >> 2, 0);
        }
    } else {
        int32_t slo = 0, shi = 0, cslo = 0;
        build_catmull_cols(taps, src_w, half_w, 0, &slo, &shi);
        for (uint32_t y = 0U; y < src_h; y++) {
            if ((y & 255U) == 255U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            uint8_t *row = cap_y + y * src_w;
            upscale_row_catmull_gen(row, (int32_t)r_y_w, row, half_w, taps, slo, shi, 1);
        }
        build_linear_cols(ltap, src_w >> 1, half_w >> 1, 0, &cslo, NULL);
        for (uint32_t y = 0U; y < src_h; y++) {
            if ((y & 255U) == 255U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            uint8_t *rcb = cap_cb + y * (src_w >> 1);
            uint8_t *rcr = cap_cr + y * (src_w >> 1);
            upscale_row_linear_gen(rcb, rcb, half_w >> 1, ltap, cslo, 1);
            upscale_row_linear_gen(rcr, rcr, half_w >> 1, ltap, cslo, 1);
        }
    }
    g_cap_ycbcr_valid = 0U;

    const uint32_t left_va = g_prime_arena_base + 0x2400000U;
    uint32_t left_sz = 0U;
    uint8_t  used_q  = quality_idx;
    if (!prime_hw_jpeg_encode_planes(K10D_CAP_Y_BUF, K10D_CAP_CB_BUF, K10D_CAP_CR_BUF,
                                     src_w, src_w >> 1, half_w, src_h, 0,
                                     left_va, 11U * 1024U * 1024U + 512U * 1024U,
                                     quality_idx, dri_mcus, 1, &used_q, &left_sz, err_out)) {
        return 0;
    }

    /* Phase 3: Upscale Right Half from backup -> CAP_Y/CB/CR + HW JPEG DRI Encode (same used_q!) */
    if (desq_idx == 4U) {
        for (uint32_t y = 0U; y < src_h; y++) {
            if ((y & 255U) == 255U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            upscale_row_catmull_2x(bk_y + y * r_y_w, cap_y + y * src_w, src_w >> 1, 1);
        }
        for (uint32_t y = 0U; y < src_h; y++) {
            if ((y & 255U) == 255U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            upscale_row_linear_2x(bk_cb + y * r_c_w, cap_cb + y * (src_w >> 1), src_w >> 2, 1);
            upscale_row_linear_2x(bk_cr + y * r_c_w, cap_cr + y * (src_w >> 1), src_w >> 2, 1);
        }
    } else {
        int32_t slo = 0, shi = 0, cslo = 0;
        build_catmull_cols(taps, src_w, half_w, 1, &slo, &shi);
        for (uint32_t y = 0U; y < src_h; y++) {
            if ((y & 255U) == 255U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            upscale_row_catmull_gen(bk_y + y * r_y_w, (int32_t)r_y_w, cap_y + y * src_w, half_w, taps, slo, shi, 0);
        }
        build_linear_cols(ltap, src_w >> 1, half_w >> 1, 1, &cslo, NULL);
        for (uint32_t y = 0U; y < src_h; y++) {
            if ((y & 255U) == 255U && k10d_rtos_dispatch_legal()) check_kernel_call_success_10459fea(1U);
            upscale_row_linear_gen(bk_cb + y * r_c_w, cap_cb + y * (src_w >> 1), half_w >> 1, ltap, cslo, 0);
            upscale_row_linear_gen(bk_cr + y * r_c_w, cap_cr + y * (src_w >> 1), half_w >> 1, ltap, cslo, 0);
        }
    }

    uint32_t right_va = (left_va + left_sz + 4095U) & ~4095U;
    uint32_t region_end = g_prime_arena_base + 0x3c00000U;
    uint32_t right_max = (region_end > right_va + 65536U) ? (region_end - right_va) : 0U;
    if (right_max > K10D_JPG_MAX_BYTES) right_max = K10D_JPG_MAX_BYTES;
    if (right_max < 256U * 1024U) {
        if (err_out) *err_out = "Desqueeze right JPEG arena exhausted";
        return 0;
    }
    uint32_t right_sz = 0U;
    if (!prime_hw_jpeg_encode_planes(K10D_CAP_Y_BUF, K10D_CAP_CB_BUF, K10D_CAP_CR_BUF,
                                     src_w, src_w >> 1, half_w, src_h, 0,
                                     right_va, right_max,
                                     used_q, dri_mcus, 0, NULL, &right_sz, err_out)) {
        return 0;
    }

    /* Phase 4: Scan 324 DRI MCU rows per half & stream stitched 2*half_w x 2592 JPEG */
    const uint8_t *l_jpg = (const uint8_t *)(uintptr_t)left_va;
    const uint8_t *r_jpg = (const uint8_t *)(uintptr_t)right_va;
    dri_row_t *l_rows = (dri_row_t *)(uintptr_t)(g_prime_arena_base + K10D_PRIME_OFF_DEINT_SCR + 0x30000U);
    dri_row_t *r_rows = l_rows + 384U;
    uint32_t l_hdr_end = 0U, l_sof_w_off = 0U, r_hdr_end = 0U, r_sof_w_off = 0U;
    uint32_t nl = parse_dri_jpeg_rows(l_jpg, left_sz,  &l_hdr_end, &l_sof_w_off, l_rows, 384U);
    uint32_t nr = parse_dri_jpeg_rows(r_jpg, right_sz, &r_hdr_end, &r_sof_w_off, r_rows, 384U);

    stream_wr_t sw;
    sw.buf   = (uint8_t *)(uintptr_t)K10D_PLAY_ORIG_BUF;
    sw.cap   = 65536U;
    sw.pos   = 0U;
    sw.total = 0U;
    sw.cb    = write_cb;
    sw.ctx   = ctx;
    sw.err   = 0;

    uint8_t *app1_buf = (uint8_t *)(uintptr_t)(K10D_PLAY_ORIG_BUF + 65536U);
    uint32_t app1_total = build_exif_app1(app1_buf, 65536U, p,
                                          has_thumb ? (const uint8_t *)(uintptr_t)thumb_va : NULL,
                                          thumb_sz, 0U);

    if (nl == expect_rows && nr == expect_rows &&
        l_hdr_end >= 20U && l_hdr_end <= 2048U &&
        l_hdr_end == r_hdr_end && memcmp(l_jpg, r_jpg, l_hdr_end) == 0) {
        uint16_t full_w = (uint16_t)(half_w * 2U);
        uint8_t hdr_copy[2048];
        memcpy(hdr_copy, l_jpg, l_hdr_end);
        hdr_copy[l_sof_w_off]      = (uint8_t)(full_w >> 8);
        hdr_copy[l_sof_w_off + 1U] = (uint8_t)(full_w & 0xffU);

        swr_byte(&sw, 0xffU); swr_byte(&sw, 0xd8U);
        if (app1_total > 0U) swr_write(&sw, app1_buf, app1_total);
        swr_write(&sw, hdr_copy + 2U, l_hdr_end - 2U);

        uint8_t rst_seq = 0U;
        for (uint32_t r = 0U; r < expect_rows && !sw.err; r++) {
            swr_write(&sw, l_jpg + l_rows[r].off, l_rows[r].len);
            swr_byte(&sw, 0xffU); swr_byte(&sw, (uint8_t)(0xd0U + (rst_seq & 7U)));
            rst_seq++;
            swr_write(&sw, r_jpg + r_rows[r].off, r_rows[r].len);
            if (r + 1U < expect_rows) {
                swr_byte(&sw, 0xffU); swr_byte(&sw, (uint8_t)(0xd0U + (rst_seq & 7U)));
                rst_seq++;
            }
        }
        swr_byte(&sw, 0xffU); swr_byte(&sw, 0xd9U);
        swr_flush(&sw);
        if (out_w_out) *out_w_out = full_w;
        if (out_h_out) *out_h_out = src_h;
    } else {
        swr_byte(&sw, 0xffU); swr_byte(&sw, 0xd8U);
        if (app1_total > 0U) swr_write(&sw, app1_buf, app1_total);
        swr_write(&sw, l_jpg + 2U, left_sz - 2U);
        swr_flush(&sw);
        if (out_w_out) *out_w_out = half_w;
        if (out_h_out) *out_h_out = src_h;
    }

    if (sw.err) {
        if (err_out) *err_out = "SD write error during desqueeze JPEG stream";
        return 0;
    }
    if (has_thumb) {
        g_last_final_jpg_ptr = (const uint8_t *)(uintptr_t)thumb_va;
        g_last_final_jpg_len = thumb_sz;
    }
    if (total_bytes_out) *total_bytes_out = sw.total;
    return 1;
}

/* ---- Stage 4: EXIF 2.21 APP1 Packaging ---- */
int k10d_prime_stage_package_exif(uint32_t raw_len, const k10d_capture_params_t *p,
                                  const uint8_t **out_buf, uint32_t *out_len,
                                  const char **err_out) {
    if (!k10d_prime_ensure_buffers()) {
        if (err_out) *err_out = "Pool 1 media buffer alloc failed";
        return 0;
    }
    uint8_t *raw_jpg = (uint8_t *)(uintptr_t)K10D_CAP_JPG_RAW;
    const uint8_t *start = NULL;
    uint32_t final_sz = 0U;

    /* Embed a crisp 320x208 (~8-14 KB) EXIF IFD1 JPEG thumbnail inside APP1 when K10D_CAP_Y/CB/CR
     * is live in SDRAM (~4 ms HW encode!) so gallery cold load drops from ~660 ms -> ~30 ms! */
    if (g_cap_ycbcr_valid && raw_len >= 4U && raw_jpg[0] == 0xffU && raw_jpg[1] == 0xd8U) {
        uint32_t sw = (g_b2y_active_w >= 320U && g_b2y_active_w <= 3872U) ? g_b2y_active_w : 3872U;
        uint32_t sh = (g_b2y_active_h >= 208U && g_b2y_active_h <= 2592U) ? g_b2y_active_h : 2592U;
        const uint16_t tw = 320U, th = 208U;
        const uint8_t *sy  = (const uint8_t *)(uintptr_t)K10D_CAP_Y_BUF;
        const uint8_t *scb = (const uint8_t *)(uintptr_t)K10D_CAP_CB_BUF;
        const uint8_t *scr = (const uint8_t *)(uintptr_t)K10D_CAP_CR_BUF;
        uint8_t *dy  = (uint8_t *)(uintptr_t)K10D_DEINT_SCR_BUF;
        uint8_t *dcb = dy + (size_t)tw * th;
        uint8_t *dcr = dcb + (size_t)(tw >> 1) * (th >> 1);
        uint32_t step_x = (sw << 16) / tw;
        uint32_t step_y = (sh << 16) / th;
        uint16_t sx_y[320];
        uint32_t acc = 0U;
        for (uint16_t x = 0; x < tw; x++, acc += step_x) sx_y[x] = (uint16_t)(acc >> 16);
        acc = 0U;
        for (uint16_t y = 0; y < th; y++, acc += step_y) {
            const uint8_t *sr = sy + (size_t)(acc >> 16) * sw;
            uint8_t *dr = dy + (size_t)y * tw;
            for (uint16_t x = 0; x < tw; x++) dr[x] = sr[sx_y[x]];
        }
        uint32_t cw = sw >> 1;
        uint32_t step_cx = (cw << 16) / (tw >> 1);
        uint32_t step_cy = (sh << 16) / (th >> 1);
        uint16_t sx_c[160];
        acc = 0U;
        for (uint16_t x = 0; x < (tw >> 1); x++, acc += step_cx) sx_c[x] = (uint16_t)(acc >> 16);
        acc = 0U;
        for (uint16_t y = 0; y < (th >> 1); y++, acc += step_cy) {
            size_t roff = (size_t)(acc >> 16) * cw;
            const uint8_t *scbr = scb + roff;
            const uint8_t *scrr = scr + roff;
            uint8_t *dcbr = dcb + (size_t)y * (tw >> 1);
            uint8_t *dcrr = dcr + (size_t)y * (tw >> 1);
            for (uint16_t x = 0; x < (tw >> 1); x++) {
                uint16_t sx = sx_c[x];
                dcbr[x] = scbr[sx];
                dcrr[x] = scrr[sx];
            }
        }
        uint32_t th_len = 0U;
        uint8_t *th_jpg  = (uint8_t *)(uintptr_t)K10D_PLAY_ORIG_BUF;
        uint8_t *app1_buf = (uint8_t *)(uintptr_t)(K10D_PLAY_ORIG_BUF + 65536U);
        if (k10d_prime_hw_jpeg_encode_420_buf((uint32_t)(uintptr_t)dy, (uint32_t)(uintptr_t)dcb,
                                              (uint32_t)(uintptr_t)dcr, tw, th, 2U,
                                              (uint32_t)(uintptr_t)th_jpg, 48000U, &th_len) &&
            th_len >= 512U && th_len <= 48000U) {
            uint32_t app1_total = build_exif_app1(app1_buf, 64000U, p, th_jpg, th_len, 16U);
            if (app1_total > 0U && app1_total <= 65000U) {
                uint8_t *st_p = raw_jpg - app1_total;
                st_p[0] = 0xffU; st_p[1] = 0xd8U;
                memcpy(st_p + 2U, app1_buf, app1_total);
                start = st_p;
                final_sz = raw_len + app1_total;
            }
        }
    }

    if (final_sz == 0U || !start) {
        final_sz = package_jpeg_with_exif_ex(raw_jpg, raw_len, p, NULL, &start);
    }
    if (final_sz == 0U || !start) {
        if (err_out) *err_out = "EXIF JPEG packaging failed";
        return 0;
    }
    g_last_final_jpg_ptr = start;
    g_last_final_jpg_len = final_sz;
    if (out_buf) *out_buf = start;
    if (out_len) *out_len = final_sz;
    return 1;
}

const uint8_t *k10d_prime_get_raw_buf(uint32_t *len_out) {
    if (!k10d_prime_ensure_buffers()) {
        if (len_out) *len_out = 0U;
        return NULL;
    }
    if (len_out) *len_out = (3936U * 2624U * 3U) / 2U; /* 15,492,096 B */
    return (const uint8_t *)(uintptr_t)K10D_CAP_RAW_BUF;
}

uint8_t *k10d_prime_get_raw_buf_mut(uint32_t *len_out) {
    if (!k10d_prime_ensure_buffers()) {
        if (len_out) *len_out = 0U;
        return NULL;
    }
    if (len_out) *len_out = (3936U * 2624U * 3U) / 2U; /* 15,492,096 B */
    return (uint8_t *)(uintptr_t)K10D_CAP_RAW_BUF;
}

int k10d_prime_get_ycbcr_planes(uint8_t **y_out, uint8_t **cb_out, uint8_t **cr_out,
                                uint16_t *w_out, uint16_t *h_out) {
    if (!k10d_prime_ensure_buffers()) return 0;
    if (y_out)  *y_out  = (uint8_t *)(uintptr_t)K10D_CAP_Y_BUF;
    if (cb_out) *cb_out = (uint8_t *)(uintptr_t)K10D_CAP_CB_BUF;
    if (cr_out) *cr_out = (uint8_t *)(uintptr_t)K10D_CAP_CR_BUF;
    if (w_out)  *w_out  = (g_b2y_active_w >= 640U && g_b2y_active_w <= 3872U) ? g_b2y_active_w : 3872U;
    if (h_out)  *h_out  = (g_b2y_active_h >= 240U && g_b2y_active_h <= 2592U) ? g_b2y_active_h : 2592U;
    return 1;
}

const uint8_t *k10d_prime_get_raw_jpg_buf(void) {
    if (!k10d_prime_ensure_buffers()) return NULL;
    return (const uint8_t *)(uintptr_t)K10D_CAP_JPG_RAW;
}

/* Build a 1536-byte Big-Endian Adobe DNG 1.1+ (or uncompressed TIFF-EP PEF) header.
 * All IFD entries are strictly sorted in ascending tag order per TIFF 6.0 / DNG / EXIF 2.3 spec.
 * When preview_jpg_len > 0, appends IFD1 pointing to the embedded JPEG preview at
 * offset 1536 and places the 12-bit RAW strip right after it (512-byte aligned). */
uint32_t k10d_prime_build_raw_header(const k10d_capture_params_t *p, int is_dng,
                                     uint32_t preview_jpg_len,
                                     uint16_t preview_w, uint16_t preview_h,
                                     uint8_t hdr_buf[1536], uint32_t *raw_bytes_out) {
    const uint32_t raw_w = 3936U;
    const uint32_t raw_h = 2624U;
    const uint32_t raw_bytes = (raw_w * raw_h * 3U) / 2U; /* 15,492,096 B */
    const uint32_t prev_padded = (preview_jpg_len > 0U) ? ((preview_jpg_len + 511U) & ~511U) : 0U;
    const uint32_t strip_off = 1536U + prev_padded;
    if (raw_bytes_out) *raw_bytes_out = raw_bytes;

    memset(hdr_buf, 0, 1536U);
    hdr_buf[0] = 'M'; hdr_buf[1] = 'M';
    wr_be16(hdr_buf + 2U, 0x002aU);
    wr_be32(hdr_buf + 4U, 8U); /* IFD0 at offset 8 */

    const uint8_t desq_idx = (p && p->desq_idx <= 4U) ? p->desq_idx : 0U;
    const uint16_t has_dscale = (is_dng && desq_idx > 0U) ? 1U : 0U;
    const uint16_t has_artist = (s_exif_artist[0] != '\0') ? 1U : 0U;
    const uint16_t has_lens   = (p && p->lens_model && p->lens_model[0] != '\0') ? 1U : 0U;
    const uint16_t max_ap_x10 = (p && p->max_ap_x10 > 0U) ? p->max_ap_x10 : 0U;
    const uint16_t has_maxap  = (max_ap_x10 > 0U) ? 1U : 0U;
    const uint32_t fl_mm      = (p && p->focal_mm) ? p->focal_mm : 58U;
    const uint32_t fl_min     = (p && p->focal_min_mm) ? (uint32_t)p->focal_min_mm : fl_mm;
    const uint32_t fl_max     = (p && p->focal_max_mm) ? (uint32_t)p->focal_max_mm : fl_mm;
    const uint16_t fl_35mm    = (uint16_t)((fl_mm * 3U + 1U) / 2U); /* Pentax K10D 1.5x APS-C */
    const int32_t  ev_thirds  = p ? (int32_t)p->ev_bias_thirds : 0;
    const uint16_t n_ifd0     = (uint16_t)((is_dng ? (30U + has_dscale) : 20U) + has_artist);
    /* ExifIFD: 829a, 829d, 8827, 9000, 9003, 9204, [9205], 920a, a405, [a432], [a434] */
    const uint16_t n_exif     = (uint16_t)(8U + (has_maxap ? 2U : 0U) + has_lens);
    const uint32_t ifd0_off   = 8U;
    const uint32_t exif_off   = ifd0_off + 2U + (uint32_t)n_ifd0 * 12U + 4U;
    const uint32_t ifd1_off   = exif_off + 2U + (uint32_t)n_exif * 12U + 4U;
    /* Optional IFD1 (embedded JPEG preview): 11 entries = 2 + 11*12 + 4 = 138 bytes */
    exif_wr_t w;
    w.tiff = hdr_buf;
    w.data_pos = ifd1_off + ((preview_jpg_len > 0U) ? (2U + 11U * 12U + 4U) : 0U);
    w.data_cap = 1536U;

    const char *desc = (p && p->description && p->description[0]) ? p->description : "PENTAX K10D RAW";
    const char *dt   = (p && p->datetime && p->datetime[0]) ? p->datetime : "2026:01:01 12:00:00";
    uint32_t c_desc, c_make, c_model, c_sw, c_dt, c_artist = 0U, c_lens = 0U, c_umod = 0U;
    uint32_t o_desc   = exif_add_ascii_max(&w, desc, 63U, &c_desc);
    uint32_t o_make   = exif_add_ascii(&w, "PENTAX Corporation", &c_make);
    uint32_t o_model  = exif_add_ascii(&w, "PENTAX K10D", &c_model);
    uint32_t o_sw     = exif_add_ascii(&w, "K10D PentH4X 1.90", &c_sw);
    uint32_t o_dt     = exif_add_ascii_max(&w, dt, 20U, &c_dt);
    uint32_t o_artist = has_artist ? exif_add_ascii_max(&w, s_exif_artist, 39U, &c_artist) : 0U;
    uint32_t o_lens   = has_lens   ? exif_add_ascii_max(&w, p->lens_model, 48U, &c_lens) : 0U;
    uint32_t o_exp    = exif_add_rat(&w, (p && p->exp_num) ? p->exp_num : 1U, (p && p->exp_den) ? p->exp_den : 250U);
    uint32_t o_fnum   = exif_add_rat(&w, (p && p->fnum_num) ? p->fnum_num : 28U, (p && p->fnum_den) ? p->fnum_den : 10U);
    uint32_t o_ev     = exif_add_srat(&w, ev_thirds, 3);
    uint32_t o_maxap  = has_maxap ? exif_add_rat(&w, exif_apex_x100_from_fnum_x10(max_ap_x10), 100U) : 0U;
    uint32_t o_focal  = exif_add_rat(&w, fl_mm * 10U, 10U);
    uint32_t o_lspec  = 0U;
    if (has_maxap) {
        o_lspec = w.data_pos;
        exif_add_rat(&w, fl_min, 1U);
        exif_add_rat(&w, fl_max, 1U);
        exif_add_rat(&w, (uint32_t)max_ap_x10, 10U);
        exif_add_rat(&w, (uint32_t)max_ap_x10, 10U);
    }

    uint32_t o_bps = 0U;
    if (preview_jpg_len > 0U) {
        o_bps = w.data_pos;
        wr_be16(w.tiff + o_bps,      8U);
        wr_be16(w.tiff + o_bps + 2U, 8U);
        wr_be16(w.tiff + o_bps + 4U, 8U);
        w.data_pos += 6U;
    }

    uint32_t o_umod = 0, o_cm1 = 0, o_asn = 0, o_dscale = 0;
    if (is_dng) {
        o_umod = exif_add_ascii(&w, "PENTAX K10D", &c_umod);
        /* Authentic Pentax K10D D65 ColorMatrix1 (XYZ->Cam, Adobe/dcraw table, /10000) */
        static const int32_t cm1[9] = {
             9566, -2863,  -803,
            -7170, 15172,  2112,
             -818,   803,  9705
        };
        o_cm1 = w.data_pos;
        for (int i = 0; i < 9; i++) exif_add_srat(&w, cm1[i], 10000);
        o_asn = w.data_pos;
        exif_add_rat(&w, 10000U, 16400U); /* R neutral */
        exif_add_rat(&w, 10000U, 10000U); /* G neutral */
        exif_add_rat(&w, 10000U, 11250U); /* B neutral */
        if (has_dscale) {
            static const uint32_t dscale_num[5] = { 1U, 4U, 3U, 9U, 2U };
            static const uint32_t dscale_den[5] = { 1U, 3U, 2U, 5U, 1U };
            o_dscale = w.data_pos;
            exif_add_rat(&w, dscale_num[desq_idx], dscale_den[desq_idx]); /* DefaultScaleH */
            exif_add_rat(&w, 1U, 1U);                                     /* DefaultScaleV */
        }
    }

    /* Write IFD0 in strictly ascending tag order */
    uint8_t *e = hdr_buf + ifd0_off;
    wr_be16(e, n_ifd0); e += 2U;
    exif_entry(e, 0x00feU, 4U, 1U, 0U);                         e += 12U; /* NewSubfileType = full res */
    exif_entry(e, 0x0100U, 4U, 1U, raw_w);                      e += 12U; /* ImageWidth = 3936 */
    exif_entry(e, 0x0101U, 4U, 1U, raw_h);                      e += 12U; /* ImageLength = 2624 */
    exif_entry(e, 0x0102U, 3U, 1U, 12U << 16);                  e += 12U; /* BitsPerSample = 12 */
    exif_entry(e, 0x0103U, 3U, 1U, 1U << 16);                   e += 12U; /* Compression = Uncompressed */
    exif_entry(e, 0x0106U, 3U, 1U, 32803U << 16);               e += 12U; /* Photometric = CFA */
    exif_entry(e, 0x010eU, 2U, c_desc, o_desc);                 e += 12U; /* ImageDescription */
    exif_entry(e, 0x010fU, 2U, c_make, o_make);                 e += 12U; /* Make */
    exif_entry(e, 0x0110U, 2U, c_model, o_model);               e += 12U; /* Model */
    exif_entry(e, 0x0111U, 4U, 1U, strip_off);                  e += 12U; /* StripOffsets = 1024 */
    exif_entry(e, 0x0112U, 3U, 1U, 1U << 16);                   e += 12U; /* Orientation = Normal */
    exif_entry(e, 0x0115U, 3U, 1U, 1U << 16);                   e += 12U; /* SamplesPerPixel = 1 */
    exif_entry(e, 0x0116U, 4U, 1U, raw_h);                      e += 12U; /* RowsPerStrip = 2624 */
    exif_entry(e, 0x0117U, 4U, 1U, raw_bytes);                  e += 12U; /* StripByteCounts = 15492096 */
    exif_entry(e, 0x011cU, 3U, 1U, 1U << 16);                   e += 12U; /* PlanarConfiguration = Chunky */
    exif_entry(e, 0x0131U, 2U, c_sw, o_sw);                     e += 12U; /* Software */
    exif_entry(e, 0x0132U, 2U, c_dt, o_dt);                     e += 12U; /* DateTime */
    if (has_artist) {
        exif_entry(e, 0x013bU, 2U, c_artist, o_artist);         e += 12U; /* Artist */
    }
    exif_entry(e, 0x828dU, 3U, 2U, (2U << 16) | 2U);            e += 12U; /* CFARepeatPatternDim = 2x2 */
    exif_entry(e, 0x828eU, 1U, 4U, 0x00010102U);                e += 12U; /* CFAPattern = R,G,G,B */
    exif_entry(e, 0x8769U, 4U, 1U, exif_off);                   e += 12U; /* ExifIFD */
    if (is_dng) {
        exif_entry(e, 0xc612U, 1U, 4U, 0x01010000U);            e += 12U; /* DNGVersion 1.1.0.0 */
        exif_entry(e, 0xc613U, 1U, 4U, 0x01010000U);            e += 12U; /* DNGBackwardVersion 1.1.0.0 */
        exif_entry(e, 0xc614U, 2U, c_umod, o_umod);             e += 12U; /* UniqueCameraModel */
        exif_entry(e, 0xc61aU, 3U, 1U, 0U);                     e += 12U; /* BlackLevel = 0 */
        exif_entry(e, 0xc61dU, 4U, 1U, 4095U);                  e += 12U; /* WhiteLevel = 4095 */
        if (has_dscale) {
            exif_entry(e, 0xc61eU, 5U, 2U, o_dscale);           e += 12U; /* DefaultScale (anamorphic desqueeze) */
        }
        exif_entry(e, 0xc61fU, 3U, 2U, (32U << 16) | 16U);      e += 12U; /* DefaultCropOrigin = 32,16 */
        exif_entry(e, 0xc620U, 3U, 2U, (3872U << 16) | 2592U);  e += 12U; /* DefaultCropSize = 3872x2592 */
        exif_entry(e, 0xc621U, 10U, 9U, o_cm1);                 e += 12U; /* ColorMatrix1 */
        exif_entry(e, 0xc628U, 5U, 3U, o_asn);                  e += 12U; /* AsShotNeutral */
        exif_entry(e, 0xc65aU, 3U, 1U, 21U << 16);              e += 12U; /* CalibrationIlluminant1 = D65 */
    }
    wr_be32(e, (preview_jpg_len > 0U) ? ifd1_off : 0U); /* next IFD = IFD1 preview (or 0) */

    /* Write ExifIFD (EXIF 2.30, strictly ascending tag order) */
    e = hdr_buf + exif_off;
    wr_be16(e, n_exif); e += 2U;
    exif_entry(e, 0x829aU, 5U, 1U, o_exp);   e += 12U;
    exif_entry(e, 0x829dU, 5U, 1U, o_fnum);  e += 12U;
    exif_entry(e, 0x8827U, 3U, 1U, ((uint32_t)((p && p->iso) ? p->iso : 200U)) << 16); e += 12U;
    exif_entry(e, 0x9000U, 7U, 4U, 0x30323330U); e += 12U; /* ExifVersion 0230 */
    exif_entry(e, 0x9003U, 2U, c_dt, o_dt);  e += 12U;
    exif_entry(e, 0x9204U, 10U, 1U, o_ev);   e += 12U; /* ExposureBiasValue */
    if (has_maxap) {
        exif_entry(e, 0x9205U, 5U, 1U, o_maxap); e += 12U; /* MaxApertureValue (APEX) */
    }
    exif_entry(e, 0x920aU, 5U, 1U, o_focal); e += 12U;
    exif_entry(e, 0xa405U, 3U, 1U, ((uint32_t)fl_35mm) << 16); e += 12U; /* FocalLengthIn35mmFormat */
    if (has_maxap) {
        exif_entry(e, 0xa432U, 5U, 4U, o_lspec); e += 12U; /* EXIF 2.3 LensSpecification */
    }
    if (has_lens) {
        exif_entry(e, 0xa434U, 2U, c_lens, o_lens); e += 12U; /* EXIF 2.3 LensModel */
    }
    wr_be32(e, 0U);

    /* Write IFD1 (embedded JPEG preview at offset 1536, 11 entries strictly ascending) */
    if (preview_jpg_len > 0U) {
        uint32_t pw = (preview_w > 0U) ? (uint32_t)preview_w : 1824U;
        uint32_t ph = (preview_h > 0U) ? (uint32_t)preview_h : 1216U;
        e = hdr_buf + ifd1_off;
        wr_be16(e, 11U); e += 2U;
        exif_entry(e, 0x00feU, 4U, 1U, 1U);                e += 12U; /* NewSubfileType = reduced-res preview */
        exif_entry(e, 0x0100U, 4U, 1U, pw);                e += 12U; /* ImageWidth */
        exif_entry(e, 0x0101U, 4U, 1U, ph);                e += 12U; /* ImageLength */
        exif_entry(e, 0x0102U, 3U, 3U, o_bps);             e += 12U; /* BitsPerSample = 8,8,8 */
        exif_entry(e, 0x0103U, 3U, 1U, 6U << 16);          e += 12U; /* Compression = JPEG (EXIF/PEF) */
        exif_entry(e, 0x0106U, 3U, 1U, 6U << 16);          e += 12U; /* Photometric = YCbCr */
        exif_entry(e, 0x0115U, 3U, 1U, 3U << 16);          e += 12U; /* SamplesPerPixel = 3 */
        exif_entry(e, 0x011cU, 3U, 1U, 1U << 16);          e += 12U; /* PlanarConfiguration = Chunky */
        exif_entry(e, 0x0201U, 4U, 1U, 1536U);             e += 12U; /* JPEGInterchangeFormat */
        exif_entry(e, 0x0202U, 4U, 1U, preview_jpg_len);   e += 12U; /* JPEGInterchangeFormatLength */
        exif_entry(e, 0x0212U, 3U, 2U, (2U << 16) | 1U);   e += 12U; /* YCbCrSubSampling = 2,1 (4:2:2) */
        wr_be32(e, 0U);
    }

    return 1536U;
}

/* ---- Convenience Full Pipeline (Stages 1..4) ---- */
int k10d_prime_capture_jpeg(const k10d_capture_params_t *p,
                            const uint8_t **out_buf, uint32_t *out_len,
                            const char **err_out) {
    uint32_t raw_sz = 0U;
    if (!k10d_prime_stage_deint(NULL, NULL, NULL, err_out)) return 0;
    if (!k10d_prime_stage_b2y(p->wb_mode, 0, 0, NULL, NULL, err_out)) return 0;
    if (!k10d_prime_stage_jpeg_encode(p->out_w, p->out_h, p->quality_idx, &raw_sz, err_out)) return 0;
    return k10d_prime_stage_package_exif(raw_sz, p, out_buf, out_len, err_out);
}

/* ---- Encode Hardware Layer A (640x480 YCbCr420) -> Standard EXIF JPEG ---- */
int k10d_prime_encode_layer_a_jpeg(const k10d_capture_params_t *p,
                                   const uint8_t **out_buf, uint32_t *out_len,
                                   const char **err_out) {
    if (!k10d_prime_ensure_buffers()) {
        if (err_out) *err_out = "Pool 1 media buffer alloc failed";
        return 0;
    }
    uint8_t sv_jpg = mmio_rd8(K10D_ICR_JPEG);
    mmio_wr8(K10D_ICR_JPEG, 0x1fU);
    mmio_wr16(0x40030f00U, 0x0100U);    /* DMA disabled, encode 4:2:0 */
    mmio_wr16(0x40030f20U, 0x0000U);
    mmio_wr8(0x4003000fU, 0x00U);
    mmio_wr16(0x40030402U, 0x00bcU);
    mmio_wr16(0x40030ff4U, 0x0000U);
    mmio_wr16(0x40030ff6U, 0xe000U);
    mmio_wr8(0x4003000eU, 0x00U);
    mmio_wr16(0x40030f04U, 640U);
    mmio_wr16(0x40030f06U, 480U);
    mmio_wr16(0x40030f02U, 640U);
    mmio_wr16(0x40030f08U, 320U);
    mmio_wr32(0x40030f10U, K10D_LAYER_A_BASE & 0x3ffffff0U);
    mmio_wr32(0x40030f14U, (K10D_LAYER_A_BASE + K10D_FB_CB_OFF) & 0x3ffffff0U);
    mmio_wr32(0x40030f18U, (K10D_LAYER_A_BASE + K10D_FB_CR_OFF) & 0x3ffffff0U);
    mmio_wr32(0x40030f28U, K10D_CAP_JPG_RAW & 0x3ffffff0U);
    mmio_wr16(0x40030f24U, (uint16_t)((K10D_JPG_MAX_BYTES >> 9) & 0x7fffU));
    prime_jpeg_if_prepare(1);
    mmio_wr16(0x40030402U, 0x80bcU);    /* Enable JPEG DONE bit 15 (en402=0x8000) on real silicon */
    mmio_wr8(0x40030001U, 0x80U);
    mmio_wr8(0x40030001U, 0x04U);
    mmio_wr8(0x40030000U, 0x82U);       /* bit7=en, Encode mode, YCbCr 4:2:0 (matches Layer A!) */
    load_jpeg_huffman_tables();
    load_jpeg_quant_tables(p ? p->quality_idx : 0U);
    mmio_wr8(0x40030005U, 0x00U);       /* DRI = 0 */
    mmio_wr8(0x40030006U, 0x00U);
    mmio_wr8(0x40030007U, (uint8_t)(480U >> 8));
    mmio_wr8(0x40030008U, (uint8_t)(480U & 0xffU));
    mmio_wr8(0x40030009U, (uint8_t)(640U >> 8));
    mmio_wr8(0x4003000aU, (uint8_t)(640U & 0xffU));
    k10d_sdram_dma_barrier();
    mmio_wr16(0x40030f00U, 0x4100U);    /* Enable JPEG DMA (encode 4:2:0) */
    mmio_wr16(0x40030f20U, 0x4000U);
    mmio_wr8(0x40030001U, 0x01U);

    int ok = wait_u16_mask(0x40030402U, 0x0080U, 600U);
    k10d_sdram_dma_barrier();
    /* CRITICAL (verified live on K10D silicon): prime_jpeg_teardown() soft-resets the JPEG
     * core and zeroes 0x4003000b..0d! Must read raw_sz BEFORE teardown! */
    uint32_t raw_sz = ((uint32_t)mmio_rd8(0x4003000bU) << 16) |
                      ((uint32_t)mmio_rd8(0x4003000cU) << 8)  |
                      (uint32_t)mmio_rd8(0x4003000dU);
    mmio_wr16(0x40030402U, 0x00bcU);
    mmio_wr16(0x40030ff6U, 0xe000U);
    mmio_wr8(0x4003000fU, 0x00U);
    prime_jpeg_teardown();
    mmio_wr8(K10D_ICR_JPEG, sv_jpg);
    if (!ok) {
        if (err_out) *err_out = "PRIME JPEG encode inactive (need FRN_CAP_MODEL=1)";
        return 0;
    }

    if (raw_sz < 128U || raw_sz > K10D_JPG_MAX_BYTES - 1024U) {
        if (err_out) *err_out = "PRIME JPEG bad byte count";
        return 0;
    }

    k10d_capture_params_t def;
    memset(&def, 0, sizeof(def));
    const k10d_capture_params_t *pp = p ? p : &def;
    const uint8_t *start = NULL;
    uint32_t final_sz = package_jpeg_with_exif_ex((uint8_t *)(uintptr_t)K10D_CAP_JPG_RAW,
                                                  raw_sz, pp, NULL, &start);
    if (final_sz == 0U || !start) {
        if (err_out) *err_out = "EXIF packaging failed";
        return 0;
    }
    *out_buf = start;
    *out_len = final_sz;
    return 1;
}

/* ---- Fast Direct-from-CCD Electronic-Shutter Live View Renderer (Layer A 640x480 YUV420) ---- */
extern uint32_t k10d_uptime_ms_low(void);

/* 256-entry sRGB gamma LUT in .rodata (0 B NOR .data): maps (linear_12bit >> 4) -> 0..255 */
static const uint8_t s_lv_srgb[256] = {
      0, 13, 22, 28, 34, 38, 42, 46, 50, 53, 56, 59, 61, 64, 66, 69,
     71, 73, 75, 77, 79, 81, 83, 85, 86, 88, 90, 92, 93, 95, 96, 98,
     99,101,102,104,105,106,108,109,110,112,113,114,115,117,118,119,
    120,121,122,124,125,126,127,128,129,130,131,132,133,134,135,136,
    137,138,139,140,141,142,143,144,145,146,147,148,149,150,151,152,
    152,153,154,155,156,157,158,158,159,160,161,162,162,163,164,165,
    166,166,167,168,169,169,170,171,172,172,173,174,175,175,176,177,
    177,178,179,179,180,181,181,182,183,183,184,185,185,186,187,187,
    188,189,189,190,191,191,192,192,193,194,194,195,195,196,197,197,
    198,198,199,200,200,201,201,202,202,203,204,204,205,205,206,206,
    207,207,208,208,209,210,210,211,211,212,212,213,213,214,214,215,
    215,216,216,217,217,218,218,219,219,220,220,221,221,222,222,223,
    223,224,224,225,225,226,226,227,227,228,228,228,229,229,230,230,
    231,231,232,232,233,233,234,234,234,235,235,236,236,237,237,238,
    238,238,239,239,240,240,241,241,241,242,242,243,243,244,244,244,
    245,245,246,246,247,247,247,248,248,249,249,249,250,250,251,255
};

static inline uint8_t lv_gamma(int32_t v) {
    if (v <= 0) return 0U;
    int32_t idx = v >> 4;
    if (idx >= 255) return 255U;
    return s_lv_srgb[idx];
}

static inline uint8_t lv_clamp8(int32_t v) {
    if (v < 0) return 0U;
    if (v > 255) return 255U;
    return (uint8_t)v;
}

static uint8_t s_lv_lut_r[512];
static uint8_t s_lv_lut_g[512];
static uint8_t s_lv_lut_b[512];

static inline uint8_t lv_rd_f1_g(const uint8_t *p, uint32_t sh, const uint8_t *lut_g) {
    uint32_t idx = (((uint32_t)p[0] << 4) | ((uint32_t)p[1] >> 4)) >> sh;
    return lut_g[(idx > 511U) ? 511U : idx];
}

static inline uint8_t lv_rd_f0_g(const uint8_t *p, uint32_t sh, const uint8_t *lut_g) {
    uint32_t idx = ((((uint32_t)p[1] & 0x0fU) << 8) | (uint32_t)p[2]) >> sh;
    return lut_g[(idx > 511U) ? 511U : idx];
}

int k10d_liveview_render_raw(int mode, int zoom, int pan_x, int pan_y, int gain_ev,
                             k10d_lv_stats_t *st_out) {
    uint32_t t0 = k10d_uptime_ms_low();
    const int is_mono = (mode == 1);
    const int do_peak = (mode == 1 || mode == 2);

    uint32_t raw_addr = 0U;
    uint16_t rw = 0U, rh = 0U;
    uint16_t lv_lines = (zoom || !is_mono) ? 976U : k10d_lv_fast_lines();
    /* In Fast MONO+PK Fit (lv_lines=480, 2-word sub_0f4), Field 1 (Pass 1, odd rows -> Gb Green)
     * integrates cleanly above the NuCORE OB clamp (+3.9x brighter, 0 shadow crush, ob=1, 22ms deint)!
     * On stock 976L mono (Zoom / non-B1 fallback), Pass 0 (even rows -> Gr) cuts deint in half (47ms). */
    const int is_fast_f1 = (is_mono && lv_lines == 480U) ? 1 : 0;
    const int pass_mask  = is_fast_f1 ? 2 : (is_mono ? 1 : 3);
    if (!k10d_prime_stage_deint_passes(pass_mask, lv_lines, &raw_addr, &rw, &rh, NULL)) {
        return 0;
    }
    k10d_sdram_dma_barrier();
    const uint8_t *raw = (const uint8_t *)(uintptr_t)raw_addr;
    const uint32_t is_fast_w = (rw == 1920U) ? 1U : 0U;
    const uint32_t stride = ((uint32_t)rw * 3U) / 2U; /* 2880 (480L) or 5904 (976L) */

    /* 1. Sample true bottom OB (rows 2616..2623) across 16 horizontal quads */
    uint32_t ob_r = 0U, ob_gr = 0U, ob_gb = 0U, ob_b = 0U, ob_n = 0U;
    const uint32_t ob_x0   = is_fast_w ? 64U  : 128U;
    const uint32_t ob_x1   = is_fast_w ? 896U : 1792U;
    const uint32_t ob_step = is_fast_w ? 52U  : 104U;
    for (uint32_t ry = 2616U; ry < 2624U; ry += 2U) {
        const uint8_t *re = raw + ry * stride;
        const uint8_t *ro = re + stride;
        for (uint32_t qx = ob_x0; qx < ob_x1; qx += ob_step) {
            const uint8_t *pe = re + qx * 3U;
            if (is_fast_f1) {
                const uint8_t *po = ro + qx * 3U;
                ob_gr += ((uint32_t)po[0] << 4) | ((uint32_t)po[1] >> 4); /* Field-1 Gb */
            } else {
                ob_gr += (((uint32_t)pe[1] & 0x0fU) << 8) | (uint32_t)pe[2];
            }
            if (!is_mono) {
                const uint8_t *po = ro + qx * 3U;
                ob_r  += ((uint32_t)pe[0] << 4) | ((uint32_t)pe[1] >> 4);
                ob_gb += ((uint32_t)po[0] << 4) | ((uint32_t)po[1] >> 4);
                ob_b  += (((uint32_t)po[1] & 0x0fU) << 8) | (uint32_t)po[2];
            }
            ob_n++;
        }
    }
    int32_t br  = ob_n ? (int32_t)(ob_r  / ob_n) : 0;
    int32_t bgr = ob_n ? (int32_t)(ob_gr / ob_n) : 0;
    int32_t bgb = ob_n ? (int32_t)(ob_gb / ob_n) : 0;
    int32_t bb  = ob_n ? (int32_t)(ob_b  / ob_n) : 0;
    /* Real K10D optical black pedestal is 0..100 ADU (up to ~280 at ISO 12800); guard synthetic borders */
    if (br  > 384) br  = 0;
    if (bgr > 384) bgr = 0;
    if (bgb > 384) bgb = 0;
    if (bb  > 384) bb  = 0;

    /* 2. Sample 12x8 active grid -> live Field 1 / Field 0 exposure ratio, auto brightness & peak */
    uint32_t sum_gr_all = 0U, n_all = 0U, max_raw_any = 0U;
    uint32_t sum_gr_ov  = 0U, sum_gb_ov = 0U, n_ov = 0U;
    const uint32_t gx0   = is_fast_w ? 64U : 140U;
    const uint32_t gstep = is_fast_w ? 72U : 144U;
    for (uint32_t gy = 0U; gy < 8U; gy++) {
        uint32_t ry = (200U + gy * 300U) & ~1U;
        const uint8_t *re = raw + ry * stride;
        const uint8_t *ro = re + stride;
        for (uint32_t gx = 0U; gx < 12U; gx++) {
            uint32_t qx = gx0 + gx * gstep;
            const uint8_t *pe = re + qx * 3U;
            uint32_t raw_gr;
            if (is_fast_f1) {
                const uint8_t *po = ro + qx * 3U;
                raw_gr = ((uint32_t)po[0] << 4) | ((uint32_t)po[1] >> 4); /* Field-1 Gb */
            } else {
                raw_gr = (((uint32_t)pe[1] & 0x0fU) << 8) | (uint32_t)pe[2];
            }
            if (raw_gr > max_raw_any) max_raw_any = raw_gr;
            int32_t gr = (int32_t)raw_gr - bgr;
            if (gr < 0) gr = 0;
            sum_gr_all += (uint32_t)gr;
            n_all++;
            if (!is_mono) {
                const uint8_t *po = ro + qx * 3U;
                uint32_t raw_r = ((uint32_t)pe[0] << 4) | ((uint32_t)pe[1] >> 4);
                uint32_t raw_b = (((uint32_t)po[1] & 0x0fU) << 8) | (uint32_t)po[2];
                if (raw_r > max_raw_any) max_raw_any = raw_r;
                if (raw_b > max_raw_any) max_raw_any = raw_b;
                int32_t gb = (int32_t)(((uint32_t)po[0] << 4) | ((uint32_t)po[1] >> 4)) - bgb;
                if (gb < 0) gb = 0;
                if (gr >= 16 && gr <= 1400 && gb >= 16 && gb <= 3400) {
                    sum_gr_ov += (uint32_t)gr;
                    sum_gb_ov += (uint32_t)gb;
                    n_ov++;
                }
            }
        }
    }
    uint32_t mean_gr = n_all ? (sum_gr_all / n_all) : 128U;
    uint32_t f1_inv_q8 = 256U;
    uint32_t f1_ratio_x100 = 100U;
    if (!is_mono && n_ov >= 4U && sum_gb_ov > 64U && sum_gr_ov > 16U) {
        f1_inv_q8 = (sum_gr_ov << 8) / sum_gb_ov;
        if (f1_inv_q8 < 8U) f1_inv_q8 = 8U;
        if (f1_inv_q8 > 512U) f1_inv_q8 = 512U;
        f1_ratio_x100 = (sum_gb_ov * 100U) / sum_gr_ov;
    }

    /* Brightness display gain (Q8): auto targets mean_gr -> ~620 ADU (up to 16x for pitch-dark rooms);
     * manual gain_ev adjusts +/-0.5 EV on top. */
    uint32_t disp_gain_q8 = (mean_gr > 4U) ? ((620U << 8) / mean_gr) : 4096U;
    if (disp_gain_q8 < 64U) disp_gain_q8 = 64U;
    if (disp_gain_q8 > 4096U) disp_gain_q8 = 4096U;
    if (gain_ev > 0) {
        for (int k = 0; k < gain_ev && k < 8; k++) disp_gain_q8 = (disp_gain_q8 * 362U) >> 8;
    } else if (gain_ev < 0) {
        for (int k = 0; k < -gain_ev && k < 6; k++) disp_gain_q8 = (disp_gain_q8 * 181U) >> 8;
    }
    if (disp_gain_q8 < 64U) disp_gain_q8 = 64U;
    if (disp_gain_q8 > 4096U) disp_gain_q8 = 4096U;

    const uint32_t gr_mul_q8 = disp_gain_q8;
    const uint32_t r_mul_q8  = (disp_gain_q8 * 422U) >> 8;
    const uint32_t b_mul_q8  = (((disp_gain_q8 * f1_inv_q8) >> 8) * 371U) >> 8;

    /* Adaptive 512-entry WB+gamma LUTs sized to scene peak (full 12-bit shadow precision in dim rooms,
     * full 0..4095 dynamic range in bright scenes, 0 inner-loop multiplies!). */
    uint32_t sh = (max_raw_any <= 480U) ? 0U : ((max_raw_any <= 960U) ? 1U : ((max_raw_any <= 1920U) ? 2U : 3U));
    for (uint32_t i = 0U; i < 512U; i++) {
        int32_t v = (int32_t)(i << sh);
        int32_t dg = v - bgr; if (dg < 0) dg = 0;
        s_lv_lut_g[i] = lv_gamma((dg * (int32_t)gr_mul_q8) >> 8);
        if (!is_mono) {
            int32_t dr = v - br; if (dr < 0) dr = 0;
            int32_t db = v - bb; if (db < 0) db = 0;
            s_lv_lut_r[i] = lv_gamma((dr * (int32_t)r_mul_q8) >> 8);
            s_lv_lut_b[i] = lv_gamma((db * (int32_t)b_mul_q8) >> 8);
        }
    }

    uint8_t *dst_y  = (uint8_t *)(uintptr_t)k10d_lvgl_get_layer_a_draw_fb();
    uint8_t *dst_cb = dst_y + K10D_FB_CB_OFF;
    uint8_t *dst_cr = dst_y + K10D_FB_CR_OFF;

    /* Clean dark letterbox bars behind top (0..25) and bottom (454..479) frosted HUD strips */
    memset(dst_y, 16, 26U * 640U);
    memset(dst_y + 454U * 640U, 16, 26U * 640U);
    if (is_mono) {
        memset(dst_cb, 128, 240U * 320U);
        memset(dst_cr, 128, 240U * 320U);
    } else {
        memset(dst_cb, 128, 13U * 320U);
        memset(dst_cb + 227U * 320U, 128, 13U * 320U);
        memset(dst_cr, 128, 13U * 320U);
        memset(dst_cr + 227U * 320U, 128, 13U * 320U);
    }

    uint32_t bins[16];
    memset(bins, 0, sizeof(bins));
    uint32_t sharp_acc = 0U, sharp_n = 0U;

    /* Unified crisp 320x214 -> 640x428 renderer for BOTH Fit (4x sharper than old 160x107!)
     * and 1:1 Focus Loupe, with aligned u16 Y writes, 1:1 chroma grid, and native-sensor-pixel
     * AA-matched 2-row corroborated focus peaking (rejects BOTH blurry bokeh ramps AND ISO 12800 shot noise!).
     * On 480L fast-TG (rw==1920), active pixels end at quad 927 (white OB starts at quad 930), so we
     * span quads 4..923 via zero-divide 23/8 step (7x9B + 1x6B = 69B per 8 cols -> 920 active quads!). */
    uint32_t qx0, qy0, step_bytes, step_rows;
    const uint32_t fast_trim = (!zoom && is_fast_w) ? 1U : 0U;
    if (!zoom) {
        qx0        = is_fast_w ? 4U : 16U;
        qy0        = 12U;
        step_bytes = is_fast_w ? (3U * 3U) : (6U * 3U);
        step_rows  = 12U;                               /* 214 * 12 = 2568 rows across 2624 */
    } else {
        if (pan_x < -100) pan_x = -100; else if (pan_x > 100) pan_x = 100;
        if (pan_y < -100) pan_y = -100; else if (pan_y > 100) pan_y = 100;
        qx0        = 8U + (uint32_t)(((1928 - 320) * (pan_x + 100)) / 200);
        qy0        = 8U + (uint32_t)(((1292 - 214) * (pan_y + 100)) / 200);
        step_bytes = 3U;                                /* 1:1 native Bayer quad step */
        step_rows  = 2U;
    }

    /* Native-sensor-pixel peaking tap offsets (strictly in-bounds for 480L Fit, 976L Fit, and 1:1 Zoom):
     * - hx_b: +/-1 quad (3B = 4 native px) on 480L 2x-H-binned; +/-2 quads (6B = 4 native px) on 976L
     * - hy_b: +/-2 same-color green rows (4 * stride = 4 native px) matched to ICX493AQA AA filter + lens PSF
     * - r1_b: +1 same-color green row (2 * stride) for 2-row H-Laplacian corroboration
     * - c1_b: +1 same-color green quad (+3B) for 2-col V-Laplacian corroboration */
    const uint32_t hx_b = is_fast_w ? 3U : 6U;
    const uint32_t hy_b = stride * 4U;
    const uint32_t r1_b = stride * 2U;
    const uint32_t row_off = is_fast_f1 ? 1U : 0U;

    /* Fast 16x12 live noise-floor estimator over non-clipped pixels (16 <= yc <= 240):
     * ignoring crushed shadows (<16) and clipped highlights (>240) prevents dark rooms with >50%
     * black background from collapsing med_lap to 0 at ISO 6400-12800! (Verified on live Body #1.) */
    uint8_t nbins[64];
    memset(nbins, 0, sizeof(nbins));
    const uint8_t *lut_g = s_lv_lut_g;
    uint32_t n_valid = 0U;
    for (uint32_t ny = 0U; ny < 12U; ny++) {
        uint32_t ry = qy0 * 2U + (10U + ny * 16U) * step_rows + row_off;
        const uint8_t *rptr = raw + ry * stride + qx0 * 3U;
        for (uint32_t nx = 0U; nx < 16U; nx++) {
            uint32_t qx = 10U + nx * 19U;
            uint32_t qoff = fast_trim ? ((qx >> 3) * 69U + (qx & 7U) * 9U) : (qx * step_bytes);
            const uint8_t *p = rptr + qoff;
            uint32_t yc = is_fast_f1 ? lv_rd_f1_g(p, sh, lut_g) : lv_rd_f0_g(p, sh, lut_g);
            if (yc < 16U || yc > 240U) continue;
            uint32_t yl = is_fast_f1 ? lv_rd_f1_g(p - hx_b, sh, lut_g) : lv_rd_f0_g(p - hx_b, sh, lut_g);
            uint32_t yr = is_fast_f1 ? lv_rd_f1_g(p + hx_b, sh, lut_g) : lv_rd_f0_g(p + hx_b, sh, lut_g);
            int32_t lap = 2 * (int32_t)yc - (int32_t)yl - (int32_t)yr;
            if (lap < 0) lap = -lap;
            if (lap > 63) lap = 63;
            nbins[lap]++;
            n_valid++;
        }
    }
    uint32_t med_lap = 0U, med_acc = 0U, half_n = (n_valid + 1U) >> 1;
    if (half_n > 0U) {
        for (uint32_t b = 0U; b < 64U; b++) {
            med_acc += nbins[b];
            if (med_acc >= half_n) { med_lap = b; break; }
        }
    }
    int32_t peak_thr = (int32_t)med_lap * 4 + 22;
    if (peak_thr < 38) peak_thr = 38;
    if (peak_thr > 112) peak_thr = 112;

    uint8_t prev_y[320];
    memset(prev_y, 0, sizeof(prev_y));

    if (is_mono) {
        /* Register-tight MONO+PEAK fast path with split H/V adaptive-gated native 2-row Laplacian.
         * Pre-gating with zero-cost |dx| > (t_px>>1) (H) and |dyy| > (t_px>>1) (V) skips ~87-95% of
         * uncached FR60 SDRAM reads (2.4x faster on live Body #1 silicon!) with zero false bokeh/snow. */
        for (uint32_t qy = 0U; qy < 214U; qy++) {
            if (qy == 107U) check_kernel_call_success_10459fea(1U);
            uint32_t ry = qy0 * 2U + qy * step_rows + row_off;
            const uint8_t *pe = raw + ry * stride + qx0 * 3U;

            uint32_t dy = 26U + qy * 2U;
            uint16_t *y0 = (uint16_t *)(void *)(dst_y + dy * 640U);
            uint16_t *y1 = y0 + 320U;
            uint8_t  *cbrow = dst_cb + (13U + qy) * 320U;
            uint8_t  *crrow = dst_cr + (13U + qy) * 320U;

            const int in_roi_y = (qy >= 54U && qy < 160U);
            const int peak_y_ok = (qy >= 2U && qy < 212U);
            int32_t left_y = 0;

            for (uint32_t qx = 0U; qx < 320U; qx++) {
                const uint8_t *p = pe;
                pe += fast_trim ? (((qx & 7U) == 7U) ? 6U : 9U) : step_bytes;
                uint32_t yv = is_fast_f1 ? lv_rd_f1_g(p, sh, lut_g) : lv_rd_f0_g(p, sh, lut_g);
                bins[yv >> 4]++;

                int32_t dx = (int32_t)yv - left_y;
                if (dx < 0) dx = -dx;
                int32_t dyy = (int32_t)yv - (int32_t)prev_y[qx];
                if (dyy < 0) dyy = -dyy;
                left_y = (int32_t)yv;
                prev_y[qx] = (uint8_t)yv;

                int peaked = 0;
                const int in_roi = (in_roi_y && qx >= 80U && qx < 240U);
                if (peak_y_ok && qx >= 2U && qx < 318U && (do_peak || in_roi)) {
                    /* Shadow-gamma noise guard: sRGB gamma is ~4x steeper below y=64 */
                    int32_t t_px = (yv < 64U) ? (peak_thr + ((64 - (int32_t)yv) >> 1)) : peak_thr;
                    int32_t gate = (t_px >> 1);
                    if (dx > gate || dyy > gate) {
                        int32_t hp = 0;
                        if (dx > gate) {
                            int32_t yl = is_fast_f1 ? (int32_t)lv_rd_f1_g(p - hx_b, sh, lut_g) : (int32_t)lv_rd_f0_g(p - hx_b, sh, lut_g);
                            int32_t yr = is_fast_f1 ? (int32_t)lv_rd_f1_g(p + hx_b, sh, lut_g) : (int32_t)lv_rd_f0_g(p + hx_b, sh, lut_g);
                            int32_t l0 = 2 * (int32_t)yv - yl - yr;
                            int32_t al0 = (l0 < 0) ? -l0 : l0;
                            if (al0 > t_px) {
                                const uint8_t *pr = p + r1_b;
                                int32_t rc = is_fast_f1 ? (int32_t)lv_rd_f1_g(pr, sh, lut_g)        : (int32_t)lv_rd_f0_g(pr, sh, lut_g);
                                int32_t rl = is_fast_f1 ? (int32_t)lv_rd_f1_g(pr - hx_b, sh, lut_g) : (int32_t)lv_rd_f0_g(pr - hx_b, sh, lut_g);
                                int32_t rr = is_fast_f1 ? (int32_t)lv_rd_f1_g(pr + hx_b, sh, lut_g) : (int32_t)lv_rd_f0_g(pr + hx_b, sh, lut_g);
                                int32_t l1 = 2 * rc - rl - rr;
                                if ((l0 > 0 && l1 > 0) || (l0 < 0 && l1 < 0)) {
                                    int32_t al1 = (l1 < 0) ? -l1 : l1;
                                    int32_t h = (al0 < al1) ? al0 : al1;
                                    if (h > t_px) { peaked = 1; hp = h; }
                                }
                            }
                        }
                        if (!peaked && dyy > gate) {
                            int32_t yu = is_fast_f1 ? (int32_t)lv_rd_f1_g(p - hy_b, sh, lut_g) : (int32_t)lv_rd_f0_g(p - hy_b, sh, lut_g);
                            int32_t yd = is_fast_f1 ? (int32_t)lv_rd_f1_g(p + hy_b, sh, lut_g) : (int32_t)lv_rd_f0_g(p + hy_b, sh, lut_g);
                            int32_t v0 = 2 * (int32_t)yv - yu - yd;
                            int32_t av0 = (v0 < 0) ? -v0 : v0;
                            if (av0 > t_px) {
                                const uint8_t *pc = p + 3U;
                                int32_t cc = is_fast_f1 ? (int32_t)lv_rd_f1_g(pc, sh, lut_g)        : (int32_t)lv_rd_f0_g(pc, sh, lut_g);
                                int32_t cu = is_fast_f1 ? (int32_t)lv_rd_f1_g(pc - hy_b, sh, lut_g) : (int32_t)lv_rd_f0_g(pc - hy_b, sh, lut_g);
                                int32_t cd = is_fast_f1 ? (int32_t)lv_rd_f1_g(pc + hy_b, sh, lut_g) : (int32_t)lv_rd_f0_g(pc + hy_b, sh, lut_g);
                                int32_t v1 = 2 * cc - cu - cd;
                                if ((v0 > 0 && v1 > 0) || (v0 < 0 && v1 < 0)) {
                                    int32_t av1 = (v1 < 0) ? -v1 : v1;
                                    int32_t v = (av0 < av1) ? av0 : av1;
                                    if (v > t_px) { peaked = 1; hp = v; }
                                }
                            }
                        }
                        if (peaked && in_roi) {
                            sharp_acc += (uint32_t)(hp * 2);
                        }
                    }
                    if (in_roi) sharp_n++;
                }

                uint16_t y2 = (uint16_t)((yv << 8) | yv);
                if (do_peak && peaked) {
                    /* Vivid BT.601 Leica red (Y=96, Cb=84, Cr=240 -> RGB ~253,31,18) over monochrome */
                    y0[qx] = 0x6060U;
                    y1[qx] = y2;
                    cbrow[qx] = 84U;
                    crrow[qx] = 240U;
                } else {
                    y0[qx] = y2;
                    y1[qx] = y2;
                }
            }
        }
    } else {
        for (uint32_t qy = 0U; qy < 214U; qy++) {
            if (qy == 107U) check_kernel_call_success_10459fea(1U);
            uint32_t ry = qy0 * 2U + qy * step_rows;
            const uint8_t *pe = raw + ry * stride + qx0 * 3U;
            const uint8_t *po = pe + stride;

            uint32_t dy = 26U + qy * 2U;
            uint16_t *y0 = (uint16_t *)(void *)(dst_y + dy * 640U);
            uint16_t *y1 = y0 + 320U;
            uint8_t  *cbrow = dst_cb + (13U + qy) * 320U;
            uint8_t  *crrow = dst_cr + (13U + qy) * 320U;

            const int in_roi_y = (qy >= 54U && qy < 160U);
            const int peak_y_ok = (qy >= 2U && qy < 212U);
            int32_t left_y = 0;

            for (uint32_t qx = 0U; qx < 320U; qx++, pe += step_bytes, po += step_bytes) {
                uint32_t gr_idx = ((((uint32_t)pe[1] & 0x0fU) << 8) | (uint32_t)pe[2]) >> sh;
                uint32_t r_idx  = (((uint32_t)pe[0] << 4) | ((uint32_t)pe[1] >> 4)) >> sh;
                uint32_t b_idx  = ((((uint32_t)po[1] & 0x0fU) << 8) | (uint32_t)po[2]) >> sh;
                if (gr_idx > 511U) gr_idx = 511U;
                if (r_idx  > 511U) r_idx  = 511U;
                if (b_idx  > 511U) b_idx  = 511U;
                uint32_t r8 = s_lv_lut_r[r_idx];
                uint32_t g8 = lut_g[gr_idx];
                uint32_t b8 = s_lv_lut_b[b_idx];
                uint32_t yv = (r8 + (g8 << 1) + b8) >> 2;
                int32_t cb = 128 + (((int32_t)b8 - (int32_t)yv) >> 1);
                int32_t cr = 128 + (((int32_t)r8 - (int32_t)yv) >> 1);
                uint8_t cbv = (uint8_t)((cb < 0) ? 0 : ((cb > 255) ? 255 : cb));
                uint8_t crv = (uint8_t)((cr < 0) ? 0 : ((cr > 255) ? 255 : cr));

                bins[yv >> 4]++;

                int32_t dx = (int32_t)g8 - left_y;
                if (dx < 0) dx = -dx;
                int32_t dyy = (int32_t)g8 - (int32_t)prev_y[qx];
                if (dyy < 0) dyy = -dyy;
                left_y = (int32_t)g8;
                prev_y[qx] = (uint8_t)g8;

                int peaked = 0;
                const int in_roi = (in_roi_y && qx >= 80U && qx < 240U);
                if (peak_y_ok && qx >= 2U && qx < 318U && (do_peak || in_roi)) {
                    int32_t t_px = (g8 < 64U) ? (peak_thr + ((64 - (int32_t)g8) >> 1)) : peak_thr;
                    int32_t gate = (t_px >> 1);
                    if (dx > gate || dyy > gate) {
                        int32_t hp = 0;
                        if (dx > gate) {
                            int32_t l0 = 2 * (int32_t)g8 - (int32_t)lv_rd_f0_g(pe - hx_b, sh, lut_g) - (int32_t)lv_rd_f0_g(pe + hx_b, sh, lut_g);
                            int32_t al0 = (l0 < 0) ? -l0 : l0;
                            if (al0 > t_px) {
                                const uint8_t *pr = pe + r1_b;
                                int32_t l1 = 2 * (int32_t)lv_rd_f0_g(pr, sh, lut_g) - (int32_t)lv_rd_f0_g(pr - hx_b, sh, lut_g) - (int32_t)lv_rd_f0_g(pr + hx_b, sh, lut_g);
                                if ((l0 > 0 && l1 > 0) || (l0 < 0 && l1 < 0)) {
                                    int32_t al1 = (l1 < 0) ? -l1 : l1;
                                    int32_t h = (al0 < al1) ? al0 : al1;
                                    if (h > t_px) { peaked = 1; hp = h; }
                                }
                            }
                        }
                        if (!peaked && dyy > gate) {
                            int32_t v0 = 2 * (int32_t)g8 - (int32_t)lv_rd_f0_g(pe - hy_b, sh, lut_g) - (int32_t)lv_rd_f0_g(pe + hy_b, sh, lut_g);
                            int32_t av0 = (v0 < 0) ? -v0 : v0;
                            if (av0 > t_px) {
                                const uint8_t *pc = pe + 3U;
                                int32_t v1 = 2 * (int32_t)lv_rd_f0_g(pc, sh, lut_g) - (int32_t)lv_rd_f0_g(pc - hy_b, sh, lut_g) - (int32_t)lv_rd_f0_g(pc + hy_b, sh, lut_g);
                                if ((v0 > 0 && v1 > 0) || (v0 < 0 && v1 < 0)) {
                                    int32_t av1 = (v1 < 0) ? -v1 : v1;
                                    int32_t v = (av0 < av1) ? av0 : av1;
                                    if (v > t_px) { peaked = 1; hp = v; }
                                }
                            }
                        }
                        if (peaked && in_roi) {
                            sharp_acc += (uint32_t)(hp * 2);
                        }
                    }
                    if (in_roi) sharp_n++;
                }

                uint16_t y2 = (uint16_t)((yv << 8) | yv);
                if (do_peak && peaked) {
                    /* Vivid BT.601 Leica red peaking accent */
                    y0[qx] = 0x6060U;
                    y1[qx] = y2;
                    cbrow[qx] = 84U;
                    crrow[qx] = 240U;
                } else {
                    y0[qx] = y2;
                    y1[qx] = y2;
                    cbrow[qx] = cbv;
                    crrow[qx] = crv;
                }
            }
        }
    }

    k10d_sdram_dma_barrier();

    if (st_out) {
        st_out->f1_ratio_x100 = (uint16_t)(f1_ratio_x100 > 9999U ? 9999U : f1_ratio_x100);
        st_out->gain_x100     = (uint16_t)((disp_gain_q8 * 100U) >> 8);
        st_out->mean_gr       = (uint16_t)(mean_gr > 4095U ? 4095U : mean_gr);
        uint32_t sc = sharp_n ? ((sharp_acc * 32U) / sharp_n) : 0U;
        if (sc > 999U) sc = 999U;
        st_out->sharp_score   = (uint16_t)sc;
        st_out->render_ms     = (uint16_t)(k10d_uptime_ms_low() - t0);
        k10d_layer_a_normalize_hist(bins, st_out->hist16);
    }
    return 1;
}

/* Normalize open-shutter electronic-shutter Field 1 (odd rows: Gb + B) in K10D_CAP_RAW_BUF
 * to match Field 0 (even rows: R + Gr) exposure before writing a silent Live View DNG.
 * During open-shutter CCD readout, Field 1 accumulates +143 ms extra light while Field 0
 * clocks out, making Gb & B 2x-10x brighter than R & Gr if left un-normalized. */
int k10d_prime_normalize_field1_raw(uint32_t *ratio_x100_out) {
    if (ratio_x100_out) *ratio_x100_out = 100U;
    uint32_t buf_len = 0U;
    uint8_t *raw = k10d_prime_get_raw_buf_mut(&buf_len);
    if (!raw || buf_len < (3936U * 2624U * 3U) / 2U) return 0;

    k10d_sdram_dma_barrier();
    const uint32_t stride = 5904U; /* 3936 * 3 / 2 */

    /* 1. Measure bottom optical black (rows 2616..2623), clamped <= 256 for synthetic frames */
    uint32_t ob_r = 0U, ob_gr = 0U, ob_gb = 0U, ob_b = 0U, ob_n = 0U;
    for (uint32_t ry = 2616U; ry < 2624U; ry += 2U) {
        const uint8_t *re = raw + ry * stride;
        const uint8_t *ro = re + stride;
        for (uint32_t qx = 128U; qx < 1792U; qx += 104U) {
            const uint8_t *pe = re + qx * 3U;
            const uint8_t *po = ro + qx * 3U;
            ob_r  += ((uint32_t)pe[0] << 4) | ((uint32_t)pe[1] >> 4);
            ob_gr += (((uint32_t)pe[1] & 0x0fU) << 8) | (uint32_t)pe[2];
            ob_gb += ((uint32_t)po[0] << 4) | ((uint32_t)po[1] >> 4);
            ob_b  += (((uint32_t)po[1] & 0x0fU) << 8) | (uint32_t)po[2];
            ob_n++;
        }
    }
    int32_t br  = ob_n ? (int32_t)(ob_r  / ob_n) : 0;
    int32_t bgr = ob_n ? (int32_t)(ob_gr / ob_n) : 0;
    int32_t bgb = ob_n ? (int32_t)(ob_gb / ob_n) : 0;
    int32_t bb  = ob_n ? (int32_t)(ob_b  / ob_n) : 0;
    if (br  > 256) br  = 0;
    if (bgr > 256) bgr = 0;
    if (bgb > 256) bgb = 0;
    if (bb  > 256) bb  = 0;

    /* 2. Sample 24x16 active midtone grid to compute high-precision Gr/Gb scale (Q12) */
    uint32_t sum_gr = 0U, sum_gb = 0U, n_ov = 0U;
    for (uint32_t gy = 0U; gy < 16U; gy++) {
        uint32_t ry = (160U + gy * 144U) & ~1U;
        const uint8_t *re = raw + ry * stride;
        const uint8_t *ro = re + stride;
        for (uint32_t gx = 0U; gx < 24U; gx++) {
            uint32_t qx = 80U + gx * 76U;
            const uint8_t *pe = re + qx * 3U;
            const uint8_t *po = ro + qx * 3U;
            int32_t gr = (int32_t)((((uint32_t)pe[1] & 0x0fU) << 8) | (uint32_t)pe[2]) - bgr;
            int32_t gb = (int32_t)(((uint32_t)po[0] << 4) | ((uint32_t)po[1] >> 4)) - bgb;
            if (gr >= 16 && gr <= 3000 && gb >= 16 && gb <= 3600) {
                sum_gr += (uint32_t)gr;
                sum_gb += (uint32_t)gb;
                n_ov++;
            }
        }
    }
    if (n_ov < 8U || sum_gr < 64U || sum_gb < 64U) return 0;

    uint32_t ratio_x100 = (sum_gb * 100U) / sum_gr;
    if (ratio_x100_out) *ratio_x100_out = ratio_x100;
    /* Already matched within +/-2.5% (normal mechanical shutter frame): leave untouched */
    if (ratio_x100 >= 98U && ratio_x100 <= 102U) return 0;

    uint32_t scale_q12 = (sum_gr < 0x00100000U)
        ? ((sum_gr << 12) / sum_gb)
        : (((sum_gr >> 2) << 12) / ((sum_gb >> 2) ? (sum_gb >> 2) : 1U));
    if (scale_q12 < 64U) scale_q12 = 64U;
    if (scale_q12 > 4096U) scale_q12 = 4096U;

    /* 3. Scale every odd row (Gb, B) across active + side regions, matching Field 0 pedestal */
    for (uint32_t ry = 1U; ry < 2616U; ry += 2U) {
        uint8_t *p = raw + ry * stride;
        uint8_t *end = p + stride;
        while (p < end) {
            uint32_t b0 = p[0], b1 = p[1], b2 = p[2];
            int32_t gb = (int32_t)((b0 << 4) | (b1 >> 4)) - bgb;
            int32_t bv = (int32_t)(((b1 & 0x0fU) << 8) | b2) - bb;
            int32_t gb_out = (gb > 0) ? ((int32_t)(((uint32_t)gb * scale_q12 + 2048U) >> 12) + bgr) : bgr;
            int32_t bv_out = (bv > 0) ? ((int32_t)(((uint32_t)bv * scale_q12 + 2048U) >> 12) + br)  : br;
            if (gb_out < 0) gb_out = 0; else if (gb_out > 4095) gb_out = 4095;
            if (bv_out < 0) bv_out = 0; else if (bv_out > 4095) bv_out = 4095;
            p[0] = (uint8_t)(gb_out >> 4);
            p[1] = (uint8_t)(((gb_out & 0x0f) << 4) | (bv_out >> 8));
            p[2] = (uint8_t)(bv_out & 0xff);
            p += 3;
        }
    }
    k10d_sdram_dma_barrier();
    return 1;
}
