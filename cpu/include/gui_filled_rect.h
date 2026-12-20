/* ---------------------------------------------------------------------------
 * gui_filled_rect.h — GuiFilledRect (vtable 0x105b3d9c, 0x2c bytes, 11 methods)
 *
 * Solid-color filled rectangle drawable (Units 189+190). Inherits GuiDrawable;
 * dispatches 32-pixel-aligned fills to hardware blitter (gui_filled_rect_draw_hw)
 * and unaligned fills to software YUV420+alpha rasterizer (gui_filled_rect_draw_sw).
 * --------------------------------------------------------------------------- */
#ifndef GUI_FILLED_RECT_H
#define GUI_FILLED_RECT_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "gui_drawable.h"

typedef struct GuiFilledRect {
  GuiDrawable base;       /* +0x00..+0x23 (vtable @ +0x20 = &DAT_105b3d9c) */
  uint16_t    color_idx;  /* +0x24: YUV palette index into DAT_105984dc/dd/de (default 7) */
  uint16_t    width;      /* +0x26: rectangle width in pixels */
  uint16_t    height;     /* +0x28: rectangle height in pixels */
  uint16_t    pad_2a;     /* +0x2a */
} GuiFilledRect;

_Static_assert(offsetof(GuiFilledRect, base)      == 0x00, "GuiFilledRect.base");
_Static_assert(offsetof(GuiFilledRect, color_idx) == 0x24, "GuiFilledRect.color_idx");
_Static_assert(offsetof(GuiFilledRect, width)     == 0x26, "GuiFilledRect.width");
_Static_assert(offsetof(GuiFilledRect, height)    == 0x28, "GuiFilledRect.height");
_Static_assert(sizeof(GuiFilledRect)              == 0x2c, "GuiFilledRect size");

GuiFilledRect *gui_filled_rect_new(GuiFilledRect *self);
GuiFilledRect *gui_filled_rect_new_init(GuiFilledRect *self, void *geom_src,
                                        uint32_t x, uint32_t y,
                                        uint16_t width, uint16_t height,
                                        uint16_t color_idx,
                                        uint8_t alpha_en, uint8_t dirty);
void           gui_filled_rect_delete(GuiFilledRect *self, uint flags);
void           gui_filled_rect_draw(GuiFilledRect *self);
void           gui_filled_rect_get_bounds(int out_rect, GuiFilledRect *self);
void           gui_filled_rect_draw_clipped(GuiFilledRect *self, uint32_t unused_flag);
void           gui_filled_rect_set_rect(GuiFilledRect *self, uint16_t width, uint16_t height, uint16_t color_idx);
void           gui_filled_rect_set_color(GuiFilledRect *self, uint16_t color_idx);
void           gui_filled_rect_set_size(GuiFilledRect *self, uint16_t width, uint16_t height);
void           gui_filled_rect_draw_hw(GuiFilledRect *self);
void           gui_filled_rect_draw_sw(GuiFilledRect *self);

#endif /* GUI_FILLED_RECT_H */
