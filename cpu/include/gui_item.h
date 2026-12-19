/* ---------------------------------------------------------------------------
 * gui_item.h — GuiItem widget class (vtable 0x105b48dc, 0x48 bytes, 21 methods)
 *
 * Interactive GUI element extending GuiComponent with focusability, active
 * state, listener callbacks, child sub-items, and directional navigation links.
 * --------------------------------------------------------------------------- */
#ifndef GUI_ITEM_H
#define GUI_ITEM_H

#include "gui_component.h"

/* ---------------------------------------------------------------------------
 * GuiItem — cls_105b48dc, 0x48 bytes
 * --------------------------------------------------------------------------- */

typedef struct GuiItem {
  GuiComponent base;            /* +0x00..+0x0f                             */
  void        *listener;        /* +0x10: listener object (vt[2]=get_default_focus_id,
                                   vt[3]=on_focus_gain, vt[4]=on_focus_blur)     */
  uint8_t      focusable;       /* +0x14: can receive focus (init 1)        */
  uint8_t      active_state;    /* +0x15: currently active (init 1)         */
  uint8_t      _pad_16[2];      /* +0x16..+0x17                             */
  GuiPtrVec    sub_items;       /* +0x18..+0x2f: sub-item pointer vector    */
  GuiPtrVec    next_links;      /* +0x30..+0x47: next/prev link vector      */
} GuiItem;

typedef char _gui_item_size_check[(sizeof(GuiItem) == 0x48) ? 1 : -1];
typedef char _gui_item_off_listener_check[(offsetof(GuiItem, listener) == 0x10) ? 1 : -1];
typedef char _gui_item_off_focusable_check[(offsetof(GuiItem, focusable) == 0x14) ? 1 : -1];
typedef char _gui_item_off_active_check[(offsetof(GuiItem, active_state) == 0x15) ? 1 : -1];
typedef char _gui_item_off_subitems_check[(offsetof(GuiItem, sub_items) == 0x18) ? 1 : -1];
typedef char _gui_item_off_nextlinks_check[(offsetof(GuiItem, next_links) == 0x30) ? 1 : -1];

/* ---------------------------------------------------------------------------
 * GuiNextLink — 0x08 bytes (element of GuiItem.next_links array)
 * --------------------------------------------------------------------------- */

typedef struct GuiNextLink {
  void    *target;              /* +0x00: target component                  */
  int      key_dir;             /* +0x04: key direction for navigation      */
} GuiNextLink;

typedef char _gui_nextlink_size_check[(sizeof(GuiNextLink) == 0x08) ? 1 : -1];
typedef char _gui_nextlink_off_target_check[(offsetof(GuiNextLink, target) == 0x00) ? 1 : -1];
typedef char _gui_nextlink_off_keydir_check[(offsetof(GuiNextLink, key_dir) == 0x04) ? 1 : -1];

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
