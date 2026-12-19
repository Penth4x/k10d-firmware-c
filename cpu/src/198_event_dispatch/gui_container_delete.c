/* @k10d gui_container_delete @ 0x10493524
 * name: verified (structural evidence: stores vtable 0x105b44b4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b44b4 (vtable 0x105b44b4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b44b4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_component.h"

void gui_container_delete(cls_105b44b4 *raw_self, uint flags)
{
  GuiContainer *self;
  int *child_ptr;

  if (raw_self != (cls_105b44b4 *)0x0) {
    self = (GuiContainer *)(void *)raw_self;
    self->base.base.vtable = (const vtbl_entry *)GUI_VTABLE_CONTAINER;

    child_ptr = (int *)self->children.begin;
    if ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end) {
      do {
        heap_free((void *)*child_ptr);
        child_ptr = child_ptr + 1;
      } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
    }

    cls_105a5c2c_delete((cls_105a5c2c *)&self->children, 2);
    gui_item_delete((GuiItem *)(void *)(raw_self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
