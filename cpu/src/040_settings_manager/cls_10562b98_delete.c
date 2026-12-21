/* @k10d cls_10562b98_delete @ 0x10394432
 * name: verified (structural evidence: stores vtable 0x10562b98 to *this; heap_free(this) under (param_2 & 1))
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10562b98 (vtable 0x10562b98): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10562b98 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
void cls_10562b98_delete(cls_10562b98 *param_1,uint param_2)

{
  if (param_1 != (cls_10562b98 *)0x0) {
    param_1->field_0x0 = (uint32_t)&DAT_10562b98/*ROM*/;
    state_listener_base_delete((StateListenerBase *)(void *)(uintptr_t)(&param_1->base_1059e478),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
