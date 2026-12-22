/* @k10d cls_105c1150_delete @ 0x104e6468
 * name: verified (structural evidence: stores vtable 0x105c1150 to *this; heap_free(this) under (param_2 & 1))
 * unit: 253_factory_screen_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105c1150 (vtable 0x105c1150): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105c1150 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_buf_ops_a.h"

void cls_105c1150_delete(cls_105c1150 *param_1,uint param_2)

{
  if (param_1 != (cls_105c1150 *)0x0) {
    param_1->field_0x18 = 0x105c1150/*ROM*/;
    reset_vtable_and_free_if_flagged_104e33c2(param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
