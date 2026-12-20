/* @k10d cls_10621c8c_delete @ 0x1053640c
 * name: verified (structural evidence: stores vtable 0x10621c8c to *this; heap_free(this) under (param_2 & 1))
 * unit: 294_runtime_lib_fatfs_lens_update (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10621c8c (vtable 0x10621c8c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10621c8c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

void cls_10621c8c_delete(cls_10621c8c *param_1,uint param_2)

{
  if (param_1 != (cls_10621c8c *)0x0) {
    param_1->field_0x48 = (uint)(uintptr_t)&DAT_10621c8c;
    svc_screen_base_delete((SvcScreenBase *)(uintptr_t)((int)(uintptr_t)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
