/* ---------------------------------------------------------------------------
 * gui_box.h — GuiBox widget class (vtable 0x105b4cbc, 0x10 bytes, 3 methods)
 *
 * Filled-box widget extending GuiLeaf / GuiComponent.
 * --------------------------------------------------------------------------- */
#ifndef GUI_BOX_H
#define GUI_BOX_H

#include "gui_leaf.h"

typedef GuiLeaf GuiBox;

GuiBox *gui_box_new(GuiBox *self);
void    gui_box_delete(GuiBox *self, uint flags);
void    gui_box_set_fill_color(GuiBox *self, uint32_t color);

#endif /* GUI_BOX_H */
