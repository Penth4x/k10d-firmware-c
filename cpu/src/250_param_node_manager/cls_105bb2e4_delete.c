/* @k10d cls_105bb2e4_delete @ 0x104df196
 * name: verified (structural evidence: stores vtable 0x105bb2e4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 250_param_node_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105bb2e4 (vtable 0x105bb2e4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105bb2e4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "object_base.h"
void cls_105bb2e4_delete(cls_105bb2e4 *param_1,uint param_2)

{
  if (param_1 != (cls_105bb2e4 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105bb2e4/*ROM*/;
    object_base_delete((ObjectBase *)(void *)((void *)&param_1->field_0x0), 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
