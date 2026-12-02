/* @k10d cls_105bc4d8_delete @ 0x104dff86
 * name: verified (structural evidence: stores vtable 0x105bc4d8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 250_param_node_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bc4d8 (vtable 0x105bc4d8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bc4d8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105bc4d8_delete(cls_105bc4d8 *param_1,uint param_2)

{
  if (param_1 != (cls_105bc4d8 *)0x0) {
    param_1->field_0x40 = 0x105bc4d8/*ROM*/;
    cls_105bbeb0_delete((int)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
