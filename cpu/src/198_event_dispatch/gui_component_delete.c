/* @k10d gui_component_delete @ 0x10493d46
 * name: verified (structural evidence: stores vtable 0x105b45e4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b45e4 (vtable 0x105b45e4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b45e4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_component_delete(cls_105b45e4 *raw_self, uint flags)
{
  GuiComponent *self;

  if (raw_self != (cls_105b45e4 *)0x0) {
    self = (GuiComponent *)(void *)raw_self;
    self->vtable = (const vtbl_entry *)GUI_VTABLE_COMPONENT;
    if (self->drawable != (void *)0) {
      /* Drawable vtable pointer is stored at *(drawable + 0x20), slot 1 deleting dtor */
      const vtbl_entry *vt = gui_drawable_vtable(self->drawable);
      vt[1].fn((int)self->drawable + (int)*(const short *)((const char *)vt + 8), 3);
    }
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
