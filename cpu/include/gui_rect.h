/* ---------------------------------------------------------------------------
 * gui_rect.h — GuiRect widget class (vtable 0x105b4bbc, 0x10 bytes, 6 methods)
 *
 * Rectangular primitive widget extending GuiLeaf / GuiComponent.
 * --------------------------------------------------------------------------- */
#ifndef GUI_RECT_H
#define GUI_RECT_H

#include "gui_leaf.h"

typedef GuiLeaf GuiRect;

GuiRect *gui_rect_new(GuiRect *self);
void     gui_rect_delete(GuiRect *self, uint flags);
void     gui_rect_set_color(GuiRect *self, uint16_t color);
void     gui_rect_set_size(GuiRect *self, uint32_t *size_words);
void     gui_rect_set_bounds(GuiRect *self, uint32_t x, uint32_t y, uint32_t w,
                             uint16_t h, uint16_t extra);
void     gui_rect_clamp_min_size(GuiRect *self, ushort *width, ushort *height);

#endif /* GUI_RECT_H */
