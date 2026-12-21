/*
 * Pentax K10D LVGL 9.2 Display Driver -> Milbeaut M-4 Layer B (640x480 YCbCr420 + 4-bit Alpha).
 *
 * Layer B framebuffer layout (verified from osd_display_driver.c & osd_layer_regs_driver.c):
 *   Y     plane: fb + 0x00000  (640 x 480 x 1 B = 0x4b000 B)
 *   Cb    plane: fb + 0x4b000  (320 x 240 x 1 B = 0x12c00 B)
 *   Cr    plane: fb + 0x5dc00  (320 x 240 x 1 B = 0x12c00 B)
 *   Alpha plane: fb + 0x70800  (320 x 480 x 1 B = 0x25800 B, 4-bit per pixel: 0xff = opaque)
 *
 * Uses a compact 640x16 RGB565 partial render buffer (20 KB on SDRAM heap) and converts
 * 2x2 macroblocks directly into Layer B with integer BT.601 math (zero FPU).
 */
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "lvgl.h"

/* K10D cleaned hardware drivers (from OG master) */
extern uint32_t osd_blitter_get_sensor(void);
extern void     osd_display_driver_set_mode_lcd(void *self, uint32_t layer_b_fb, uint32_t layer_a_fb);
extern void     osd_display_driver_enable_layers(void *self, uint32_t mask);
extern uint32_t osd_display_driver_get_layer_b_fb(void *self);
extern void     osd_layer_configure_progressive_640x480(uint32_t disp_layer_drv);
extern void     lcd_timing_enable_output(uint32_t disp_ctrl_drv);
extern void     display_set_layer_b_frame(uint32_t disp_layer_drv, int32_t fb_addr);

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
#define K10D_BUF_LINES   16
#define K10D_FB_Y_OFF    0x00000U
#define K10D_FB_CB_OFF   0x4b000U
#define K10D_FB_CR_OFF   0x5dc00U
#define K10D_FB_A_OFF    0x70800U
#define K10D_FB_TOTAL    0x96000U

/* Double-buffered Layer B SDRAM addresses (atomic tear-free page flip!).
 * fb0 = stock Layer B (0x8fb10c00, 600 KB), fb1 = SDRAM above custom .bss (0x8fc10000, 600 KB). */
#define K10D_LAYER_B_FB0      0x8fb10c00U
#define K10D_LAYER_B_FB1      0x8fc10000U
#define K10D_LAYER_A_FALLBACK 0x8fa7ac00U

static uint32_t g_fb_addrs[2];
static uint8_t  g_back_idx;
static uint32_t g_fb_base;
static uint32_t g_disp_layer_drv;
static lv_display_t *g_disp;

uint32_t k10d_lvgl_get_front_fb(void) {
    return g_fb_addrs[g_back_idx ^ 1U];
}

static inline uint8_t clamp_u8(int32_t v) {
    if (v < 0) return 0;
    if (v > 255) return 255;
    return (uint8_t)v;
}

static inline void rgb565_to_rgb888(uint16_t px, int32_t *r, int32_t *g, int32_t *b) {
    int32_t r5 = (px >> 11) & 0x1f;
    int32_t g6 = (px >> 5)  & 0x3f;
    int32_t b5 =  px        & 0x1f;
    *r = (r5 << 3) | (r5 >> 2);
    *g = (g6 << 2) | (g6 >> 4);
    *b = (b5 << 3) | (b5 >> 2);
}

static void k10d_rounder_cb(lv_event_t *e) {
    lv_area_t *a = lv_event_get_param(e);
    a->x1 &= ~1;
    a->y1 &= ~1;
    a->x2 |= 1;
    a->y2 |= 1;
}

static void k10d_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map) {
    int32_t x1 = area->x1 & ~1;
    int32_t y1 = area->y1 & ~1;
    int32_t x2 = area->x2 | 1;
    int32_t y2 = area->y2 | 1;
    if (x1 < 0) x1 = 0;
    if (y1 < 0) y1 = 0;
    if (x2 >= K10D_LCD_W) x2 = K10D_LCD_W - 1;
    if (y2 >= K10D_LCD_H) y2 = K10D_LCD_H - 1;

    int32_t w = (area->x2 - area->x1) + 1;
    const uint16_t *src = (const uint16_t *)(const void *)px_map;

    uint8_t *y_plane  = (uint8_t *)(uintptr_t)(g_fb_base + K10D_FB_Y_OFF);
    uint8_t *cb_plane = (uint8_t *)(uintptr_t)(g_fb_base + K10D_FB_CB_OFF);
    uint8_t *cr_plane = (uint8_t *)(uintptr_t)(g_fb_base + K10D_FB_CR_OFF);
    uint8_t *a_plane  = (uint8_t *)(uintptr_t)(g_fb_base + K10D_FB_A_OFF);

    for (int32_t y = y1; y <= y2; y += 2) {
        const uint16_t *row0 = src + (y - area->y1) * w;
        const uint16_t *row1 = (y + 1 <= area->y2) ? (row0 + w) : row0;
        uint8_t *yd0 = y_plane + y * K10D_LCD_W;
        uint8_t *yd1 = y_plane + (y + 1) * K10D_LCD_W;
        uint8_t *cbd = cb_plane + (y >> 1) * (K10D_LCD_W >> 1);
        uint8_t *crd = cr_plane + (y >> 1) * (K10D_LCD_W >> 1);
        uint8_t *ad0 = a_plane + y * (K10D_LCD_W >> 1);
        uint8_t *ad1 = a_plane + (y + 1) * (K10D_LCD_W >> 1);

        for (int32_t x = x1; x <= x2; x += 2) {
            int32_t sx = x - area->x1;
            int32_t r0, g0, b0, r1, g1, b1, r2, g2, b2, r3, g3, b3;
            rgb565_to_rgb888(row0[sx],     &r0, &g0, &b0);
            rgb565_to_rgb888(row0[sx + 1], &r1, &g1, &b1);
            rgb565_to_rgb888(row1[sx],     &r2, &g2, &b2);
            rgb565_to_rgb888(row1[sx + 1], &r3, &g3, &b3);

            yd0[x]     = clamp_u8(( 77 * r0 + 150 * g0 +  29 * b0) >> 8);
            yd0[x + 1] = clamp_u8(( 77 * r1 + 150 * g1 +  29 * b1) >> 8);
            yd1[x]     = clamp_u8(( 77 * r2 + 150 * g2 +  29 * b2) >> 8);
            yd1[x + 1] = clamp_u8(( 77 * r3 + 150 * g3 +  29 * b3) >> 8);

            int32_t ra = (r0 + r1 + r2 + r3) >> 2;
            int32_t ga = (g0 + g1 + g2 + g3) >> 2;
            int32_t ba = (b0 + b1 + b2 + b3) >> 2;
            int32_t hx = x >> 1;
            cbd[hx] = clamp_u8(((-43 * ra -  85 * ga + 128 * ba) >> 8) + 128);
            crd[hx] = clamp_u8(((128 * ra - 107 * ga -  21 * ba) >> 8) + 128);
            ad0[hx] = 0xff;
            ad1[hx] = 0xff;
        }
    }

    if (lv_display_flush_is_last(disp)) {
        /* Atomic page-flip: present completed back buffer & swap to the other buffer! */
        display_set_layer_b_frame(g_disp_layer_drv, (int32_t)(g_fb_base & 0x3fffffffU));
        g_back_idx ^= 1U;
        g_fb_base = g_fb_addrs[g_back_idx];
    }
    lv_display_flush_ready(disp);
}

lv_display_t *k10d_lvgl_display_init(void) {
    uint32_t blitter = osd_blitter_get_sensor();
    void *drv = blitter ? *(void **)(uintptr_t)(blitter + 4U) : NULL;
    g_disp_layer_drv = drv ? *(uint32_t *)(uintptr_t)((uint8_t *)drv + 0x14U) : 0U;

    uint32_t fb = drv ? osd_display_driver_get_layer_b_fb(drv) : 0U;
    if (fb < 0x80100000U || fb > 0x8ff00000U) {
        fb = K10D_LAYER_B_FB0;
    }
    g_fb_addrs[0] = fb;
    g_fb_addrs[1] = K10D_LAYER_B_FB1;
    g_back_idx = 0;
    g_fb_base = g_fb_addrs[0];

    if (drv) {
        uint32_t disp_ctrl_drv = *(uint32_t *)(uintptr_t)((uint8_t *)drv + 0x10U);
        osd_display_driver_set_mode_lcd(drv, g_fb_base & 0x3fffffffU, K10D_LAYER_A_FALLBACK & 0x3fffffffU);
        osd_display_driver_enable_layers(drv, 0x7fffU);
        osd_layer_configure_progressive_640x480(g_disp_layer_drv);
        lcd_timing_enable_output(disp_ctrl_drv);
    }

    /* Clear front buffer to opaque black; LVGL renders first frame into back buffer fb1 */
    fill_u32_bytes(g_fb_addrs[0] + K10D_FB_Y_OFF,  0x00, 0x4b000U);
    fill_u32_bytes(g_fb_addrs[0] + K10D_FB_CB_OFF, 0x80, 0x12c00U);
    fill_u32_bytes(g_fb_addrs[0] + K10D_FB_CR_OFF, 0x80, 0x12c00U);
    fill_u32_bytes(g_fb_addrs[0] + K10D_FB_A_OFF,  0xff, 0x25800U);
    g_back_idx = 1;
    g_fb_base = g_fb_addrs[1];

    lv_init();
    g_disp = lv_display_create(K10D_LCD_W, K10D_LCD_H);
    lv_display_set_color_format(g_disp, LV_COLOR_FORMAT_RGB565);

    size_t buf_bytes = (size_t)K10D_LCD_W * K10D_BUF_LINES * 2U;
    void *draw_buf = malloc(buf_bytes);
    lv_display_set_buffers(g_disp, draw_buf, NULL, (uint32_t)buf_bytes, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(g_disp, k10d_flush_cb);
    lv_display_add_event_cb(g_disp, k10d_rounder_cb, LV_EVENT_INVALIDATE_AREA, NULL);
    return g_disp;
}
