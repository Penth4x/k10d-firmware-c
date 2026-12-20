/* @k10d dcf_ext_registry_delete @ 0x1047df0a
 * name: verified (structural evidence: stores vtable 0x105aae0c to *this; heap_free(this) under (param_2 & 1))
 * unit: 169_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aae0c (vtable 0x105aae0c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aae0c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ptr_vec.h"

void dcf_ext_registry_delete(cls_105aae0c *param_1, uint param_2)

{
  if (param_1 != (cls_105aae0c *)0x0) {
    param_1->field_0x0 = 0x105aae0c/*ROM*/;
    ptr_vec_delete((PtrVec *)((char *)param_1 + 0x4), 2);
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
