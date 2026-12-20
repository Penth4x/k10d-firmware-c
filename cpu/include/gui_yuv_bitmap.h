/* ---------------------------------------------------------------------------
 * gui_yuv_bitmap.h — GuiYuvBitmap (vtable 0x105b3e0c, 0x28 bytes, 9 methods)
 *
 * Planar YUV420 bitmap drawable (Unit 191). Inherits GuiDrawable; img_desc
 * points to a {y_src, u_src, v_src, width, height} descriptor blitted via
 * hardware DMA (gui_yuv_bitmap_draw_hw) or software loop (gui_yuv_bitmap_draw_sw).
 * --------------------------------------------------------------------------- */
#ifndef GUI_YUV_BITMAP_H
#define GUI_YUV_BITMAP_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "gui_drawable.h"

typedef struct GuiYuvBitmap {
  GuiDrawable base;      /* +0x00..+0x23 (vtable @ +0x20 = &DAT_105b3e0c) */
  uint32_t    img_desc;  /* +0x24: pointer to planar YUV bitmap descriptor */
} GuiYuvBitmap;

_Static_assert(offsetof(GuiYuvBitmap, base)     == 0x00, "GuiYuvBitmap.base");
_Static_assert(offsetof(GuiYuvBitmap, img_desc) == 0x24, "GuiYuvBitmap.img_desc");
_Static_assert(sizeof(GuiYuvBitmap)             == 0x28, "GuiYuvBitmap size");

GuiYuvBitmap *gui_yuv_bitmap_new(GuiYuvBitmap *self);
GuiYuvBitmap *gui_yuv_bitmap_new_init(GuiYuvBitmap *self, int geom_src,
                                      uint32_t x, uint32_t y, uint32_t img_desc,
                                      uint8_t alpha_en, uint8_t dirty);
void          gui_yuv_bitmap_delete(GuiYuvBitmap *self, uint flags);
void          gui_yuv_bitmap_draw(GuiYuvBitmap *self);
void          gui_yuv_bitmap_get_bounds(int out_rect, GuiYuvBitmap *self);
void          gui_yuv_bitmap_draw_clipped(GuiYuvBitmap *self);
void          gui_yuv_bitmap_set_desc(GuiYuvBitmap *self, uint32_t img_desc);
void          gui_yuv_bitmap_draw_hw(GuiYuvBitmap *self);
void          gui_yuv_bitmap_draw_sw(GuiYuvBitmap *self);

#endif /* GUI_YUV_BITMAP_H */
