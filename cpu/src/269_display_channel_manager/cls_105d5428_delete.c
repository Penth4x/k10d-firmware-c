/* @k10d cls_105d5428_delete @ 0x1050a812
 * name: verified (structural evidence: stores vtable 0x105d5428 to *this; heap_free(this) under (param_2 & 1))
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d5428 (vtable 0x105d5428): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d5428 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
void cls_105d5428_delete(cls_105d5428 *param_1,uint param_2)

{
  if (param_1 != (cls_105d5428 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d5428/*ROM*/);
    param_1->field_0x4 = 0x105d5458/*ROM*/;
    reset_vtable_and_free_if_owned_104ec364(&param_1->base_105c2a40,0);
    subsystem_base_delete((SubsystemBase *)(void *)(uintptr_t)(&param_1->base_1059e4e0),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
