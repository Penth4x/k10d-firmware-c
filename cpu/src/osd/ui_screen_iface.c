#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "object_base.h"
#include "ui_screen_iface.h"

/* @k10d ui_screen_iface_new @ 0x10496868
 * name: verified (structural evidence: heap_alloc(0x4) when NULL; stores vtable 0x105b51ec; returns param_1)
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b51ec (vtable 0x105b51ec, 0x4 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x4) when NULL; stores vtable 0x105b51ec; returns param_1
 * @end */

UiScreenInterface * ui_screen_iface_new(UiScreenInterface *self)
{
  if (self == NULL) {
    self = (UiScreenInterface *)heap_alloc((void *)4);
    if (self == NULL)
      return NULL;
  }
  ui_event_iface_base_new((UiEventIfaceBase *)(void *)((cls_1059e490 *)self));
  self->vtable = (uint32_t)&DAT_105b51ec;
  return self;
}

/* @k10d ui_screen_iface_delete @ 0x1049689c
 * name: verified (structural evidence: stores vtable 0x105b51ec to *this; heap_free(this) under (param_2 & 1))
 * unit: 200_menu_event_router (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b51ec (vtable 0x105b51ec): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b51ec to *this; heap_free(this) under (param_2 & 1)
 * @end */

void ui_screen_iface_delete(UiScreenInterface *self,uint param_2)

{
  if (self != (UiScreenInterface *)0x0) {
    self->vtable = (uintptr_t)(&DAT_105b51ec/*ROM*/);
    ui_event_iface_base_delete((UiEventIfaceBase *)(void *)((cls_1059e490 *)self), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}
