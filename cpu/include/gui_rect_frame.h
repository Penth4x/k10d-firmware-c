/* ---------------------------------------------------------------------------
 * gui_rect_frame.h — GuiRectFrame class (vtable 0x105b3cfc, 0x30 bytes, 5 methods)
 *
 * Bordered rectangle primitive inheriting from GuiDrawable/cls_105b3d9c (Unit 187).
 * --------------------------------------------------------------------------- */
#ifndef GUI_RECT_FRAME_H
#define GUI_RECT_FRAME_H

#include <stddef.h>
#include <stdint.h>
#include "frv_intrinsics.h"
#include "gui_drawable.h"

typedef struct GuiRectFrame {
  GuiDrawable base;         /* +0x00..+0x23 (vtable @ +0x20 = &DAT_105b3cfc) */
  uint16_t    fill_color;   /* +0x24 */
  uint16_t    width;        /* +0x26 */
  uint16_t    height;       /* +0x28 */
  uint16_t    _pad_2a;      /* +0x2a */
  uint16_t    border_width; /* +0x2c (default 4) */
  uint16_t    _pad_2e;      /* +0x2e */
} GuiRectFrame;

_Static_assert(offsetof(GuiRectFrame, base)         == 0x00, "GuiRectFrame.base");
_Static_assert(offsetof(GuiRectFrame, width)        == 0x26, "GuiRectFrame.width");
_Static_assert(offsetof(GuiRectFrame, height)       == 0x28, "GuiRectFrame.height");
_Static_assert(offsetof(GuiRectFrame, border_width) == 0x2c, "GuiRectFrame.border_width");
_Static_assert(sizeof(GuiRectFrame)                 == 0x30, "GuiRectFrame size");

GuiRectFrame *gui_rect_frame_new(GuiRectFrame *self);
GuiRectFrame *gui_rect_frame_new_init(GuiRectFrame *self, void *geom_src, uint32_t x, uint32_t y,
                                      uint32_t w, uint32_t h, uint16_t border_w, uint32_t arg8,
                                      byte color_a, byte color_b);
void          gui_rect_frame_delete(GuiRectFrame *self, uint flags);
void          gui_rect_frame_draw(GuiRectFrame *self);
void          gui_rect_frame_get_bounds(int out_rect, GuiRectFrame *self);
void          gui_rect_frame_set_size_color(GuiRectFrame *self, uint16_t width, uint16_t height,
                                            uint16_t border_width, uint16_t fill_color);
void          gui_rect_frame_set_border_width(GuiRectFrame *self, uint16_t border_width);
void          gui_rect_frame_fill_yuv420(GuiRectFrame *self, int x, int y, int w, ushort h);

#endif /* GUI_RECT_FRAME_H */
