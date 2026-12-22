/* @k10d cls_105bb69c_delete @ 0x104df6cc
 * name: verified (structural evidence: stores vtable 0x105bb69c to *this; heap_free(this) under (param_2 & 1))
 * unit: 250_param_node_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bb69c (vtable 0x105bb69c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bb69c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "core_descriptor_ops.h"

void cls_105bb69c_delete(cls_105bb69c *param_1, uint param_2)

{
  if (param_1 != (cls_105bb69c *)0x0) {
    param_1->field_0x0 = 0x105bb69c/*ROM*/;
    cls_1059e87c_delete(&param_1->base_1059e87c,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
