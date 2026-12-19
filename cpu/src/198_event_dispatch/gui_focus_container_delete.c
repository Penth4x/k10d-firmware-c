/* @k10d gui_focus_container_delete @ 0x10493fa8
 * name: verified (structural evidence: stores vtable 0x105b47b4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b47b4 (vtable 0x105b47b4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b47b4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_focus_container_delete(cls_105b47b4 *raw_self, uint flags)
{
  GuiContainer *self;

  if (raw_self != (cls_105b47b4 *)0x0) {
    self = (GuiContainer *)(void *)raw_self;
    self->base.base.vtable = (const vtbl_entry *)GUI_VTABLE_FOCUS;
    gui_container_delete((cls_105b44b4 *)raw_self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
