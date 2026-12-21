/* @k10d cls_105d8b38_delete @ 0x1052220c
 * name: verified (structural evidence: stores vtable 0x105d8b38 to *this; heap_free(this) under (param_2 & 1))
 * unit: 280_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d8b38 (vtable 0x105d8b38): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d8b38 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
void cls_105d8b38_delete(cls_105d8b38 *param_1,uint param_2)

{
  if (param_1 != (cls_105d8b38 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105d8b38/*ROM*/);
    param_1->field_0x4 = 0x105d8b58/*ROM*/;
    heap_free_2((cls_105c0074 *)param_1->field_0x18);
    param_1->field_0x18 = 0;
    cls_10621c28_delete((cls_10621c28 *)&param_1->field_0x4,0);
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
