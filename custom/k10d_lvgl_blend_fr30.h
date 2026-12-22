/*
 * FR30-optimized LVGL 9.2 RGB565 blend hooks (LV_DRAW_SW_ASM_CUSTOM).
 *
 * Accelerates the hottest inner loop on Pentax K10D (Fujitsu FR30):
 *   - LV_DRAW_SW_COLOR_BLEND_TO_RGB565_WITH_MASK (every anti-aliased font glyph & rounded box!)
 *     * 4-pixel (u32) fast-skip for transparent mask runs (0x00000000)
 *     * 4-pixel (u32) solid fill burst for opaque mask runs (0xFFFFFFFF)
 *     * Pre-expanded fg32 (0x07E0F81F) single-multiply RGB565 blend for edge AA pixels
 *     * Skips m==0 and fast-stores m>=252 individually on mixed pairs
 */
#ifndef K10D_LVGL_BLEND_FR30_H
#define K10D_LVGL_BLEND_FR30_H

#include <stdint.h>

#ifdef LV_DRAW_SW_BLEND_PRIVATE_H

static inline uint16_t k10d_rgb565_mix_fast(uint32_t fg32, uint16_t bg, uint8_t m)
{
    uint32_t m5 = (uint32_t)((m + 4U) >> 3);
    if (m5 == 0U) return bg;
    if (m5 >= 32U) return (uint16_t)(fg32 | (fg32 >> 16));
    uint32_t bg32 = ((uint32_t)bg | ((uint32_t)bg << 16)) & 0x07E0F81FU;
    /* Borrow-free parallel RGB565 blend: fg32*m5 + bg32*(32-m5) never underflows across fields! */
    uint32_t res  = ((fg32 * m5 + bg32 * (32U - m5)) >> 5) & 0x07E0F81FU;
    return (uint16_t)(res | (res >> 16));
}

static inline lv_result_t k10d_fr30_color_blend_mask_rgb565(lv_draw_sw_blend_fill_dsc_t *dsc)
{
    int32_t w = dsc->dest_w;
    int32_t h = dsc->dest_h;
    uint16_t c16 = lv_color_to_u16(dsc->color);
    uint32_t c32 = ((uint32_t)c16 << 16) | (uint32_t)c16;
    uint32_t fg32 = ((uint32_t)c16 | ((uint32_t)c16 << 16)) & 0x07E0F81FU;
    const uint8_t *mask = (const uint8_t *)dsc->mask_buf;
    int32_t mask_stride = dsc->mask_stride;
    uint8_t *dest_bytes = (uint8_t *)dsc->dest_buf;
    int32_t dest_stride = dsc->dest_stride;

    for (int32_t y = 0; y < h; y++) {
        uint16_t *dst = (uint16_t *)(void *)dest_bytes;
        int32_t x = 0;

        /* Align mask to 4-byte boundary so u32 mask loads are 100% FR30-aligned */
        while (x < w && (((uintptr_t)(mask + x)) & 3U) != 0U) {
            uint8_t m = mask[x];
            if (m >= 252U) dst[x] = c16;
            else if (m > 3U) dst[x] = k10d_rgb565_mix_fast(fg32, dst[x], m);
            x++;
        }

        int dst_u32_ok = (((uintptr_t)(dst + x)) & 3U) == 0U;
        while (x + 3 < w) {
            uint32_t m4 = *(const uint32_t *)(const void *)(mask + x);
            if (m4 == 0U) {
                /* 4 fully transparent pixels: 0 writes! */
                x += 4;
            } else if (m4 == 0xFFFFFFFFU) {
                if (dst_u32_ok) {
                    uint32_t *dw = (uint32_t *)(void *)(dst + x);
                    dw[0] = c32;
                    dw[1] = c32;
                } else {
                    dst[x] = c16; dst[x + 1] = c16; dst[x + 2] = c16; dst[x + 3] = c16;
                }
                x += 4;
            } else {
                uint8_t m0 = mask[x];
                uint8_t m1 = mask[x + 1];
                uint8_t m2 = mask[x + 2];
                uint8_t m3 = mask[x + 3];
                if (m0 >= 252U) dst[x] = c16; else if (m0 > 3U) dst[x] = k10d_rgb565_mix_fast(fg32, dst[x], m0);
                if (m1 >= 252U) dst[x + 1] = c16; else if (m1 > 3U) dst[x + 1] = k10d_rgb565_mix_fast(fg32, dst[x + 1], m1);
                if (m2 >= 252U) dst[x + 2] = c16; else if (m2 > 3U) dst[x + 2] = k10d_rgb565_mix_fast(fg32, dst[x + 2], m2);
                if (m3 >= 252U) dst[x + 3] = c16; else if (m3 > 3U) dst[x + 3] = k10d_rgb565_mix_fast(fg32, dst[x + 3], m3);
                x += 4;
            }
        }

        while (x < w) {
            uint8_t m = mask[x];
            if (m >= 252U) dst[x] = c16;
            else if (m > 3U) dst[x] = k10d_rgb565_mix_fast(fg32, dst[x], m);
            x++;
        }

        dest_bytes += dest_stride;
        mask += mask_stride;
    }
    return LV_RESULT_OK;
}

#define LV_DRAW_SW_COLOR_BLEND_TO_RGB565_WITH_MASK(dsc) k10d_fr30_color_blend_mask_rgb565(dsc)

#endif /* LV_DRAW_SW_BLEND_PRIVATE_H */

#endif /* K10D_LVGL_BLEND_FR30_H */
