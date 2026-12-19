/* ---------------------------------------------------------------------------
 * gui_rounded_rect.h — GuiRoundedRect widget class (0x10 bytes, vtable 0x105b4ef0)
 *
 * Rounded-rectangle widget inheriting from GuiRect / GuiLeaf / GuiComponent.
 * --------------------------------------------------------------------------- */
#ifndef GUI_ROUNDED_RECT_H
#define GUI_ROUNDED_RECT_H

#include "gui_component.h"

typedef GuiComponent GuiRoundedRect;

GuiRoundedRect *gui_rounded_rect_new(GuiRoundedRect *self);
void            gui_rounded_rect_delete(GuiRoundedRect *self, uint flags);
void            gui_rounded_rect_clamp_min_size(GuiRoundedRect *self, ushort *width, ushort *height);

#endif /* GUI_ROUNDED_RECT_H */
