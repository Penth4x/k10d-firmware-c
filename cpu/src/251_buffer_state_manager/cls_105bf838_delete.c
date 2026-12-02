/* @k10d cls_105bf838_delete @ 0x104e3096
 * name: verified (structural evidence: stores vtable 0x105bf838 to *this; heap_free(this) under (param_2 & 1))
 * unit: 251_buffer_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bf838 (vtable 0x105bf838): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bf838 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105bf838_delete(cls_105bf838 *param_1,uint param_2)

{
  if (param_1 != (cls_105bf838 *)0x0) {
    param_1->field_0x14 = (uintptr_t)((void *)0x105bf838/*ROM*/);
    if (param_1->field_0x18 != 0) {
      heap_free((void *)param_1->field_0x18);
    }
    reset_vtable_and_free_if_owned_104df8f6((int)(param_1),(uint)(0));
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
