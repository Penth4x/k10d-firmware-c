/* @k10d gui_item_delete @ 0x10494286
 * name: verified (structural evidence: stores vtable 0x105b48dc to *this; heap_free(this) under (param_2 & 1))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b48dc (vtable 0x105b48dc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b48dc to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_item_delete(cls_105b48dc *raw_self, uint flags)
{
  GuiItem *self;
  int *link_ptr;
  int *sub_ptr;

  if (raw_self != (cls_105b48dc *)0x0) {
    self = (GuiItem *)(void *)raw_self;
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

    cls_105a5c2c_delete((cls_105a5c2c *)&self->next_links, 2);
    cls_105a5c2c_delete((cls_105a5c2c *)&self->sub_items, 2);
    gui_component_delete((cls_105b45e4 *)raw_self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
