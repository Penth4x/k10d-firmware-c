/* ---------------------------------------------------------------------------
 * gui_bevel_rect.h — GuiBevelRect (vtable 0x105b3e68, 0x2c bytes, 9 methods)
 *
 * 3D raised/beveled rectangle panel drawable (Unit 191). Inherits GuiFilledRect
 * (0x2c bytes); draws shadow (w x h), highlight ((w-4) x (h-4)), and interior
 * face ((x+4, y+4, w-8, h-8)) via 9-region HW blitter or SW plane fill.
 * --------------------------------------------------------------------------- */
#ifndef GUI_BEVEL_RECT_H
#define GUI_BEVEL_RECT_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "gui_filled_rect.h"

typedef struct GuiBevelRect {
  GuiFilledRect base;  /* +0x00..+0x2b (vtable @ +0x20 = &DAT_105b3e68) */
} GuiBevelRect;

_Static_assert(offsetof(GuiBevelRect, base) == 0x00, "GuiBevelRect.base");
_Static_assert(sizeof(GuiBevelRect)         == 0x2c, "GuiBevelRect size");

GuiBevelRect *gui_bevel_rect_new(GuiBevelRect *self);
GuiBevelRect *gui_bevel_rect_new_init(GuiBevelRect *self, void *geom_src,
                                      uint32_t x, uint32_t y,
                                      uint32_t unused_5, uint32_t unused_6, uint32_t unused_7,
                                      byte width, byte height);
void          gui_bevel_rect_delete(GuiBevelRect *self, uint flags);
void          gui_bevel_rect_draw(GuiBevelRect *self);
void          gui_bevel_rect_get_bounds(int out_rect, GuiBevelRect *self);
void          gui_bevel_rect_set_rect(GuiBevelRect *self, uint16_t width, uint16_t height, uint16_t color_idx);
void          gui_bevel_rect_draw_hw(GuiBevelRect *self);
void          gui_bevel_rect_draw_sw(GuiBevelRect *self);
void          gui_bevel_rect_fill_plane(GuiBevelRect *self, uint8_t *dst, uint8_t val,
                                        int width, ushort height, ushort stride);

#endif /* GUI_BEVEL_RECT_H */
