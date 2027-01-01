/**
 * @file lv_draw_sw_letter.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "../../misc/lv_area_private.h"
#include "blend/lv_draw_sw_blend_private.h"
#include "../lv_draw_private.h"
#include "../lv_draw_label_private.h"
#include "lv_draw_sw.h"
#if LV_USE_DRAW_SW

#include "../../display/lv_display.h"
#include "../../misc/lv_math.h"
#include "../../misc/lv_assert.h"
#include "../../misc/lv_area.h"
#include "../../misc/lv_style.h"
#include "../../font/lv_font.h"
#include "../../core/lv_refr_private.h"
#include "../../stdlib/lv_string.h"
#include "../../font/lv_font_fmt_txt.h"

/*********************
 *      DEFINES
 *********************/
#define K10D_FC_MAX_FONTS  8U
#define K10D_FC_FIRST_CH   0x20U
#define K10D_FC_LAST_CH    0x7EU
#define K10D_FC_NUM_CH     (K10D_FC_LAST_CH - K10D_FC_FIRST_CH + 1U)

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    uint8_t *bits;       /* row-aligned 4-bit nibbles cached in SDRAM (hi nibble = even x, lo = odd x) */
    uint16_t raw_adv_w;  /* 12.4 fixed-point advance width (matches lv_font_fmt_txt_glyph_dsc_t) */
    uint8_t  adv_px;     /* rounded advance without kerning */
    uint8_t  box_w;
    uint8_t  box_h;
    uint8_t  row_bytes;
    int8_t   ofs_x;
    int8_t   ofs_y;
    uint8_t  lc;         /* kerning left class (0 = none) */
    uint8_t  rc;         /* kerning right class (0 = none) */
} k10d_fc_glyph_t;

typedef struct {
    const lv_font_t *font;
    const lv_font_fmt_txt_kern_classes_t *kern_cls;
    uint16_t kern_scale;
    uint8_t  has_kern;
    uint8_t  valid;
    uint8_t *arena;
    k10d_fc_glyph_t g[K10D_FC_NUM_CH];
} k10d_fc_font_t;

/**********************
 *  STATIC PROTOTYPES
 **********************/

static void /* LV_ATTRIBUTE_FAST_MEM */ draw_letter_cb(lv_draw_unit_t * draw_unit, lv_draw_glyph_dsc_t * glyph_draw_dsc,
                                                       lv_draw_fill_dsc_t * fill_draw_dsc, const lv_area_t * fill_area);

/**********************
 *  STATIC VARIABLES
 **********************/
static k10d_fc_font_t g_k10d_fc[K10D_FC_MAX_FONTS];
static uint32_t g_k10d_fc_cnt;
static uint16_t g_k10d_ramp_fg;
static uint16_t g_k10d_ramp_bg;
static uint8_t  g_k10d_ramp_valid;
static uint16_t g_k10d_ramp[16];

static const uint8_t k_k10d_opa4[16] = {
    0, 17, 34, 51, 68, 85, 102, 119, 136, 153, 170, 187, 204, 221, 238, 255
};

static inline uint16_t k10d_fc_mix(uint32_t fg32, uint16_t bg, uint8_t v4)
{
    uint32_t m5 = (uint32_t)((k_k10d_opa4[v4] + 4U) >> 3);
    if(m5 == 0U) return bg;
    if(m5 >= 32U) return (uint16_t)(fg32 | (fg32 >> 16));
    uint32_t bg32 = ((uint32_t)bg | ((uint32_t)bg << 16)) & 0x07E0F81FU;
    uint32_t res  = ((fg32 * m5 + bg32 * (32U - m5)) >> 5) & 0x07E0F81FU;
    return (uint16_t)(res | (res >> 16));
}

static void k10d_fc_ensure_ramp(uint16_t fg16, uint32_t fg32, uint16_t bg16)
{
    if(g_k10d_ramp_valid && g_k10d_ramp_fg == fg16 && g_k10d_ramp_bg == bg16) return;
    g_k10d_ramp[0]  = bg16;
    g_k10d_ramp[15] = fg16;
    for(uint8_t v = 1U; v < 15U; v++) {
        g_k10d_ramp[v] = k10d_fc_mix(fg32, bg16, v);
    }
    g_k10d_ramp_fg    = fg16;
    g_k10d_ramp_bg    = bg16;
    g_k10d_ramp_valid = 1U;
}

static k10d_fc_font_t * k10d_fc_get_font(const lv_font_t * font)
{
    if(!font || font->get_glyph_bitmap != lv_font_get_bitmap_fmt_txt) return NULL;
    const lv_font_fmt_txt_dsc_t * fdsc = (const lv_font_fmt_txt_dsc_t *)font->dsc;
    if(!fdsc || fdsc->bitmap_format != LV_FONT_FMT_TXT_PLAIN || fdsc->bpp != 4U) return NULL;

    for(uint32_t i = 0U; i < g_k10d_fc_cnt; i++) {
        if(g_k10d_fc[i].font == font) return g_k10d_fc[i].valid ? &g_k10d_fc[i] : NULL;
    }
    if(g_k10d_fc_cnt >= K10D_FC_MAX_FONTS) return NULL;

    k10d_fc_font_t * fc = &g_k10d_fc[g_k10d_fc_cnt++];
    fc->font  = font;
    fc->valid = 0U;
    fc->kern_scale = fdsc->kern_scale;
    if(fdsc->kern_dsc && fdsc->kern_classes == 1U) {
        fc->kern_cls = (const lv_font_fmt_txt_kern_classes_t *)fdsc->kern_dsc;
        fc->has_kern = 1U;
    } else if(fdsc->kern_dsc) {
        /* Rare non-class kern table: decline fast path to preserve exact kerning */
        return NULL;
    }

    /* Pass 1: measure total row-aligned 4-bit SDRAM arena size across ASCII 0x20..0x7E */
    uint32_t total_bytes = 0U;
    uint32_t gids[K10D_FC_NUM_CH];
    for(uint32_t ci = 0U; ci < K10D_FC_NUM_CH; ci++) {
        lv_font_glyph_dsc_t gd;
        if(lv_font_get_glyph_dsc(font, &gd, K10D_FC_FIRST_CH + ci, '\0') && gd.gid.index != 0U) {
            gids[ci] = gd.gid.index;
            const lv_font_fmt_txt_glyph_dsc_t * fg = &fdsc->glyph_dsc[gd.gid.index];
            uint32_t rb = ((uint32_t)fg->box_w + 1U) >> 1;
            total_bytes += rb * (uint32_t)fg->box_h;
        } else {
            gids[ci] = 0U;
        }
    }

    uint8_t * arena = total_bytes ? (uint8_t *)lv_malloc(total_bytes) : NULL;
    if(total_bytes && !arena) return NULL;
    fc->arena = arena;

    /* Pass 2: unpack NOR flash 4-bit stream once into row-aligned SDRAM cache */
    uint8_t * wp = arena;
    for(uint32_t ci = 0U; ci < K10D_FC_NUM_CH; ci++) {
        k10d_fc_glyph_t * dst = &fc->g[ci];
        uint32_t gid = gids[ci];
        if(gid == 0U) continue;
        const lv_font_fmt_txt_glyph_dsc_t * fg = &fdsc->glyph_dsc[gid];
        dst->raw_adv_w = fg->adv_w;
        dst->adv_px    = (uint8_t)((fg->adv_w + 8U) >> 4);
        dst->box_w     = (uint8_t)fg->box_w;
        dst->box_h     = (uint8_t)fg->box_h;
        dst->ofs_x     = (int8_t)fg->ofs_x;
        dst->ofs_y     = (int8_t)fg->ofs_y;
        dst->row_bytes = (uint8_t)(((uint32_t)fg->box_w + 1U) >> 1);
        if(fc->has_kern && fc->kern_cls) {
            dst->lc = fc->kern_cls->left_class_mapping[gid];
            dst->rc = fc->kern_cls->right_class_mapping[gid];
        }
        if(fg->box_w > 0U && fg->box_h > 0U) {
            dst->bits = wp;
            const uint8_t * src = &fdsc->glyph_bitmap[fg->bitmap_index];
            uint32_t nib = 0U;
            for(uint32_t y = 0U; y < fg->box_h; y++) {
                uint8_t * row = wp;
                for(uint32_t x = 0U; x < fg->box_w; x += 2U) {
                    uint8_t hi = (nib & 1U) ? (uint8_t)(*src++ & 0x0FU) : (uint8_t)(*src >> 4);
                    nib++;
                    uint8_t lo = 0U;
                    if(x + 1U < fg->box_w) {
                        lo = (nib & 1U) ? (uint8_t)(*src++ & 0x0FU) : (uint8_t)(*src >> 4);
                        nib++;
                    }
                    *row++ = (uint8_t)((hi << 4) | lo);
                }
                wp += dst->row_bytes;
            }
        }
    }
    fc->valid = 1U;
    return fc;
}

static inline int32_t k10d_fc_adv(const k10d_fc_font_t * fc, const k10d_fc_glyph_t * g1, const k10d_fc_glyph_t * g2)
{
    if(!fc->has_kern || !g2 || !g1->lc || !g2->rc) return (int32_t)g1->adv_px;
    const lv_font_fmt_txt_kern_classes_t * kc = fc->kern_cls;
    int8_t k = kc->class_pair_values[(uint32_t)(g1->lc - 1U) * kc->right_class_cnt + (uint32_t)(g2->rc - 1U)];
    int32_t kv = ((int32_t)k * (int32_t)fc->kern_scale) >> 4;
    return ((int32_t)g1->raw_adv_w + kv + 8) >> 4;
}

static bool k10d_draw_sw_label_fast(lv_draw_unit_t * draw_unit, const lv_draw_label_dsc_t * dsc, const lv_area_t * coords)
{
    if(dsc->opa < LV_OPA_MAX || dsc->decor != 0 || dsc->ofs_x != 0 || dsc->ofs_y != 0) return false;
    if(dsc->sel_start != 0xFFFFU && dsc->sel_end != 0xFFFFU) return false;
    if(dsc->bidi_dir == LV_BASE_DIR_RTL) return false;

    lv_layer_t * layer = draw_unit->target_layer;
    if(!layer || !layer->draw_buf || layer->color_format != LV_COLOR_FORMAT_RGB565) return false;

    lv_area_t clip;
    if(!lv_area_intersect(&clip, coords, draw_unit->clip_area)) return true;

    k10d_fc_font_t * fc = k10d_fc_get_font(dsc->font);
    if(!fc) return false;

    const char * txt = dsc->text;
    if(!txt || txt[0] == '\0') return true;

    /* Verify single-line pure ASCII 0x20..0x7E and measure exact total width */
    int32_t avail_w = ((dsc->flag & LV_TEXT_FLAG_EXPAND) == 0) ? lv_area_get_width(coords) : 0x7FFF;
    int32_t total_w = 0;
    int32_t lspace  = dsc->letter_space;
    const uint8_t * p = (const uint8_t *)txt;
    while(*p) {
        uint8_t c = *p;
        if(c < K10D_FC_FIRST_CH || c > K10D_FC_LAST_CH) return false;
        const k10d_fc_glyph_t * g1 = &fc->g[c - K10D_FC_FIRST_CH];
        uint8_t cn = p[1];
        const k10d_fc_glyph_t * g2 = (cn >= K10D_FC_FIRST_CH && cn <= K10D_FC_LAST_CH) ? &fc->g[cn - K10D_FC_FIRST_CH] : NULL;
        int32_t adv = k10d_fc_adv(fc, g1, g2);
        total_w += adv + (cn ? lspace : 0);
        if(total_w > avail_w) return false; /* needs multi-line wrap -> fallback */
        p++;
    }

    int32_t pos_x = coords->x1;
    int32_t pos_y = coords->y1;
    if(dsc->align == LV_TEXT_ALIGN_CENTER) {
        pos_x += (lv_area_get_width(coords) - total_w) / 2;
    } else if(dsc->align == LV_TEXT_ALIGN_RIGHT) {
        pos_x += lv_area_get_width(coords) - total_w;
    }

    int32_t base_y = pos_y + (dsc->font->line_height - dsc->font->base_line);
    uint16_t fg16  = lv_color_to_u16(dsc->color);
    uint32_t fg32  = ((uint32_t)fg16 | ((uint32_t)fg16 << 16)) & 0x07E0F81FU;
    uint32_t stride_bytes = layer->draw_buf->header.stride;
    int32_t  buf_x1 = layer->buf_area.x1;
    int32_t  buf_y1 = layer->buf_area.y1;

    /* Sample background color once under clipped label area for 16-entry LUT ramp */
    uint16_t * sample_p = (uint16_t *)lv_draw_layer_go_to_xy(layer, clip.x1 - buf_x1, clip.y1 - buf_y1);
    uint16_t bg16 = *sample_p;
    k10d_fc_ensure_ramp(fg16, fg32, bg16);
    const uint16_t * ramp = g_k10d_ramp;

    p = (const uint8_t *)txt;
    while(*p) {
        uint8_t c  = *p++;
        uint8_t cn = *p;
        const k10d_fc_glyph_t * g  = &fc->g[c - K10D_FC_FIRST_CH];
        const k10d_fc_glyph_t * gn = (cn >= K10D_FC_FIRST_CH && cn <= K10D_FC_LAST_CH) ? &fc->g[cn - K10D_FC_FIRST_CH] : NULL;
        int32_t adv = k10d_fc_adv(fc, g, gn);

        if(g->bits && g->box_w > 0U && g->box_h > 0U) {
            int32_t gx1 = pos_x + g->ofs_x;
            int32_t gy1 = base_y - (int32_t)g->box_h - g->ofs_y;
            int32_t gx2 = gx1 + (int32_t)g->box_w - 1;
            int32_t gy2 = gy1 + (int32_t)g->box_h - 1;

            int32_t cx1 = (gx1 > clip.x1) ? gx1 : clip.x1;
            int32_t cy1 = (gy1 > clip.y1) ? gy1 : clip.y1;
            int32_t cx2 = (gx2 < clip.x2) ? gx2 : clip.x2;
            int32_t cy2 = (gy2 < clip.y2) ? gy2 : clip.y2;

            if(cx1 <= cx2 && cy1 <= cy2) {
                int32_t sx0 = cx1 - gx1;
                int32_t sy0 = cy1 - gy1;
                int32_t cw  = cx2 - cx1 + 1;
                int32_t ch  = cy2 - cy1 + 1;
                const uint8_t * srow = g->bits + (uint32_t)sy0 * g->row_bytes;
                uint8_t * drow = (uint8_t *)lv_draw_layer_go_to_xy(layer, cx1 - buf_x1, cy1 - buf_y1);

                for(int32_t row = 0; row < ch; row++) {
                    uint16_t * d = (uint16_t *)(void *)drow;
                    int32_t sx = sx0;
                    int32_t rem = cw;
                    /* Handle odd starting column if left-clipped */
                    if(sx & 1) {
                        uint8_t v = srow[sx >> 1] & 0x0FU;
                        if(v == 15U) *d = fg16;
                        else if(v)   *d = (*d == bg16) ? ramp[v] : k10d_fc_mix(fg32, *d, v);
                        d++; sx++; rem--;
                    }
                    const uint8_t * s = srow + (sx >> 1);
                    while(rem >= 2) {
                        uint8_t b = *s++;
                        if(b == 0x00U) {
                            d += 2;
                        } else if(b == 0xFFU) {
                            d[0] = fg16;
                            d[1] = fg16;
                            d += 2;
                        } else {
                            uint8_t hi = (uint8_t)(b >> 4);
                            uint8_t lo = (uint8_t)(b & 0x0FU);
                            if(hi == 15U) d[0] = fg16;
                            else if(hi)   d[0] = (d[0] == bg16) ? ramp[hi] : k10d_fc_mix(fg32, d[0], hi);
                            if(lo == 15U) d[1] = fg16;
                            else if(lo)   d[1] = (d[1] == bg16) ? ramp[lo] : k10d_fc_mix(fg32, d[1], lo);
                            d += 2;
                        }
                        rem -= 2;
                    }
                    if(rem > 0) {
                        uint8_t hi = (uint8_t)(*s >> 4);
                        if(hi == 15U) *d = fg16;
                        else if(hi)   *d = (*d == bg16) ? ramp[hi] : k10d_fc_mix(fg32, *d, hi);
                    }
                    srow += g->row_bytes;
                    drow += stride_bytes;
                }
            }
        }
        if(adv > 0) pos_x += adv + lspace;
        if(pos_x > clip.x2) break;
    }
    return true;
}

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lv_draw_sw_label(lv_draw_unit_t * draw_unit, const lv_draw_label_dsc_t * dsc, const lv_area_t * coords)
{
    if(dsc->opa <= LV_OPA_MIN) return;

    LV_PROFILER_BEGIN;
    if(!k10d_draw_sw_label_fast(draw_unit, dsc, coords)) {
        lv_draw_label_iterate_characters(draw_unit, dsc, coords, draw_letter_cb);
    }
    LV_PROFILER_END;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void LV_ATTRIBUTE_FAST_MEM draw_letter_cb(lv_draw_unit_t * draw_unit, lv_draw_glyph_dsc_t * glyph_draw_dsc,
                                                 lv_draw_fill_dsc_t * fill_draw_dsc, const lv_area_t * fill_area)
{
    if(glyph_draw_dsc) {
        switch(glyph_draw_dsc->format) {
            case LV_FONT_GLYPH_FORMAT_NONE: {
#if LV_USE_FONT_PLACEHOLDER
                    /* Draw a placeholder rectangle*/
                    lv_draw_border_dsc_t border_draw_dsc;
                    lv_draw_border_dsc_init(&border_draw_dsc);
                    border_draw_dsc.opa = glyph_draw_dsc->opa;
                    border_draw_dsc.color = glyph_draw_dsc->color;
                    border_draw_dsc.width = 1;
                    lv_draw_sw_border(draw_unit, &border_draw_dsc, glyph_draw_dsc->bg_coords);
#endif
                }
                break;
            case LV_FONT_GLYPH_FORMAT_A1:
            case LV_FONT_GLYPH_FORMAT_A2:
            case LV_FONT_GLYPH_FORMAT_A4:
            case LV_FONT_GLYPH_FORMAT_A8: {
                    lv_area_t mask_area = *glyph_draw_dsc->letter_coords;
                    mask_area.x2 = mask_area.x1 + lv_draw_buf_width_to_stride(lv_area_get_width(&mask_area), LV_COLOR_FORMAT_A8) - 1;
                    lv_draw_sw_blend_dsc_t blend_dsc;
                    lv_memzero(&blend_dsc, sizeof(blend_dsc));
                    blend_dsc.color = glyph_draw_dsc->color;
                    blend_dsc.opa = glyph_draw_dsc->opa;
                    lv_draw_buf_t * draw_buf = glyph_draw_dsc->glyph_data;
                    blend_dsc.mask_buf = draw_buf->data;
                    blend_dsc.mask_area = &mask_area;
                    blend_dsc.mask_stride = draw_buf->header.stride;
                    blend_dsc.blend_area = glyph_draw_dsc->letter_coords;
                    blend_dsc.mask_res = LV_DRAW_SW_MASK_RES_CHANGED;

                    lv_draw_sw_blend(draw_unit, &blend_dsc);
                }
                break;
            case LV_FONT_GLYPH_FORMAT_IMAGE: {
#if LV_USE_IMGFONT
                    lv_draw_image_dsc_t img_dsc;
                    lv_draw_image_dsc_init(&img_dsc);
                    img_dsc.rotation = 0;
                    img_dsc.scale_x = LV_SCALE_NONE;
                    img_dsc.scale_y = LV_SCALE_NONE;
                    img_dsc.opa = glyph_draw_dsc->opa;
                    img_dsc.src = glyph_draw_dsc->glyph_data;
                    lv_draw_sw_image(draw_unit, &img_dsc, glyph_draw_dsc->letter_coords);
#endif
                }
                break;
            default:
                break;
        }

    }

    if(fill_draw_dsc && fill_area) {
        lv_draw_sw_fill(draw_unit, fill_draw_dsc, fill_area);
    }
}

#endif /*LV_USE_DRAW_SW*/
