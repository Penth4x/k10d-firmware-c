/* ---------------------------------------------------------------------------
 * gui_item.c — GuiItem widget class (vtable 0x105b48dc, 0x48 bytes, 21 methods)
 *
 * Methods (in ROM address order):
 *   gui_item_set_active                 @ 0x10494170
 *   gui_item_set_focusable              @ 0x1049417c
 *   gui_item_add_sub_item               @ 0x10494188
 *   graph_link_nextprev                 @ 0x104941c2
 *   gui_item_new                        @ 0x10494224
 *   gui_item_delete                     @ 0x10494286
 *   gui_item_find_by_id                 @ 0x1049432e
 *   gui_item_set_sub_items_dirty        @ 0x10494388
 *   gui_item_on_focus_gain              @ 0x104943d2
 *   gui_item_on_focus_blur              @ 0x10494432
 *   gui_item_render                     @ 0x10494486
 *   gui_item_is_any_dirty               @ 0x1049454a
 *   gui_item_set_visible                @ 0x10494596
 *   gui_item_is_active                  @ 0x104945de
 *   gui_item_is_focusable               @ 0x104945f0
 *   gui_item_set_listener               @ 0x10494608
 *   gui_item_find_next_link             @ 0x1049460e
 *   gui_item_deactivate_sub_items       @ 0x1049463e
 *   gui_item_listener_get_default_focus @ 0x1049467c
 *   gui_item_listener_on_focus_gain     @ 0x104946a2
 *   gui_item_listener_on_focus_blur     @ 0x104946c6
 * --------------------------------------------------------------------------- */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"

/* @k10d gui_item_set_active @ 0x10494170
 * name: verified (sets active_state and marks dirty)
 * unit: 198_event_dispatch
 * purpose:
 *   Updates the item's active flag and marks it dirty.
 * @end */
void gui_item_set_active(GuiItem *self, uint8_t val)
{
  self->active_state = val;
  self->base.dirty = 1;
}

/* @k10d gui_item_set_focusable @ 0x1049417c
 * name: verified (sets focusable flag and marks dirty)
 * unit: 198_event_dispatch
 * purpose:
 *   Updates the item's focusable flag and marks it dirty.
 * @end */
void gui_item_set_focusable(GuiItem *self, uint8_t val)
{
  self->focusable = val;
  self->base.dirty = 1;
}

/* @k10d gui_item_add_sub_item @ 0x10494188
 * name: verified (hides child via vt[1](0) and appends to self->sub_items)
 * unit: 198_event_dispatch
 * purpose:
 *   Sets child visibility to 0 (vt[1]) and appends child to self->sub_items.
 * @end */
uint32_t gui_item_add_sub_item(GuiItem *self, void *child)
{
  GuiComponent *child_comp = (GuiComponent *)child;
  const vtbl_entry *vt = child_comp->vtable;
  int child_word = (int)(uintptr_t)child;

  vt[1].fn((int)*(const short *)((const char *)vt + 8) + child_word, 0);
  forward_struct_and_second_field((int *)(void *)&self->sub_items, &child_word);
  return 1;
}

/* @k10d graph_link_nextprev @ 0x104941c2
 * name: verified (allocates 8-byte GuiNextLink and appends to self->next_links)
 * unit: 198_event_dispatch
 * purpose:
 *   Appends a directional navigation link (target, key_dir) to self->next_links,
 *   logging a Shift-JIS diagnostic if an item is linked to itself.
 * @end */
void graph_link_nextprev(GuiItem *self, int node_a, int node_b, void *arg4)
{
  int *node_ptr;

  if (node_a == (int)(uintptr_t)self) {
    console_printf(&DAT_105b49c4/*ROM*/, (void *)node_a, (void *)node_b, arg4);
  }

  node_ptr = (int *)self->next_links.begin;
  if ((uint32_t)(uintptr_t)node_ptr != (uint32_t)(uintptr_t)self->next_links.end) {
    do {
      node_ptr = node_ptr + 1;
    } while ((uint32_t)(uintptr_t)node_ptr != (uint32_t)(uintptr_t)self->next_links.end);
  }

  node_ptr = (int *)heap_alloc((void *)8);
  *node_ptr = node_a;
  node_ptr[1] = node_b;
  forward_struct_and_second_field((int *)(void *)&self->next_links, &node_ptr);
}

/* @k10d gui_item_new @ 0x10494224
 * name: verified (structural evidence: heap_alloc(0x48) when NULL; stores vtable 0x105b48dc)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Constructor of GuiItem (0x48 bytes): constructs GuiComponent base, installs
 *   GUI_VTABLE_ITEM, initializes listener/flags, and constructs sub_items & next_links.
 * @end */
GuiItem *gui_item_new(GuiItem *self)
{
  if ((self != (GuiItem *)0) ||
      (self = (GuiItem *)heap_alloc((void *)0x48), self != (GuiItem *)0)) {
    gui_component_new((cls_105b45e4 *)(void *)self);
    self->base.vtable = (const vtbl_entry *)GUI_VTABLE_ITEM;
    self->listener = (void *)0;
    self->focusable = 1;
    self->active_state = 1;
    cls_105a5c2c_new((cls_105a5c2c *)(void *)&self->sub_items, 0);
    cls_105a5c2c_new((cls_105a5c2c *)(void *)&self->next_links, 0);
  }
  return self;
}

/* @k10d gui_item_delete @ 0x10494286
 * name: verified (structural evidence: frees next_links & sub_items, destroys vectors & base)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Deleting destructor of GuiItem: frees all link and sub-item entries, destroys
 *   vectors and GuiComponent base, and frees storage when (flags & 1) is set.
 * @end */
void gui_item_delete(GuiItem *self, uint flags)
{
  int *link_ptr;
  int *sub_ptr;

  if (self != (GuiItem *)0) {
    self->base.vtable = (const vtbl_entry *)GUI_VTABLE_ITEM;

    link_ptr = (int *)self->next_links.begin;
    if (link_ptr != (int *)self->next_links.end) {
      do {
        *(uint32_t *)*link_ptr = 0;
        heap_free((void *)*link_ptr);
        link_ptr = link_ptr + 1;
      } while (link_ptr != (int *)self->next_links.end);
    }

    sub_ptr = (int *)self->sub_items.begin;
    if ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end) {
      do {
        heap_free((void *)*sub_ptr);
        sub_ptr = sub_ptr + 1;
      } while ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end);
    }

    cls_105a5c2c_delete((cls_105a5c2c *)(void *)&self->next_links, 2);
    cls_105a5c2c_delete((cls_105a5c2c *)(void *)&self->sub_items, 2);
    gui_component_delete((cls_105b45e4 *)(void *)self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)self);
    }
  }
}

/* @k10d gui_item_find_by_id @ 0x1049432e
 * name: verified (matches self->base.component_id or searches sub_items via vt[25])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns self if component_id matches id; otherwise queries each sub-item
 *   via vtable slot 25.
 * @end */
GuiItem *gui_item_find_by_id(GuiItem *self, int id)
{
  GuiItem *result;
  void **sub_ptr;

  if (((int)self->base.component_id == id) && (self != (GuiItem *)0)) {
    return self;
  }

  sub_ptr = self->sub_items.begin;
  if (sub_ptr != self->sub_items.end) {
    do {
      GuiComponent *child = (GuiComponent *)*sub_ptr;
      const vtbl_entry *vt = child->vtable;
      result = (GuiItem *)vt[25].fn((int)(uintptr_t)child + (int)*(const short *)((const char *)vt + 200), id);
      if (result != (GuiItem *)0) {
        return result;
      }
      sub_ptr = sub_ptr + 1;
    } while (sub_ptr != self->sub_items.end);
  }
  return (GuiItem *)0;
}

/* @k10d gui_item_set_sub_items_dirty @ 0x10494388
 * name: verified (marks self dirty and broadcasts vt[21] to all sub_items)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Sets dirty on self and forwards flags to every sub-item via vtable slot 21.
 * @end */
void gui_item_set_sub_items_dirty(GuiItem *self, uint32_t flags)
{
  void **sub_ptr;

  gui_component_set_dirty((int)(uintptr_t)self, (uint8_t)flags);
  sub_ptr = self->sub_items.begin;
  if (sub_ptr != self->sub_items.end) {
    do {
      gui_comp_vcall1((GuiComponent *)*sub_ptr, 21, flags);
      sub_ptr = sub_ptr + 1;
    } while (sub_ptr != self->sub_items.end);
  }
}

/* @k10d gui_item_on_focus_gain @ 0x104943d2
 * name: verified (if focusable vt[15], shows sub_items via vt[1](1), notifies listener, marks dirty)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Handles focus gain: when vt[15] allows focus, shows all sub-items, notifies
 *   the listener, and marks the item dirty.
 * @end */
void gui_item_on_focus_gain(GuiItem *self)
{
  int slot15_result = (int)gui_comp_vcall0_ret(&self->base, 15);
  if (slot15_result != 0) {
    void **sub_ptr = self->sub_items.begin;
    if (sub_ptr != self->sub_items.end) {
      do {
        GuiComponent *child = (GuiComponent *)*sub_ptr;
        const vtbl_entry *vt = child->vtable;
        vt[1].fn((int)(uintptr_t)child + (int)*(const short *)((const char *)vt + 8), 1);
        sub_ptr = sub_ptr + 1;
      } while (sub_ptr != self->sub_items.end);
    }
    gui_item_listener_on_focus_gain(self);
    self->base.dirty = 1;
  }
}

/* @k10d gui_item_on_focus_blur @ 0x10494432
 * name: verified (if visible, hides sub_items via vt[1](0), notifies listener, marks dirty)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Handles focus blur: when visible, hides all sub-items, notifies the
 *   listener, and marks the item dirty.
 * @end */
void gui_item_on_focus_blur(GuiItem *self)
{
  if (gui_component_is_visible((int)(uintptr_t)self) != 0) {
    void **sub_ptr = self->sub_items.begin;
    if (sub_ptr != self->sub_items.end) {
      do {
        GuiComponent *child = (GuiComponent *)*sub_ptr;
        const vtbl_entry *vt = child->vtable;
        vt[1].fn((int)(uintptr_t)child + (int)*(const short *)((const char *)vt + 8), 0);
        sub_ptr = sub_ptr + 1;
      } while (sub_ptr != self->sub_items.end);
    }
    gui_item_listener_on_focus_blur(self);
    self->base.dirty = 1;
  }
}

/* @k10d gui_item_render @ 0x10494486
 * name: verified (renders visible item via vt[28] based on active/focusable state, then sub_items)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Renders the item if visible, renders all sub-items via vt[10], and clears dirty.
 * @end */
void gui_item_render(GuiItem *self)
{
  void **sub_ptr;

  if (gui_component_is_visible((int)(uintptr_t)self) != 0) {
    int slot13_result = (int)gui_comp_vcall0_ret(&self->base, 13);
    if (slot13_result == 0) {
      gui_comp_vcall1(&self->base, 28, 1);
    } else {
      int slot15_result = (int)gui_comp_vcall0_ret(&self->base, 15);
      if (slot15_result == 0) {
        gui_comp_vcall1(&self->base, 28, 0);
      } else {
        gui_comp_vcall1(&self->base, 28, 1);
      }
    }
  }

  sub_ptr = self->sub_items.begin;
  if (sub_ptr != self->sub_items.end) {
    do {
      gui_comp_vcall0((GuiComponent *)*sub_ptr, 10);
      sub_ptr = sub_ptr + 1;
    } while (sub_ptr != self->sub_items.end);
  }
  self->base.dirty = 0;
}

/* @k10d gui_item_is_any_dirty @ 0x1049454a
 * name: verified (checks self->base.dirty and all sub_items via vt[9])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns nonzero if self or any sub-item needs repainting.
 * @end */
char gui_item_is_any_dirty(GuiItem *self)
{
  void **sub_ptr;
  char result;

  result = (char)self->base.dirty;
  sub_ptr = self->sub_items.begin;
  if (sub_ptr != self->sub_items.end) {
    do {
      int child_dirty = (int)gui_comp_vcall0_ret((GuiComponent *)*sub_ptr, 9);
      result = (child_dirty != 0) || (result != '\0');
      sub_ptr = sub_ptr + 1;
    } while (sub_ptr != self->sub_items.end);
  }
  return result;
}

/* @k10d gui_item_set_visible @ 0x10494596
 * name: verified (sets visibility/dirty and hides sub_items via vt[1](0))
 * unit: 199_settings_menu_manager
 * purpose:
 *   Updates visibility, marks dirty, and hides all sub-items (vt[1](0)).
 * @end */
void gui_item_set_visible(GuiItem *self, uint8_t visible)
{
  void **sub_ptr;

  self->base.visible = visible;
  self->base.dirty = 1;
  sub_ptr = self->sub_items.begin;
  if (sub_ptr != self->sub_items.end) {
    do {
      GuiComponent *child = (GuiComponent *)*sub_ptr;
      const vtbl_entry *vt = child->vtable;
      vt[1].fn((int)(uintptr_t)child + (int)*(const short *)((const char *)vt + 8), 0);
      sub_ptr = sub_ptr + 1;
    } while (sub_ptr != self->sub_items.end);
  }
}

/* @k10d gui_item_is_active @ 0x104945de
 * name: verified (returns (active_state & visible) != 0)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns true when the item is both active and visible.
 * @end */
bool gui_item_is_active(GuiItem *self)
{
  return (self->active_state & self->base.visible) != 0;
}

/* @k10d gui_item_is_focusable @ 0x104945f0
 * name: verified (returns (focusable & active_state & visible) != 0)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Returns true when the item is focusable, active, and visible.
 * @end */
bool gui_item_is_focusable(GuiItem *self)
{
  return (self->focusable & self->active_state & self->base.visible) != 0;
}

/* @k10d gui_item_set_listener @ 0x10494608
 * name: verified (stores listener pointer at self->listener)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Attaches a listener callback object to the item.
 * @end */
void gui_item_set_listener(GuiItem *self, uint32_t listener)
{
  self->listener = (void *)(uintptr_t)listener;
}

/* @k10d gui_item_find_next_link @ 0x1049460e
 * name: verified (searches next_links vector for matching key_dir)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Looks up the navigation target for key_dir in self->next_links.
 * @end */
uint32_t gui_item_find_next_link(GuiItem *self, int key_dir)
{
  void **link_ptr = self->next_links.begin;
  if (link_ptr != self->next_links.end) {
    do {
      const GuiNextLink *link = (const GuiNextLink *)*link_ptr;
      if (link->key_dir == key_dir) {
        return (uint32_t)(uintptr_t)link->target;
      }
      link_ptr = link_ptr + 1;
    } while (link_ptr != self->next_links.end);
  }
  return 0;
}

/* @k10d gui_item_deactivate_sub_items @ 0x1049463e
 * name: verified (broadcasts vt[24] across sub_items)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Deactivates each sub-item by invoking vtable slot 24.
 * @end */
void gui_item_deactivate_sub_items(GuiItem *self)
{
  void **sub_ptr = self->sub_items.begin;
  if (sub_ptr != self->sub_items.end) {
    do {
      gui_comp_vcall0((GuiComponent *)*sub_ptr, 24);
      sub_ptr = sub_ptr + 1;
    } while (sub_ptr != self->sub_items.end);
  }
}

/* @k10d gui_item_listener_get_default_focus @ 0x1049467c
 * name: verified (queries self->listener vt[2](arg) if attached)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Queries the attached listener's default-focus callback (vt[2]).
 * @end */
uint32_t gui_item_listener_get_default_focus(GuiItem *self, uint32_t arg)
{
  int *listener = (int *)self->listener;
  if (listener == (int *)0) {
    return 0;
  }
  {
    const vtbl_entry *vt = (const vtbl_entry *)(uintptr_t)(*listener);
    return (uint32_t)vt[2].fn((int)(uintptr_t)listener + (int)vt[2].adj, arg);
  }
}

/* @k10d gui_item_listener_on_focus_gain @ 0x104946a2
 * name: verified (notifies self->listener vt[3](component_id) if attached)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Notifies the attached listener of focus gain (vt[3]).
 * @end */
void gui_item_listener_on_focus_gain(GuiItem *self)
{
  int *listener = (int *)self->listener;
  if (listener != (int *)0) {
    const vtbl_entry *vt = (const vtbl_entry *)(uintptr_t)(*listener);
    vt[3].fn((int)(uintptr_t)listener + (int)vt[3].adj, self->base.component_id);
  }
}

/* @k10d gui_item_listener_on_focus_blur @ 0x104946c6
 * name: verified (notifies self->listener vt[4](component_id) if attached)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Notifies the attached listener of focus blur (vt[4]).
 * @end */
void gui_item_listener_on_focus_blur(GuiItem *self)
{
  int *listener = (int *)self->listener;
  if (listener != (int *)0) {
    const vtbl_entry *vt = (const vtbl_entry *)(uintptr_t)(*listener);
    vt[4].fn((int)(uintptr_t)listener + (int)vt[4].adj, self->base.component_id);
  }
}
