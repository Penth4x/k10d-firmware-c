/* @k10d konami_s2_delete @ 0x104897c2
 * name: verified (structural evidence: stores vtable 0x105b38b0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 184_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b38b0 (vtable 0x105b38b0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b38b0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void konami_s2_delete(cls_105b38b0 *param_1,uint param_2)

{
  if (param_1 != (cls_105b38b0 *)0x0) {
    param_1->field_0x0 = (uintptr_t)((void *)0x105b38b0/*ROM*/);
    konami_state_delete(&param_1->base_105b3830,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
