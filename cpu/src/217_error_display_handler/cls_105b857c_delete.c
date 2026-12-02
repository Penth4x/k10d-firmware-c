/* @k10d cls_105b857c_delete @ 0x104b521a
 * name: verified (structural evidence: stores vtable 0x105b857c to *this; heap_free(this) under (param_2 & 1))
 * unit: 217_error_display_handler (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b857c (vtable 0x105b857c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b857c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105b857c_delete(cls_105b857c *param_1,uint param_2)

{
  if (param_1 != (cls_105b857c *)0x0) {
    param_1->field_0x0 = (uint)&DAT_105b857c/*ROM*/;
    release_owned_object_slot_104b5184(param_1);
    reset_vtable_and_free_if_owned_1042792a(&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
