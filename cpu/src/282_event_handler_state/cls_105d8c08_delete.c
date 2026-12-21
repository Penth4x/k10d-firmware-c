/* @k10d cls_105d8c08_delete @ 0x10526366
 * name: verified (structural evidence: stores vtable 0x105d8c08 to *this; heap_free(this) under (param_2 & 1))
 * unit: 282_event_handler_state (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d8c08 (vtable 0x105d8c08): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d8c08 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
void cls_105d8c08_delete(cls_105d8c08 *param_1,uint param_2)

{
  if (param_1 != (cls_105d8c08 *)0x0) {
    param_1->field_0x0 = (uint)(uintptr_t)&DAT_105d8c08/*ROM*/;
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
