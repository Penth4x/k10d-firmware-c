/* ---------------------------------------------------------------------------
 * gui_item.h — GuiItem widget class (vtable 0x105b48dc, 0x48 bytes, 21 methods)
 *
 * Interactive GUI element extending GuiComponent with focusability, active
 * state, listener callbacks, child sub-items, and directional navigation links.
 * --------------------------------------------------------------------------- */
#ifndef GUI_ITEM_H
#define GUI_ITEM_H

#include "gui_component.h"

GuiItem *gui_item_new(GuiItem *self);
void     gui_item_delete(GuiItem *self, uint flags);
void     gui_item_set_active(GuiItem *self, uint8_t val);
void     gui_item_set_focusable(GuiItem *self, uint8_t val);
uint32_t gui_item_add_sub_item(GuiItem *self, void *child);
void     graph_link_nextprev(GuiItem *self, int node_a, int node_b, void *arg4);
GuiItem *gui_item_find_by_id(GuiItem *self, int id);
void     gui_item_set_sub_items_dirty(GuiItem *self, uint32_t flags);
void     gui_item_on_focus_gain(GuiItem *self);
void     gui_item_on_focus_blur(GuiItem *self);
void     gui_item_render(GuiItem *self);
char     gui_item_is_any_dirty(GuiItem *self);
void     gui_item_set_visible(GuiItem *self, uint8_t visible);
bool     gui_item_is_active(GuiItem *self);
bool     gui_item_is_focusable(GuiItem *self);
void     gui_item_set_listener(GuiItem *self, uint32_t listener);
uint32_t gui_item_find_next_link(GuiItem *self, int key_dir);
void     gui_item_deactivate_sub_items(GuiItem *self);
uint32_t gui_item_listener_get_default_focus(GuiItem *self, uint32_t arg);
void     gui_item_listener_on_focus_gain(GuiItem *self);
void     gui_item_listener_on_focus_blur(GuiItem *self);

#endif /* GUI_ITEM_H */
