/* ---------------------------------------------------------------------------
 * gui_leaf.h — GuiLeaf widget class (vtable 0x105b49ec, 0x10 bytes, 11 methods)
 *
 * Non-focusable leaf display element extending GuiComponent.
 * --------------------------------------------------------------------------- */
#ifndef GUI_LEAF_H
#define GUI_LEAF_H

#include "gui_component.h"

typedef GuiComponent GuiLeaf;

GuiLeaf *gui_leaf_new(GuiLeaf *self);
void     gui_leaf_delete(GuiLeaf *self, uint flags);
uint32_t gui_leaf_noop_slot7(uint32_t val);
void     gui_leaf_mark_dirty_if_visible(GuiLeaf *self);
uint8_t  gui_leaf_is_dirty(GuiLeaf *self);
void     gui_leaf_render(GuiLeaf *self);
void     gui_leaf_set_visible(GuiLeaf *self, uint8_t visible);
uint32_t gui_leaf_stub_false_a(void);
uint32_t gui_leaf_stub_false_b(void);
uint32_t gui_leaf_noop_slot19(uint32_t val);
uint32_t gui_leaf_stub_false_c(void);

#endif /* GUI_LEAF_H */
