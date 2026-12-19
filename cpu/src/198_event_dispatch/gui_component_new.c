/* @k10d gui_component_new @ 0x10493d10
 * name: verified (structural evidence: heap_alloc(0x10) when NULL; stores vtable 0x105b45e4; returns param_1)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b45e4 (vtable 0x105b45e4, 0x10 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x10) when NULL; stores vtable 0x105b45e4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_component_new(cls_105b45e4 *this_ptr)
{
  GuiComponent *self;

  if (this_ptr != NULL ||
      (this_ptr = (cls_105b45e4 *)heap_alloc((void *)0x10), this_ptr != NULL)) {
    self = (GuiComponent *)(void *)this_ptr;
    self->vtable = (const vtbl_entry *)GUI_VTABLE_COMPONENT;
    self->drawable = (void *)0;
    self->component_id = 0;
    self->visible = 1;
    self->dirty = 0;
  }
}
