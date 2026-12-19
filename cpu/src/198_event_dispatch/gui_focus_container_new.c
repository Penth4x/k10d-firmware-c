/* @k10d gui_focus_container_new @ 0x10493f72
 * name: verified (structural evidence: heap_alloc(0x68) when NULL; stores vtable 0x105b47b4; returns param_1)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b47b4 (vtable 0x105b47b4, 0x68 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x68) when NULL; stores vtable 0x105b47b4; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_focus_container_new(cls_105b47b4 *raw_self)
{
  GuiContainer *self;

  if ((raw_self != (cls_105b47b4 *)0x0) ||
      (raw_self = (cls_105b47b4 *)heap_alloc((void *)0x68), raw_self != (cls_105b47b4 *)0x0)) {
    gui_container_new((cls_105b44b4 *)raw_self);
    self = (GuiContainer *)(void *)raw_self;
    self->base.base.vtable = (const vtbl_entry *)GUI_VTABLE_FOCUS;
  }
  return (int)raw_self;
}
