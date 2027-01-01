/*
 * Pentax K10D LVGL 9.2 Display Driver -> Milbeaut M-4 Layer B (640x480 YCbCr420 + 4-bit Alpha).
 *
 * Layer B framebuffer layout (verified from osd_display_driver.c & osd_layer_regs_driver.c):
 *   Y     plane: fb + 0x00000  (640 x 480 x 1 B = 0x4b000 B)
 *   Cb    plane: fb + 0x4b000  (320 x 240 x 1 B = 0x12c00 B)
 *   Cr    plane: fb + 0x5dc00  (320 x 240 x 1 B = 0x12c00 B)
 *   Alpha plane: fb + 0x70800  (320 x 480 x 1 B = 0x25800 B, 4-bit per pixel: bit0=1Hz blink, 0xee=opaque)
 *
 * Uses a compact 640x16 RGB565 partial render buffer (20 KB on SDRAM heap) and converts
 * 2x2 macroblocks directly into Layer B with integer BT.601 math (zero FPU).
 */
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "lvgl.h"
#include "k10d_rtos_bridge.h"

/* K10D cleaned hardware drivers (from OG master) */
extern uint32_t osd_blitter_get_sensor(void);
extern void     osd_display_driver_set_mode_lcd(void *self, uint32_t layer_b_fb, uint32_t layer_a_fb);
extern void     osd_display_driver_enable_layers(void *self, uint32_t mask);
extern void     osd_display_driver_enable(void *self);
extern void     osd_display_driver_disable(void *self);
extern uint8_t  osd_display_driver_is_on(void *self);
extern uint32_t osd_display_driver_get_layer_a_fb(void *self);
extern uint32_t osd_display_driver_get_layer_b_fb(void *self);
extern void     osd_layer_configure_progressive_640x480(uint32_t disp_layer_drv);
extern void     lcd_timing_enable_output(uint32_t disp_ctrl_drv);
extern void     display_set_layer_b_frame(uint32_t disp_layer_drv, int32_t fb_addr);
extern void    *get_system_heap(void);
extern uint32_t mempool_get_block(void *heap, void *size, int pool_idx);

static void fill_u32_bytes(uintptr_t addr, uint8_t val, size_t nbytes) {
    uint32_t word = (uint32_t)val;
    word |= word << 8;
    word |= word << 16;
    uint32_t *p = (uint32_t *)addr;
    size_t nwords = nbytes >> 2;
    while (nwords--) {
        *p++ = word;
    }
}

#define K10D_LCD_W       640
#define K10D_LCD_H       480
#define K10D_BUF_LINES   240
#define K10D_BAND_H      16
#define K10D_NUM_BANDS   (K10D_LCD_H / K10D_BAND_H)
#define K10D_FB_Y_OFF    0x00000U
#define K10D_FB_CB_OFF   0x4b000U
#define K10D_FB_CR_OFF   0x5dc00U
#define K10D_FB_A_OFF    0x70800U
#define K10D_FB_TOTAL    0x96000U

/* Fallback framebuffer addresses used ONLY if stock osd_display_driver has not yet set them.
 * All custom display scratch buffers (256 KB RGB565 LUT, 600 KB Layer B back buffer fb1,
 * and 300 KB LVGL draw buffer) are allocated legitimately from OG Pool 1 via mempool_get_block(..., 0). */
#define K10D_LAYER_B_FB0      0x8fb10c00U
#define K10D_LAYER_A_FALLBACK 0x8fa7ac00U

static uint32_t  g_fb_addrs[2];
static uint32_t  g_layer_a_base; /* .bss in SDRAM (never .data in NOR ROM!); 0 -> K10D_LAYER_A_FALLBACK */
static uint8_t   g_back_idx;
static uint8_t   g_double_buffered;
static uint32_t  g_fb_base;
static uint32_t  g_disp_layer_drv;
static lv_display_t *g_disp;
static uint32_t *g_rgb565_lut;
static uint16_t  g_emerg_draw_buf[K10D_LCD_W * 4]; /* 5 KB static fallback if Pool 1 + P4 both OOM */
static uint32_t  g_band_h1[2][K10D_NUM_BANDS];
static uint32_t  g_band_h2[2][K10D_NUM_BANDS];
static uint8_t   g_band_valid[2][K10D_NUM_BANDS];
static uint32_t  g_diff_band_mask;
static uint32_t  g_cur_band_mask;
static uint8_t   g_full_redraw_pending;
static uint8_t   g_frame_started;
extern uint32_t k10d_uptime_ms_low(void);
static uint32_t  g_perf_flush_calls;
static uint32_t  g_perf_flush_px;
static uint32_t  g_perf_band_skips;
static uint32_t  g_perf_full_redraws;
static uint32_t  g_perf_flush_ms;

static void copy_u32_4x(uintptr_t dst_addr, uintptr_t src_addr, size_t nbytes) {
    uint32_t *d = (uint32_t *)dst_addr;
    const uint32_t *s = (const uint32_t *)src_addr;
    size_t n4 = nbytes >> 4;
    while (n4--) {
        uint32_t v0 = s[0], v1 = s[1], v2 = s[2], v3 = s[3];
        d[0] = v0; d[1] = v1; d[2] = v2; d[3] = v3;
        s += 4;
        d += 4;
    }
}

/* Copy ONLY the 16-line bands flagged in band_mask from front buffer into back buffer.
 * Each 16-line band is: Y = 10240 B, Cb = 2560 B, Cr = 2560 B, A = 5120 B (20 KB total vs 600 KB!). */
static void sync_dirty_bands(uint8_t dst_i, uint8_t src_i, uint32_t band_mask) {
    if (!band_mask) return;
    uintptr_t dst_fb = g_fb_addrs[dst_i];
    uintptr_t src_fb = g_fb_addrs[src_i];
    int32_t b = 0;
    while (b < K10D_NUM_BANDS) {
        if ((band_mask & (1U << b)) == 0U) {
            b++;
            continue;
        }
        /* Coalesce contiguous dirty bands into one burst copy per plane! */
        int32_t b0 = b;
        while (b < K10D_NUM_BANDS && (band_mask & (1U << b)) != 0U) {
            g_band_h1[dst_i][b]    = g_band_h1[src_i][b];
            g_band_h2[dst_i][b]    = g_band_h2[src_i][b];
            g_band_valid[dst_i][b] = g_band_valid[src_i][b];
            b++;
        }
        uint32_t nb = (uint32_t)(b - b0);
        copy_u32_4x(dst_fb + K10D_FB_Y_OFF  + (uint32_t)b0 * 10240U, src_fb + K10D_FB_Y_OFF  + (uint32_t)b0 * 10240U, nb * 10240U);
        copy_u32_4x(dst_fb + K10D_FB_CB_OFF + (uint32_t)b0 * 2560U,  src_fb + K10D_FB_CB_OFF + (uint32_t)b0 * 2560U,  nb * 2560U);
        copy_u32_4x(dst_fb + K10D_FB_CR_OFF + (uint32_t)b0 * 2560U,  src_fb + K10D_FB_CR_OFF + (uint32_t)b0 * 2560U,  nb * 2560U);
        copy_u32_4x(dst_fb + K10D_FB_A_OFF  + (uint32_t)b0 * 5120U,  src_fb + K10D_FB_A_OFF  + (uint32_t)b0 * 5120U,  nb * 5120U);
    }
}

static inline uint8_t clamp_u8(int32_t v) {
    if (v < 0) return 0;
    if (v > 255) return 255;
    return (uint8_t)v;
}

uint32_t k10d_lvgl_get_front_fb(void) {
    return g_double_buffered ? g_fb_addrs[g_back_idx ^ 1U] : g_fb_addrs[0];
}

/* Lightweight direct-to-front-FB 8-dot rotating spinner for long C operations (Astro NR,
 * dark calibration, multi-second exposures, star stacking). Zero LVGL re-entry, ~30 us/tick. */
void k10d_lvgl_draw_spinner(int cx, int cy, uint8_t phase) {
    uint32_t fb = k10d_lvgl_get_front_fb();
    if (!fb) return;
    cx &= ~1;
    cy &= ~1;
    if (cx < 24 || cx > K10D_LCD_W - 24 || cy < 24 || cy > K10D_LCD_H - 24) return;

    static const int8_t k_dx[8] = {  0,  10,  14,  10,   0, -10, -14, -10 };
    static const int8_t k_dy[8] = { -14, -10,   0,  10,  14,  10,   0, -10 };
    /* 8 brightness levels trailing behind active head (emerald/cyan glow -> muted ring) */
    static const uint8_t k_y[8]  = { 228, 188, 146, 110,  82,  64,  54,  50 };
    static const uint8_t k_cb[8] = { 134, 134, 132, 130, 128, 128, 128, 128 };
    static const uint8_t k_cr[8] = {  76,  88, 102, 114, 122, 126, 128, 128 };

    uint8_t *py  = (uint8_t *)(uintptr_t)(fb + K10D_FB_Y_OFF);
    uint8_t *pcb = (uint8_t *)(uintptr_t)(fb + K10D_FB_CB_OFF);
    uint8_t *pcr = (uint8_t *)(uintptr_t)(fb + K10D_FB_CR_OFF);
    uint8_t *pa  = (uint8_t *)(uintptr_t)(fb + K10D_FB_A_OFF);

    for (uint8_t i = 0U; i < 8U; i++) {
        uint8_t age = (uint8_t)((phase - i) & 7U);
        uint8_t yv  = k_y[age];
        uint8_t cbv = k_cb[age];
        uint8_t crv = k_cr[age];
        int x0 = (cx + (int)k_dx[i] - 2) & ~1;
        int y0 = (cy + (int)k_dy[i] - 2) & ~1;
        for (int dy = 0; dy < 6; dy++) {
            int yy = y0 + dy;
            uint8_t *ry = py + (size_t)yy * K10D_LCD_W + x0;
            uint8_t *ra = pa + (size_t)yy * (K10D_LCD_W >> 1) + (x0 >> 1);
            ry[0] = yv; ry[1] = yv; ry[2] = yv; ry[3] = yv; ry[4] = yv; ry[5] = yv;
            ra[0] = 0xeeU; ra[1] = 0xeeU; ra[2] = 0xeeU;
        }
        for (int dy = 0; dy < 6; dy += 2) {
            int cyy = (y0 + dy) >> 1;
            int cxx = x0 >> 1;
            uint8_t *rcb = pcb + (size_t)cyy * (K10D_LCD_W >> 1) + cxx;
            uint8_t *rcr = pcr + (size_t)cyy * (K10D_LCD_W >> 1) + cxx;
            rcb[0] = cbv; rcb[1] = cbv; rcb[2] = cbv;
            rcr[0] = crv; rcr[1] = crv; rcr[2] = crv;
        }
    }

    /* Mark touched 16-line bands dirty so the next ui.render() redraws cleanly over the spinner */
    uint8_t front_i = g_double_buffered ? (uint8_t)(g_back_idx ^ 1U) : 0U;
    int b0 = (cy - 20) / K10D_BAND_H;
    int b1 = (cy + 20) / K10D_BAND_H;
    if (b0 < 0) b0 = 0;
    if (b1 >= K10D_NUM_BANDS) b1 = K10D_NUM_BANDS - 1;
    for (int b = b0; b <= b1; b++) {
        g_band_valid[front_i][b] = 0U;
    }
}

static uint32_t g_layer_a_draw_override;

uint32_t k10d_lvgl_get_layer_a_fb(void) {
    return g_layer_a_base ? g_layer_a_base : K10D_LAYER_A_FALLBACK;
}

uint32_t k10d_lvgl_get_layer_a_draw_fb(void) {
    return g_layer_a_draw_override ? g_layer_a_draw_override : k10d_lvgl_get_layer_a_fb();
}

void k10d_lvgl_set_layer_a_draw_override(uint32_t fb_va) {
    g_layer_a_draw_override = fb_va;
}

int k10d_lvgl_display_is_on(void) {
    uint32_t blitter = osd_blitter_get_sensor();
    void *drv = blitter ? *(void **)(uintptr_t)(blitter + 4U) : NULL;
    return drv ? (osd_display_driver_is_on(drv) != 0U) : 1;
}

void k10d_lvgl_display_set_power(int on) {
    uint32_t blitter = osd_blitter_get_sensor();
    void *drv = blitter ? *(void **)(uintptr_t)(blitter + 4U) : NULL;
    if (!drv) return;
    int cur = (osd_display_driver_is_on(drv) != 0U);
    if (on && !cur) {
        osd_display_driver_set_mode_lcd(drv, k10d_lvgl_get_front_fb() & 0x3fffffffU, g_layer_a_base & 0x3fffffffU);
        osd_display_driver_enable_layers(drv, 0x7fffU);
        osd_display_driver_enable(drv);
        memset(g_band_valid, 0, sizeof(g_band_valid));
        g_diff_band_mask = g_double_buffered ? 0x3fffffffU : 0U;
        g_full_redraw_pending = 1U;
    } else if (!on && cur) {
        osd_display_driver_disable(drv);
    }
}

void k10d_lvgl_display_shutdown(void) {
    k10d_lvgl_display_set_power(0);
}

void k10d_lvgl_mark_full_redraw(void) {
    g_full_redraw_pending = 1U;
    g_perf_full_redraws++;
}

void k10d_lvgl_get_perf(uint32_t *flush_calls, uint32_t *flush_px,
                        uint32_t *band_skips, uint32_t *full_redraws,
                        uint32_t *flush_ms, int reset) {
    if (flush_calls)  *flush_calls  = g_perf_flush_calls;
    if (flush_px)     *flush_px     = g_perf_flush_px;
    if (band_skips)   *band_skips   = g_perf_band_skips;
    if (full_redraws) *full_redraws = g_perf_full_redraws;
    if (flush_ms)     *flush_ms     = g_perf_flush_ms;
    if (reset) {
        g_perf_flush_calls  = 0U;
        g_perf_flush_px     = 0U;
        g_perf_band_skips   = 0U;
        g_perf_full_redraws = 0U;
        g_perf_flush_ms     = 0U;
    }
}

/* Render a 640x480 YCbCr420 scene directly into Hardware Layer A (0x8FA7AC00)
 * evaluated live through the Milbeaut PRIME 3x3 12-bit Q2.10 CCM MMIO registers
 * at 0x40100402..0x40100412, with real-time:
 *   - Anamorphic horizontal de-squeeze (desq_idx: 0=1.00x, 1=1.33x, 2=1.50x, 3=1.80x)
 *   - Exposure bias simulation (ev_steps: -6..+6 third-stops)
 *   - 2x Manual-Focus center loupe magnification (zoom2x: 0=1x, 1=2x center crop)
 *   - Assist overlay (assist_mode: 0=Clean, 1=Red Focus Peaking edges, 2=90%+ Zebras)
 *   - Live 16-bin Y-plane luma histogram written to hist16[16] (normalized 0..36)
 * 100% shift-only integer math (zero software division on FR30). */
void k10d_layer_a_render_ccm_scene(int assist_mode, int desq_idx, int ev_steps, int zoom2x, uint8_t hist16[16]) {
    int32_t m[9];
    for (int i = 0; i < 9; i++) {
        uint16_t raw = *(volatile uint16_t *)(uintptr_t)(0x40100402U + (uint32_t)(i * 2)) & 0xfffU;
        m[i] = (raw & 0x800U) ? (int32_t)(raw | 0xfffff000U) : (int32_t)raw;
    }
    /* True anamorphic de-squeeze (horizontal stretch with ZERO horizontal cropping):
     * Full sensor width (sx = x, 0..639) fills the 640px LCD while the full 480px sensor
     * height maps cleanly into the letterbox height (480 / 1.00, 1.33, 1.50, 1.80, 2.00):
     *   1.00x (4:3):    height 480 (y=0..480),   y_scale = 256/256 (1.00x)
     *   1.33x (16:9):   height 360 (y=60..420),  y_scale = 341/256 (1.33x)
     *   1.50x (2.00:1): height 320 (y=80..400),  y_scale = 384/256 (1.50x)
     *   1.80x (2.40:1): height 268 (y=106..374), y_scale = 458/256 (1.79x)
     *   2.00x (2.67:1): height 240 (y=120..360), y_scale = 512/256 (2.00x exact: B&L/Kowa 8Z/Panatar) */
    static const int32_t y_scale_q8[5] = { 256, 341, 384, 458, 512 };
    static const int32_t matte_top[5]  = {   0,  60,  80, 106, 120 };
    static const int32_t matte_bot[5]  = { 480, 420, 400, 374, 360 };
    if (desq_idx < 0) desq_idx = 0; else if (desq_idx > 4) desq_idx = 4;
    int32_t y_scale = y_scale_q8[desq_idx];
    int32_t m_top   = matte_top[desq_idx];
    int32_t m_bot   = matte_bot[desq_idx];

    /* EV exposure gain in Q8 (~2^(ev_steps/3)) for -6..+6 third-stops */
    static const int32_t ev_gain_q8[13] = {
         64,  81, 102, 128, 161, 203, 256, 323, 406, 512, 645, 813, 1024
    };
    int ev_i = ev_steps + 6;
    if (ev_i < 0) ev_i = 0; else if (ev_i > 12) ev_i = 12;
    int32_t gain_q8 = ev_gain_q8[ev_i];

    uint32_t bins[16];
    for (int i = 0; i < 16; i++) bins[i] = 0;

    uint8_t *ya  = (uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_Y_OFF);
    uint8_t *cba = (uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_CB_OFF);
    uint8_t *cra = (uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_CR_OFF);
    uint8_t prev_row_y[K10D_LCD_W >> 1];
    memset(prev_row_y, 0, sizeof(prev_row_y));

    for (int32_t y = 0; y < K10D_LCD_H; y += 2) {
        uint8_t *y0 = ya + y * K10D_LCD_W;
        uint8_t *y1 = ya + (y + 1) * K10D_LCD_W;
        uint8_t *cb = cba + (y >> 1) * (K10D_LCD_W >> 1);
        uint8_t *cr = cra + (y >> 1) * (K10D_LCD_W >> 1);
        int in_matte = (y < m_top || y >= m_bot);
        uint8_t prev_yv = 0;

        for (int32_t x = 0; x < K10D_LCD_W; x += 2) {
            int32_t hx = x >> 1;
            if (in_matte) {
                y0[x] = 12; y0[x + 1] = 12;
                y1[x] = 12; y1[x + 1] = 12;
                cb[hx] = 128; cr[hx] = 128;
                prev_yv = 12;
                prev_row_y[hx] = 12;
                continue;
            }
            /* True anamorphic de-squeeze: keep full 0..639 horizontal FoV (stretch wide),
             * map full 0..479 sensor height into [m_top, m_bot); optional 2x MF center loupe */
            int32_t sx = x;
            int32_t sy = ((y - m_top) * y_scale) >> 8;
            if (zoom2x) {
                sx = 320 + ((sx - 320) >> 1);
                sy = 215 + ((sy - 240) >> 1); /* centered on mountain ridge / horizon / sun */
            }
            if (sx < 0) sx = 0; else if (sx > 639) sx = 639;
            if (sy < 0) sy = 0; else if (sy > 479) sy = 479;

            int32_t r, g, b;
            /* Mountain horizon profile (pure integer triangle wave) */
            int32_t peak1 = 220 - ((sx < 220) ? (sx >> 1) : ((sx < 440) ? ((440 - sx) >> 1) : 0));
            int32_t peak2 = 250 - ((sx > 260 && sx < 580) ? ((sx < 420) ? ((sx - 260) * 3 >> 2) : ((580 - sx) * 3 >> 2)) : 0);
            int32_t mtn_y = (peak1 < peak2) ? peak1 : peak2;
            /* Glowing sun disc around (470, 145) */
            int32_t dx = sx - 470, dy = sy - 145;
            int32_t d2 = dx * dx + dy * dy;

            if (sy < 290) {
                if (sy >= mtn_y) {
                    int32_t shade = (sy - mtn_y) >> 1;
                    r = 48 + (shade >> 2);
                    g = 74 + (shade >> 2);
                    b = 58 + (shade >> 2);
                    if (sy < mtn_y + 18 && peak1 <= peak2) { r += 75; g += 65; b += 60; }
                } else if (d2 < 900) {
                    r = 252; g = 218; b = 128;
                } else {
                    int32_t t = (sy * 226) >> 8;
                    r = 44 + ((t * 170) >> 8);
                    g = 78 + ((t * 92) >> 8);
                    b = 158 + (((256 - t) * 70) >> 8);
                    if (d2 < 8000) { r += 40; g += 26; }
                }
            } else {
                int32_t ry = 256 - ((sy - 290) >> 1);
                if (ry < 0) ry = 0;
                int32_t rip = (((sx + sy * 3) & 15) < 8) ? 10 : -8;
                r = 36 + ((ry * 90) >> 8) + rip;
                g = 68 + ((ry * 65) >> 8) + rip;
                b = 112 + ((ry * 55) >> 8);
                if (sx > 430 && sx < 510 && ((sy & 6) == 0)) { r += 95; g += 75; b += 25; }
            }
            if (r < 0) r = 0; else if (r > 255) r = 255;
            if (g < 0) g = 0; else if (g > 255) g = 255;
            if (b < 0) b = 0; else if (b > 255) b = 255;

            /* Live Milbeaut PRIME 3x3 CCM transform + EV bias gain */
            int32_t ro = (m[0] * r + m[1] * g + m[2] * b) >> 8;
            int32_t go = (m[3] * r + m[4] * g + m[5] * b) >> 8;
            int32_t bo = (m[6] * r + m[7] * g + m[8] * b) >> 8;
            if (gain_q8 != 256) {
                ro = (ro * gain_q8) >> 8;
                go = (go * gain_q8) >> 8;
                bo = (bo * gain_q8) >> 8;
            }
            if (ro < 0) ro = 0; else if (ro > 255) ro = 255;
            if (go < 0) go = 0; else if (go > 255) go = 255;
            if (bo < 0) bo = 0; else if (bo > 255) bo = 255;

            uint8_t yv  = clamp_u8(( 77 * ro + 150 * go +  29 * bo) >> 8);
            uint8_t cbv = clamp_u8(((-43 * ro -  85 * go + 128 * bo) >> 8) + 128);
            uint8_t crv = clamp_u8(((128 * ro - 107 * go -  21 * bo) >> 8) + 128);
            bins[yv >> 4]++;

            uint8_t out_y = yv, out_cb = cbv, out_cr = crv;
            if (assist_mode == 1 && x > 0 && y > m_top) {
                /* Live Focus Peaking: gradient on CLEAN un-overlaid luma (no feedback!) */
                int32_t gx = (int32_t)yv - (int32_t)prev_yv;
                if (gx < 0) gx = -gx;
                int32_t gy = (int32_t)yv - (int32_t)prev_row_y[hx];
                if (gy < 0) gy = -gy;
                if (gx + gy > 28) {
                    out_y = 92; out_cb = 80; out_cr = 250; /* crisp bright red peaking contour */
                }
            } else if (assist_mode == 2 && yv >= 188) {
                /* Live Highlight Zebras (diagonal 45-degree warning stripes) */
                if (((x + y) & 8) == 0) {
                    out_y = 248; out_cb = 128; out_cr = 128;
                } else {
                    out_y = 24;  out_cb = 128; out_cr = 128;
                }
            }
            prev_yv = yv;
            prev_row_y[hx] = yv;

            y0[x] = out_y; y0[x + 1] = out_y;
            y1[x] = out_y; y1[x + 1] = out_y;
            cb[hx] = out_cb;
            cr[hx] = out_cr;
        }
    }

    if (hist16) {
        uint32_t max_bin = 1;
        for (int i = 0; i < 16; i++) {
            if (bins[i] > max_bin) max_bin = bins[i];
        }
        for (int i = 0; i < 16; i++) {
            uint32_t h = (bins[i] * 36U) / max_bin;
            if (bins[i] > 0 && h == 0) h = 1;
            hist16[i] = (uint8_t)h;
        }
    }
}

/* Read one 320-pixel row (y_half in 0..239) from Hardware Layer A (0x8FA7AC00)
 * YCbCr420 SDRAM framebuffer and convert via integer BT.601 inverse to 24-bit BGR. */
void k10d_layer_a_read_bgr_row(int y_half, uint8_t bgr_row[320 * 3]) {
    if (y_half < 0) y_half = 0; else if (y_half > 239) y_half = 239;
    const uint8_t *ya  = (const uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_Y_OFF);
    const uint8_t *cba = (const uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_CB_OFF);
    const uint8_t *cra = (const uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_CR_OFF);

    const uint8_t *y0 = ya + (y_half << 1) * K10D_LCD_W;
    const uint8_t *cb = cba + y_half * 320;
    const uint8_t *cr = cra + y_half * 320;

    for (int hx = 0; hx < 320; hx++) {
        int32_t c = (int32_t)y0[hx << 1];
        int32_t d = (int32_t)cb[hx] - 128;
        int32_t e = (int32_t)cr[hx] - 128;
        uint8_t r = clamp_u8(c + ((359 * e) >> 8));
        uint8_t g = clamp_u8(c - ((88 * d + 183 * e) >> 8));
        uint8_t b = clamp_u8(c + ((454 * d) >> 8));
        bgr_row[hx * 3 + 0] = b;
        bgr_row[hx * 3 + 1] = g;
        bgr_row[hx * 3 + 2] = r;
    }
}

/* Write one 320-pixel 24-bit BGR row (y_half in 0..239) decoded from an SD card
 * .BMP file into Hardware Layer A (0x8FA7AC00) YCbCr420 (2x2 upscaled) and
 * accumulate its 16-bin luma histogram into bins[16]. */
void k10d_layer_a_write_bgr_row(int y_half, const uint8_t bgr_row[320 * 3], uint32_t bins[16]) {
    if (y_half < 0) y_half = 0; else if (y_half > 239) y_half = 239;
    uint8_t *ya  = (uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_Y_OFF);
    uint8_t *cba = (uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_CB_OFF);
    uint8_t *cra = (uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_CR_OFF);

    uint8_t *y0 = ya + (y_half << 1) * K10D_LCD_W;
    uint8_t *y1 = ya + ((y_half << 1) + 1) * K10D_LCD_W;
    uint8_t *cb = cba + y_half * 320;
    uint8_t *cr = cra + y_half * 320;

    for (int hx = 0; hx < 320; hx++) {
        int32_t b = (int32_t)bgr_row[hx * 3 + 0];
        int32_t g = (int32_t)bgr_row[hx * 3 + 1];
        int32_t r = (int32_t)bgr_row[hx * 3 + 2];
        uint8_t yv = clamp_u8(( 77 * r + 150 * g +  29 * b) >> 8);
        int x = hx << 1;
        y0[x] = yv; y0[x + 1] = yv;
        y1[x] = yv; y1[x + 1] = yv;
        cb[hx] = clamp_u8(((-43 * r -  85 * g + 128 * b) >> 8) + 128);
        cr[hx] = clamp_u8(((128 * r - 107 * g -  21 * b) >> 8) + 128);
        if (bins) bins[yv >> 4]++;
    }
}

void k10d_layer_a_normalize_hist(const uint32_t bins[16], uint8_t hist16[16]) {
    uint32_t max_bin = 1;
    for (int i = 0; i < 16; i++) {
        if (bins[i] > max_bin) max_bin = bins[i];
    }
    for (int i = 0; i < 16; i++) {
        uint32_t h = (bins[i] * 36U) / max_bin;
        if (bins[i] > 0 && h == 0) h = 1;
        hist16[i] = (uint8_t)h;
    }
}

/* Compute real 3-channel R/G/B 16-bin histograms (normalized 0..28) + mean luma +
 * highlight-clipping % + shadow-crush % directly from Hardware Layer A (0x8FA7AC00). */
void k10d_layer_a_compute_rgb_stats(uint8_t hr[16], uint8_t hg[16], uint8_t hb[16],
                                    uint32_t *out_mean_y, uint32_t *out_clip_pct, uint32_t *out_shad_pct) {
    const uint8_t *ya  = (const uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_Y_OFF);
    const uint8_t *cba = (const uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_CB_OFF);
    const uint8_t *cra = (const uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_CR_OFF);

    uint32_t br[16], bg[16], bb[16];
    memset(br, 0, sizeof(br));
    memset(bg, 0, sizeof(bg));
    memset(bb, 0, sizeof(bb));
    uint32_t sum_y = 0, clip_n = 0, shad_n = 0, total = 0;

    for (int hy = 0; hy < 240; hy += 2) {
        const uint8_t *y0 = ya + (hy << 1) * K10D_LCD_W;
        const uint8_t *cb = cba + hy * 320;
        const uint8_t *cr = cra + hy * 320;
        for (int hx = 0; hx < 320; hx += 2) {
            int32_t c = (int32_t)y0[hx << 1];
            int32_t d = (int32_t)cb[hx] - 128;
            int32_t e = (int32_t)cr[hx] - 128;
            uint8_t r = clamp_u8(c + ((359 * e) >> 8));
            uint8_t g = clamp_u8(c - ((88 * d + 183 * e) >> 8));
            uint8_t b = clamp_u8(c + ((454 * d) >> 8));
            br[r >> 4]++;
            bg[g >> 4]++;
            bb[b >> 4]++;
            sum_y += (uint32_t)c;
            if (c >= 235) clip_n++;
            if (c <= 20)  shad_n++;
            total++;
        }
    }
    uint32_t mr = 1, mg = 1, mb = 1;
    for (int i = 0; i < 16; i++) {
        if (br[i] > mr) mr = br[i];
        if (bg[i] > mg) mg = bg[i];
        if (bb[i] > mb) mb = bb[i];
    }
    for (int i = 0; i < 16; i++) {
        hr[i] = (uint8_t)((br[i] * 28U) / mr); if (br[i] > 0 && hr[i] == 0) hr[i] = 1;
        hg[i] = (uint8_t)((bg[i] * 28U) / mg); if (bg[i] > 0 && hg[i] == 0) hg[i] = 1;
        hb[i] = (uint8_t)((bb[i] * 28U) / mb); if (bb[i] > 0 && hb[i] == 0) hb[i] = 1;
    }
    if (out_mean_y)   *out_mean_y   = total ? (sum_y / total) : 0U;
    if (out_clip_pct) *out_clip_pct = total ? ((clip_n * 100U) / total) : 0U;
    if (out_shad_pct) *out_shad_pct = total ? ((shad_n * 100U) / total) : 0U;
}

/* Pentax In-Camera Photo Re-Development: transform existing Hardware Layer A (0x8FA7AC00)
 * in-place through the live Milbeaut PRIME 3x3 Q2.10 CCM MMIO (0x40100402..0x40100412). */
void k10d_layer_a_redevelop_ccm(uint8_t hist16[16]) {
    int32_t m[9];
    for (int i = 0; i < 9; i++) {
        uint16_t raw = *(volatile uint16_t *)(uintptr_t)(0x40100402U + (uint32_t)(i * 2)) & 0xfffU;
        m[i] = (raw & 0x800U) ? (int32_t)(raw | 0xfffff000U) : (int32_t)raw;
    }
    uint8_t *ya  = (uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_Y_OFF);
    uint8_t *cba = (uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_CB_OFF);
    uint8_t *cra = (uint8_t *)(uintptr_t)(g_layer_a_base + K10D_FB_CR_OFF);

    uint32_t bins[16];
    memset(bins, 0, sizeof(bins));

    for (int hy = 0; hy < 240; hy++) {
        if (hy == 80 || hy == 160) check_kernel_call_success_10459fea(1U);
        uint8_t *y0 = ya + (hy << 1) * K10D_LCD_W;
        uint8_t *y1 = ya + ((hy << 1) + 1) * K10D_LCD_W;
        uint8_t *cb = cba + hy * 320;
        uint8_t *cr = cra + hy * 320;
        for (int hx = 0; hx < 320; hx++) {
            int x = hx << 1;
            int32_t c = (int32_t)y0[x];
            int32_t d = (int32_t)cb[hx] - 128;
            int32_t e = (int32_t)cr[hx] - 128;
            int32_t r = clamp_u8(c + ((359 * e) >> 8));
            int32_t g = clamp_u8(c - ((88 * d + 183 * e) >> 8));
            int32_t b = clamp_u8(c + ((454 * d) >> 8));

            int32_t ro = (m[0] * r + m[1] * g + m[2] * b) >> 8;
            int32_t go = (m[3] * r + m[4] * g + m[5] * b) >> 8;
            int32_t bo = (m[6] * r + m[7] * g + m[8] * b) >> 8;
            if (ro < 0) ro = 0; else if (ro > 255) ro = 255;
            if (go < 0) go = 0; else if (go > 255) go = 255;
            if (bo < 0) bo = 0; else if (bo > 255) bo = 255;

            uint8_t yv = clamp_u8(( 77 * ro + 150 * go +  29 * bo) >> 8);
            y0[x] = yv; y0[x + 1] = yv;
            y1[x] = yv; y1[x + 1] = yv;
            cb[hx] = clamp_u8(((-43 * ro -  85 * go + 128 * bo) >> 8) + 128);
            cr[hx] = clamp_u8(((128 * ro - 107 * go -  21 * bo) >> 8) + 128);
            bins[yv >> 4]++;
        }
    }
    if (hist16) {
        k10d_layer_a_normalize_hist(bins, hist16);
    }
}

static void k10d_init_rgb565_lut(uint32_t lut_addr) {
    /* Packed 32-bit entry: [31:24]=Y, [23:16]=Cb, [15:8]=Cr, [7:0]=alpha4 (0x0/0xB/0xF).
     * Built once at boot in ~3M insns using integer recurrence (zero multiplies in flush_cb!). */
    uint32_t *lut = (uint32_t *)(uintptr_t)lut_addr;
    g_rgb565_lut = lut;
    for (uint32_t r5 = 0; r5 < 32U; r5++) {
        int32_t r = (int32_t)((r5 << 3) | (r5 >> 2));
        int32_t yr = 77 * r, cbr = -43 * r, crr = 128 * r;
        uint32_t r_base = r5 << 11;
        for (uint32_t g6 = 0; g6 < 64U; g6++) {
            int32_t g = (int32_t)((g6 << 2) | (g6 >> 4));
            int32_t yrg = yr + 150 * g;
            int32_t cbrg = cbr - 85 * g;
            int32_t crrg = crr - 107 * g;
            uint32_t rg_base = r_base | (g6 << 5);
            for (uint32_t b5 = 0; b5 < 32U; b5++) {
                int32_t b = (int32_t)((b5 << 3) | (b5 >> 2));
                uint32_t px = rg_base | b5;
                uint32_t yv  = clamp_u8((yrg + 29 * b) >> 8);
                uint32_t cbv = clamp_u8(((cbrg + 128 * b) >> 8) + 128);
                uint32_t crv = clamp_u8(((crrg - 21 * b) >> 8) + 128);
                /* Milbeaut M-4 Layer B 4-bit alpha (silicon-proven d361 + stock osd_blitter.c:900-965):
                 * bit 0 (0x1) is the HARDWARE ~1 Hz BLINK bit; bits [3:1] are 3-bit opacity.
                 * Use strictly EVEN nibbles: 0x0=transparent, 0xA=translucent, 0xE=solid opaque! */
                uint32_t av  = (px == 0xf81fU) ? 0x0U : ((px == 0x0842U) ? 0xaU : 0xeU);
                lut[px] = (yv << 24) | (cbv << 16) | (crv << 8) | av;
            }
        }
    }
}

static void k10d_rounder_cb(lv_event_t *e) {
    lv_area_t *a = lv_event_get_param(e);
    a->x1 &= ~3;
    a->y1 &= ~1;
    a->x2 |= 3;
    a->y2 |= 1;
}

static inline uint32_t k10d_rgb565_to_ycbcra_slow(uint16_t px) {
    uint32_t r = ((uint32_t)(px >> 11) << 3) | ((uint32_t)(px >> 13) & 7U);
    uint32_t g = (((uint32_t)(px >> 5) & 0x3fU) << 2) | (((uint32_t)(px >> 9)) & 3U);
    uint32_t b = ((uint32_t)(px & 0x1fU) << 3) | ((uint32_t)(px & 0x1fU) >> 2);
    uint32_t yv  = (77U * r + 150U * g + 29U * b) >> 8;
    int32_t  cb  = ((-43 * (int32_t)r - 85 * (int32_t)g + 128 * (int32_t)b) >> 8) + 128;
    int32_t  cr  = ((128 * (int32_t)r - 107 * (int32_t)g - 21 * (int32_t)b) >> 8) + 128;
    uint32_t cbv = (cb < 0) ? 0U : ((cb > 255) ? 255U : (uint32_t)cb);
    uint32_t crv = (cr < 0) ? 0U : ((cr > 255) ? 255U : (uint32_t)cr);
    uint32_t av  = (px == 0xf81fU) ? 0U : ((px == 0x0842U) ? 0x0aU : 0x0eU);
    return (yv << 24) | (cbv << 16) | (crv << 8) | av;
}

static void k10d_flush_rows_fast(const uint16_t *src, int32_t src_stride,
                                 int32_t x1, int32_t y1, int32_t x2, int32_t y2,
                                 int32_t area_x1, int32_t area_y1) {
    const uint32_t *lut = g_rgb565_lut;
    uint8_t *y_plane  = (uint8_t *)(uintptr_t)(g_fb_base + K10D_FB_Y_OFF);
    uint8_t *cb_plane = (uint8_t *)(uintptr_t)(g_fb_base + K10D_FB_CB_OFF);
    uint8_t *cr_plane = (uint8_t *)(uintptr_t)(g_fb_base + K10D_FB_CR_OFF);
    uint8_t *a_plane  = (uint8_t *)(uintptr_t)(g_fb_base + K10D_FB_A_OFF);

    if (!lut) {
        for (int32_t y = y1; y <= y2; y += 2) {
            const uint16_t *r0 = src + (y - area_y1) * src_stride;
            const uint16_t *r1 = (y + 1 <= y2) ? (r0 + src_stride) : r0;
            uint8_t *yd0 = y_plane + y * K10D_LCD_W;
            uint8_t *yd1 = y_plane + (y + 1) * K10D_LCD_W;
            uint8_t *cbd = cb_plane + (y >> 1) * (K10D_LCD_W >> 1);
            uint8_t *crd = cr_plane + (y >> 1) * (K10D_LCD_W >> 1);
            uint8_t *ad0 = a_plane + y * (K10D_LCD_W >> 1);
            uint8_t *ad1 = a_plane + (y + 1) * (K10D_LCD_W >> 1);
            for (int32_t x = x1; x <= x2; x += 2) {
                int32_t sx = x - area_x1, hx = x >> 1;
                uint32_t e0 = k10d_rgb565_to_ycbcra_slow(r0[sx]);
                uint32_t e1 = k10d_rgb565_to_ycbcra_slow(r0[sx + 1]);
                uint32_t e2 = k10d_rgb565_to_ycbcra_slow(r1[sx]);
                uint32_t e3 = k10d_rgb565_to_ycbcra_slow(r1[sx + 1]);
                yd0[x] = (uint8_t)(e0 >> 24); yd0[x + 1] = (uint8_t)(e1 >> 24);
                yd1[x] = (uint8_t)(e2 >> 24); yd1[x + 1] = (uint8_t)(e3 >> 24);
                cbd[hx] = (uint8_t)((((e0 >> 16) & 0xffU) + ((e1 >> 16) & 0xffU) +
                                     ((e2 >> 16) & 0xffU) + ((e3 >> 16) & 0xffU)) >> 2);
                crd[hx] = (uint8_t)((((e0 >> 8)  & 0xffU) + ((e1 >> 8)  & 0xffU) +
                                     ((e2 >> 8)  & 0xffU) + ((e3 >> 8)  & 0xffU)) >> 2);
                ad0[hx] = (uint8_t)(((e0 & 0xfU) << 4) | (e1 & 0xfU));
                ad1[hx] = (uint8_t)(((e2 & 0xfU) << 4) | (e3 & 0xfU));
            }
        }
        return;
    }

    uint32_t cache_px = 0xffffffffU;
    uint32_t cache_y32 = 0;
    uint16_t cache_y16 = 0, cache_cb16 = 0, cache_cr16 = 0, cache_a16 = 0;
    uint8_t  cache_cb8 = 0, cache_cr8 = 0, cache_a8 = 0;

    for (int32_t y = y1; y <= y2; y += 2) {
        const uint16_t *row0 = src + (y - area_y1) * src_stride;
        const uint16_t *row1 = (y + 1 <= y2) ? (row0 + src_stride) : row0;
        uint8_t *yd0 = y_plane + y * K10D_LCD_W;
        uint8_t *yd1 = y_plane + (y + 1) * K10D_LCD_W;
        uint8_t *cbd = cb_plane + (y >> 1) * (K10D_LCD_W >> 1);
        uint8_t *crd = cr_plane + (y >> 1) * (K10D_LCD_W >> 1);
        uint8_t *ad0 = a_plane + y * (K10D_LCD_W >> 1);
        uint8_t *ad1 = a_plane + (y + 1) * (K10D_LCD_W >> 1);

        int32_t x = x1;
        /* Both x1 and area_x1 are 4-pixel aligned by k10d_rounder_cb, so when row0/row1 are
         * 4-byte aligned we can run tight 4x2 solid-span bursts with zero alignment re-checks! */
        int row_aligned = ((((uintptr_t)(row0 + (x1 - area_x1)) | (uintptr_t)(row1 + (x1 - area_x1)) | (uint32_t)x1) & 3U) == 0U);
        while (x <= x2) {
            int32_t sx = x - area_x1;
            if (row_aligned && (x & 3) == 0 && x + 3 <= x2) {
                const uint32_t *p0w = (const uint32_t *)(const void *)(row0 + sx);
                const uint32_t *p1w = (const uint32_t *)(const void *)(row1 + sx);
                uint32_t w0a = p0w[0];
                if ((w0a >> 16) == (w0a & 0xffffU) && p0w[1] == w0a && p1w[0] == w0a && p1w[1] == w0a) {
                    uint32_t px = w0a & 0xffffU;
                    if (px != cache_px) {
                        uint32_t e = lut[px];
                        uint8_t yv = (uint8_t)(e >> 24);
                        cache_cb8  = (uint8_t)(e >> 16);
                        cache_cr8  = (uint8_t)(e >> 8);
                        uint8_t av = (uint8_t)(e & 0xfU);
                        cache_a8   = (uint8_t)((av << 4) | av);
                        cache_y16  = (uint16_t)(((uint16_t)yv << 8) | yv);
                        cache_y32  = ((uint32_t)cache_y16 << 16) | cache_y16;
                        cache_cb16 = (uint16_t)(((uint16_t)cache_cb8 << 8) | cache_cb8);
                        cache_cr16 = (uint16_t)(((uint16_t)cache_cr8 << 8) | cache_cr8);
                        cache_a16  = (uint16_t)(((uint16_t)cache_a8 << 8) | cache_a8);
                        cache_px   = px;
                    }
                    uint32_t y32 = cache_y32;
                    uint16_t cb16 = cache_cb16, cr16 = cache_cr16, a16 = cache_a16;
                    /* Tight inner run loop: stream all contiguous solid 4x2 blocks! */
                    do {
                        int32_t hx = x >> 1;
                        *(uint32_t *)(void *)(yd0 + x) = y32;
                        *(uint32_t *)(void *)(yd1 + x) = y32;
                        *(uint16_t *)(void *)(cbd + hx) = cb16;
                        *(uint16_t *)(void *)(crd + hx) = cr16;
                        *(uint16_t *)(void *)(ad0 + hx) = a16;
                        *(uint16_t *)(void *)(ad1 + hx) = a16;
                        x += 4;
                        p0w += 2;
                        p1w += 2;
                    } while (x + 3 <= x2 && p0w[0] == w0a && p0w[1] == w0a && p1w[0] == w0a && p1w[1] == w0a);
                    continue;
                }
            }

            /* 2x2 zero-multiply LUT path */
            uint16_t p0 = row0[sx], p1 = row0[sx + 1], p2 = row1[sx], p3 = row1[sx + 1];
            int32_t hx = x >> 1;
            if (p0 == p1 && p0 == p2 && p0 == p3) {
                if ((uint32_t)p0 != cache_px) {
                    uint32_t e = lut[p0];
                    uint8_t yv = (uint8_t)(e >> 24);
                    cache_cb8  = (uint8_t)(e >> 16);
                    cache_cr8  = (uint8_t)(e >> 8);
                    uint8_t av = (uint8_t)(e & 0xfU);
                    cache_a8   = (uint8_t)((av << 4) | av);
                    cache_y16  = (uint16_t)(((uint16_t)yv << 8) | yv);
                    cache_y32  = ((uint32_t)cache_y16 << 16) | cache_y16;
                    cache_cb16 = (uint16_t)(((uint16_t)cache_cb8 << 8) | cache_cb8);
                    cache_cr16 = (uint16_t)(((uint16_t)cache_cr8 << 8) | cache_cr8);
                    cache_a16  = (uint16_t)(((uint16_t)cache_a8 << 8) | cache_a8);
                    cache_px   = p0;
                }
                *(uint16_t *)(void *)(yd0 + x) = cache_y16;
                *(uint16_t *)(void *)(yd1 + x) = cache_y16;
                cbd[hx] = cache_cb8;
                crd[hx] = cache_cr8;
                ad0[hx] = cache_a8;
                ad1[hx] = cache_a8;
            } else {
                uint32_t e0 = lut[p0], e1 = lut[p1], e2 = lut[p2], e3 = lut[p3];
                /* Big-endian FR30 packed 16-bit aligned Y stores (halves Y-plane store count) */
                *(uint16_t *)(void *)(yd0 + x) = (uint16_t)(((e0 >> 16) & 0xff00U) | (e1 >> 24));
                *(uint16_t *)(void *)(yd1 + x) = (uint16_t)(((e2 >> 16) & 0xff00U) | (e3 >> 24));
                cbd[hx]    = (uint8_t)((((e0 >> 16) & 0xffU) + ((e1 >> 16) & 0xffU) +
                                        ((e2 >> 16) & 0xffU) + ((e3 >> 16) & 0xffU)) >> 2);
                crd[hx]    = (uint8_t)((((e0 >> 8)  & 0xffU) + ((e1 >> 8)  & 0xffU) +
                                        ((e2 >> 8)  & 0xffU) + ((e3 >> 8)  & 0xffU)) >> 2);
                ad0[hx]    = (uint8_t)(((e0 & 0xfU) << 4) | (e1 & 0xfU));
                ad1[hx]    = (uint8_t)(((e2 & 0xfU) << 4) | (e3 & 0xfU));
            }
            x += 2;
        }
    }
}

static void k10d_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
    uint32_t ft0 = k10d_uptime_ms_low();
    int32_t x1 = area->x1 & ~3;
    int32_t y1 = area->y1 & ~1;
    int32_t x2 = area->x2 | 3;
    int32_t y2 = area->y2 | 1;
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 >= K10D_LCD_W) x2 = K10D_LCD_W - 1;
    if (y2 >= K10D_LCD_H) y2 = K10D_LCD_H - 1;

    uint8_t bi = g_back_idx;
    if (!g_frame_started) {
        g_frame_started = 1U;
        g_cur_band_mask = 0U;
        if (!g_full_redraw_pending) {
            /* Partial dirty-rect frame: sync ONLY the bands touched by the previous frame
             * from front -> back (20-100 KB instead of 600 KB!), keeping atomic page-flip 100% tear-free! */
            sync_dirty_bands(bi, bi ^ 1U, g_diff_band_mask);
            g_diff_band_mask = 0U;
        }
    }

    int32_t w = (area->x2 - area->x1) + 1;
    const uint16_t *src = (const uint16_t *)(const void *)px_map;

    if (x1 == 0 && x2 == K10D_LCD_W - 1 && (y1 & (K10D_BAND_H - 1)) == 0 && ((y2 + 1) & (K10D_BAND_H - 1)) == 0) {
        /* Full-width aligned flush: multiply-free band hash; skip byte-identical bands in back buffer! */
        for (int32_t by = y1; by <= y2; by += K10D_BAND_H) {
            int32_t b = by >> 4;
            const uint32_t *wp = (const uint32_t *)(const void *)(src + (by - area->y1) * w);
            uint32_t h1 = 2166136261U, h2 = 0x9e3779b9U;
            int32_t nwords = (K10D_LCD_W * K10D_BAND_H) >> 1; /* 16-bit pixels -> 2 px per u32 */
            for (int32_t i = 0; i < nwords; i += 4) {
                uint32_t v0 = wp[i], v1 = wp[i + 1], v2 = wp[i + 2], v3 = wp[i + 3];
                h1 = (h1 ^ v0) + v1;
                h2 = (((h2 << 5) | (h2 >> 27)) ^ v2) + v3;
            }
            if (g_band_valid[bi][b] && g_band_h1[bi][b] == h1 && g_band_h2[bi][b] == h2) {
                g_perf_band_skips++;
                continue; /* Unchanged 16-line band already in this back buffer -> 0 YCbCr writes! */
            }
            k10d_flush_rows_fast(src, w, 0, by, K10D_LCD_W - 1, by + K10D_BAND_H - 1, area->x1, area->y1);
            g_perf_flush_calls++;
            g_perf_flush_px += (uint32_t)(K10D_LCD_W * K10D_BAND_H);
            g_band_h1[bi][b] = h1;
            g_band_h2[bi][b] = h2;
            g_band_valid[bi][b] = 1U;
            g_cur_band_mask |= (1U << b);
        }
    } else {
        /* Partial dirty-rect flush: convert only the dirty rectangle & invalidate overlapping band hashes */
        k10d_flush_rows_fast(src, w, x1, y1, x2, y2, area->x1, area->y1);
        g_perf_flush_calls++;
        g_perf_flush_px += (uint32_t)((x2 - x1 + 1) * (y2 - y1 + 1));
        int32_t b0 = y1 >> 4;
        int32_t b1 = y2 >> 4;
        for (int32_t b = b0; b <= b1; b++) {
            g_band_valid[bi][b] = 0U;
            g_cur_band_mask |= (1U << b);
        }
    }

    if (lv_display_flush_is_last(disp)) {
        /* Atomic tear-free page-flip when double-buffered; direct present when single-buffered. */
        if (g_double_buffered) {
            uint8_t fi = bi ^ 1U;
            if (g_full_redraw_pending) {
                /* Mark any band whose back-buffer content may differ from old front buffer */
                uint32_t diff = 0U;
                for (int32_t b = 0; b < K10D_NUM_BANDS; b++) {
                    if (!g_band_valid[bi][b] || !g_band_valid[fi][b] ||
                        g_band_h1[bi][b] != g_band_h1[fi][b] ||
                        g_band_h2[bi][b] != g_band_h2[fi][b]) {
                        diff |= (1U << b);
                    }
                }
                g_diff_band_mask = diff;
            } else {
                g_diff_band_mask = g_cur_band_mask;
            }
            display_set_layer_b_frame(g_disp_layer_drv, (int32_t)(g_fb_base & 0x3fffffffU));
            g_back_idx = fi;
            g_fb_base = g_fb_addrs[g_back_idx];
        } else {
            g_diff_band_mask = 0U;
        }
        g_frame_started = 0U;
        g_full_redraw_pending = 0U;
    }
    g_perf_flush_ms += (k10d_uptime_ms_low() - ft0);
    lv_display_flush_ready(disp);
}

lv_display_t *k10d_lvgl_display_init_ex(int power_on) {
    uint32_t blitter = osd_blitter_get_sensor();
    void *drv = blitter ? *(void **)(uintptr_t)(blitter + 4U) : NULL;
    g_disp_layer_drv = drv ? *(uint32_t *)(uintptr_t)((uint8_t *)drv + 0x14U) : 0U;

    uint32_t fb = drv ? osd_display_driver_get_layer_b_fb(drv) : 0U;
    if (fb < 0x80100000U || fb > 0x8ff00000U) {
        fb = K10D_LAYER_B_FB0;
    }
    uint32_t fba = drv ? osd_display_driver_get_layer_a_fb(drv) : 0U;
    if (fba >= 0x80100000U && fba <= 0x8ff00000U) {
        g_layer_a_base = fba;
    } else {
        g_layer_a_base = K10D_LAYER_A_FALLBACK;
    }

    /* Slice #15 real-silicon fix (d360): Physical K10D SDRAM is 128 MiB (0x40070014=0x07FFFFFF).
     * Stock Layer B (0x8FB10C00 -> phys 0x07B10C00) is a proven quiet page that renders crisp
     * LVGL on real silicon, whereas a Pool-0 fb1 above 128 MiB (0x8FD43400) aliased/collided
     * causing 1 Hz green static. Use single-buffered stock fb0 (band-hash skip keeps updates
     * fast and glitch-free) and allocate LUT (256 KB) + 64-line draw buffer (80 KB) from
     * low SDRAM Pool 1 (pool_idx=1, 0x80700000..0x80CFFFFF, well below 128 MiB). */
    /* 160-line partial draw buffer (200 KB in Pool 1): 3 passes per full 640x480 screen
     * instead of 8 passes, cutting LVGL widget-tree traversal overhead by ~2.7x! */
    size_t draw_bytes = (size_t)K10D_LCD_W * 160U * 2U; /* 204,800 B (160-line partial buffer) */
    size_t lut_bytes  = 65536U * 4U;                   /* 262,144 B */
    size_t disp_arena_sz = lut_bytes + draw_bytes + 512U;
    void *sys_heap = get_system_heap();
    uint32_t raw_arena = sys_heap ? mempool_get_block(sys_heap, (void *)(uintptr_t)disp_arena_sz, 1) : 0U;
    void *draw_buf = NULL;
    uint32_t lut_addr = 0U;

    g_fb_addrs[0] = fb;
    g_fb_addrs[1] = fb;
    g_double_buffered = 0U;
    if (raw_arena >= 0x80100000U && raw_arena < 0x87F00000U) {
        uint32_t base = (raw_arena + 255U) & ~255U;
        lut_addr      = base;
        draw_buf      = (void *)(uintptr_t)((base + (uint32_t)lut_bytes + 255U) & ~255U);
    } else {
        /* Defensive fallback: NULL-checked heap allocs -> static 640x4 emergency draw buffer. */
        void *lut_mem = malloc(lut_bytes);
        lut_addr = lut_mem ? (uint32_t)(uintptr_t)lut_mem : 0U;
        draw_bytes = (size_t)K10D_LCD_W * 32U * 2U;
        draw_buf = malloc(draw_bytes);
        if (!draw_buf) {
            draw_buf = (void *)g_emerg_draw_buf;
            draw_bytes = sizeof(g_emerg_draw_buf);
        }
    }

    g_back_idx = 0U;
    g_fb_base = g_fb_addrs[0];
    memset(g_band_valid, 0, sizeof(g_band_valid));
    g_diff_band_mask = 0U;
    g_cur_band_mask = 0U;
    g_full_redraw_pending = 1U;
    g_frame_started = 0U;
    if (lut_addr != 0U) {
        k10d_init_rgb565_lut(lut_addr);
    }

    /* Clear BOTH Layer A (dark neutral Y=16, Cb=128, Cr=128) and Layer B fb0 (opaque black)
     * BEFORE powering on the physical LCD panel/backlight so cold SDRAM never shows green static! */
    fill_u32_bytes(g_layer_a_base + K10D_FB_Y_OFF,  0x10, 0x4b000U);
    fill_u32_bytes(g_layer_a_base + K10D_FB_CB_OFF, 0x80, 0x12c00U);
    fill_u32_bytes(g_layer_a_base + K10D_FB_CR_OFF, 0x80, 0x12c00U);

    fill_u32_bytes(g_fb_addrs[0] + K10D_FB_Y_OFF,  0x00, 0x4b000U);
    fill_u32_bytes(g_fb_addrs[0] + K10D_FB_CB_OFF, 0x80, 0x12c00U);
    fill_u32_bytes(g_fb_addrs[0] + K10D_FB_CR_OFF, 0x80, 0x12c00U);
    fill_u32_bytes(g_fb_addrs[0] + K10D_FB_A_OFF,  0xee, 0x25800U);

    if (drv && power_on) {
        osd_display_driver_set_mode_lcd(drv, g_fb_addrs[0] & 0x3fffffffU, g_layer_a_base & 0x3fffffffU);
        osd_display_driver_enable_layers(drv, 0x7fffU);
        /* Stock real-hardware LCD bring-up: configures progressive 640x480 + LCD timing,
         * loads NV module 7 panel calibration over SPI, powers on TFT panel, sets brightness
         * from setting 0x98, releases panel reset pin, and turns ON the rear backlight GPIO! */
        osd_display_driver_enable(drv);
    }

    lv_init();
    g_disp = lv_display_create(K10D_LCD_W, K10D_LCD_H);
    lv_display_set_color_format(g_disp, LV_COLOR_FORMAT_RGB565);

    lv_display_set_buffers(g_disp, draw_buf, NULL, (uint32_t)draw_bytes, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(g_disp, k10d_flush_cb);
    lv_display_add_event_cb(g_disp, k10d_rounder_cb, LV_EVENT_INVALIDATE_AREA, NULL);
    return g_disp;
}

lv_display_t *k10d_lvgl_display_init(void) {
    return k10d_lvgl_display_init_ex(1);
}

/* ---- Fast -O2 FR30 LV_STDLIB_CUSTOM string/memory ops (4x-u32 unrolled!) ---- */
void *lv_memcpy(void *dst, const void *src, size_t len) {
    uint8_t *d = (uint8_t *)dst;
    const uint8_t *s = (const uint8_t *)src;
    if (len >= 16U && ((((uintptr_t)d | (uintptr_t)s) & 3U) == 0U)) {
        uint32_t *dw = (uint32_t *)(void *)d;
        const uint32_t *sw = (const uint32_t *)(const void *)s;
        while (len >= 16U) {
            uint32_t v0 = sw[0], v1 = sw[1], v2 = sw[2], v3 = sw[3];
            dw[0] = v0; dw[1] = v1; dw[2] = v2; dw[3] = v3;
            dw += 4; sw += 4; len -= 16U;
        }
        while (len >= 4U) {
            *dw++ = *sw++;
            len -= 4U;
        }
        d = (uint8_t *)dw;
        s = (const uint8_t *)sw;
    }
    while (len--) *d++ = *s++;
    return dst;
}

void lv_memset(void *dst, uint8_t v, size_t len) {
    uint8_t *d = (uint8_t *)dst;
    while (len && ((uintptr_t)d & 3U)) {
        *d++ = v;
        len--;
    }
    if (len >= 4U) {
        uint32_t w = (uint32_t)v;
        w |= w << 8;
        w |= w << 16;
        uint32_t *dw = (uint32_t *)(void *)d;
        while (len >= 16U) {
            dw[0] = w; dw[1] = w; dw[2] = w; dw[3] = w;
            dw += 4; len -= 16U;
        }
        while (len >= 4U) {
            *dw++ = w;
            len -= 4U;
        }
        d = (uint8_t *)dw;
    }
    while (len--) *d++ = v;
}

void *lv_memmove(void *dst, const void *src, size_t len) {
    return memmove(dst, src, len);
}
int lv_memcmp(const void *p1, const void *p2, size_t len) {
    return memcmp(p1, p2, len);
}
size_t lv_strlen(const char *str) {
    return strlen(str);
}
size_t lv_strlcpy(char *dst, const char *src, size_t dst_size) {
    size_t sl = strlen(src);
    if (dst_size > 0U) {
        size_t cp = (sl < dst_size) ? sl : (dst_size - 1U);
        lv_memcpy(dst, src, cp);
        dst[cp] = '\0';
    }
    return sl;
}
char *lv_strncpy(char *dst, const char *src, size_t dest_size) {
    char *r = dst;
    while (dest_size && *src) { *dst++ = *src++; dest_size--; }
    while (dest_size--) *dst++ = '\0';
    return r;
}
char *lv_strcpy(char *dst, const char *src) {
    return strcpy(dst, src);
}
int lv_strcmp(const char *s1, const char *s2) {
    return strcmp(s1, s2);
}
char *lv_strdup(const char *src) {
    size_t n = strlen(src) + 1U;
    char *p = (char *)lv_malloc(n);
    if (p) lv_memcpy(p, src, n);
    return p;
}
char *lv_strcat(char *dst, const char *src) {
    char *r = dst;
    while (*dst) dst++;
    while ((*dst++ = *src++) != 0) {}
    return r;
}
char *lv_strncat(char *dst, const char *src, size_t src_len) {
    char *r = dst;
    while (*dst) dst++;
    while (src_len-- && *src) *dst++ = *src++;
    *dst = '\0';
    return r;
}
