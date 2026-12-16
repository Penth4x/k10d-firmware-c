/* @k10d cls_105b38f0_delete @ 0x10489a08
 * name: verified (structural evidence: stores vtable 0x105b38f0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b38f0 (vtable 0x105b38f0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b38f0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105b38f0_delete(cls_105b38f0 *param_1,uint param_2)

{
  if (param_1 != (cls_105b38f0 *)0x0) {
    param_1->field_0x0 = (uint32_t)0x105b38f0/*ROM*/;
    reset_vtable_and_free_if_owned_1048951e(&param_1->base_105b3830,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
