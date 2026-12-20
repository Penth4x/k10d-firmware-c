/* ---------------------------------------------------------------------------
 * gui_container.h — GuiContainer widget class (vtable 0x105b44b4, 0x68 bytes, 20 methods)
 *
 * Container extending GuiItem with child component vector, focused-item
 * pointer, and directional focus navigation.
 * --------------------------------------------------------------------------- */
#ifndef GUI_CONTAINER_H
#define GUI_CONTAINER_H

#include "gui_item.h"

/* ---------------------------------------------------------------------------
 * GuiContainer — cls_105b44b4, 0x68 bytes
 * --------------------------------------------------------------------------- */

typedef struct GuiContainer {
  GuiItem        base;          /* +0x00..+0x47                             */
  GuiPtrVec      children;      /* +0x48..+0x5f: child component vector     */
  GuiComponent **focused_item;  /* +0x60: pointer into children array       */
  uint8_t        nav_enabled;   /* +0x64: navigation enabled (init 1)       */
  uint8_t        _pad_65[3];    /* +0x65..+0x67                             */
} GuiContainer;

typedef char _gui_cont_size_check[(sizeof(GuiContainer) == 0x68) ? 1 : -1];
typedef char _gui_cont_off_children_check[(offsetof(GuiContainer, children) == 0x48) ? 1 : -1];
typedef char _gui_cont_off_focused_check[(offsetof(GuiContainer, focused_item) == 0x60) ? 1 : -1];
typedef char _gui_cont_off_nav_check[(offsetof(GuiContainer, nav_enabled) == 0x64) ? 1 : -1];

GuiContainer  *gui_container_new(GuiContainer *self);
void           gui_container_delete(GuiContainer *self, uint flags);
void           gui_container_on_enter(GuiContainer *self);
void           gui_container_draw_children(GuiContainer *self);
uint           gui_container_is_any_dirty(GuiContainer *self);
void           gui_container_on_exit(GuiContainer *self);
void           gui_container_reset_children(GuiContainer *self);
int            gui_container_handle_input(GuiContainer *self, uint32_t input);
void           gui_container_broadcast_slot19(GuiContainer *self, uint32_t arg);
void           gui_container_set_children_dirty(GuiContainer *self, uint32_t val);
void           gui_container_update_children(GuiContainer *self);
uint32_t       gui_container_check_children_dirty(GuiContainer *self);
GuiComponent  *gui_container_find_by_id(GuiContainer *self, int id);
void           gui_container_broadcast_slot1(GuiContainer *self, uint32_t arg);
int            gui_container_get_drawable(GuiContainer *self);
GuiComponent **gui_container_find_default_focus(GuiContainer *self);
void           gui_container_blur_focused(GuiContainer *self);
void           gui_container_focus_selected(GuiContainer *self);
uint32_t       gui_container_contains_child(GuiContainer *self, int child_id);
uint32_t       gui_container_set_focus(GuiContainer *self, int child_id);

/* ── GuiContainer front methods (typed, Units 196+197) ───────────── */
void           gui_container_add_child(void *self, void *child, void *param_3, void *param_4);
void           gui_container_set_children_active(GuiContainer *self, uint32_t active);
void           gui_container_set_children_focusable(GuiContainer *self, uint32_t focusable);
void           gui_container_set_nav_enabled(GuiContainer *self, uint8_t enabled);

#endif /* GUI_CONTAINER_H */
