/* @k10d cls_10557c18_delete @ 0x1036b204
 * name: verified (structural evidence: stores vtable 0x10557c18 to *this; heap_free(this) under (param_2 & 1))
 * unit: 018_settings_block_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10557c18 (vtable 0x10557c18): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10557c18 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_10557c18_delete(cls_10557c18 *param_1,uint param_2)

{
  if (param_1 != (cls_10557c18 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_10557c18/*ROM*/;
    cls_10559678_delete((cls_10559678 *)&param_1->field_0x14,2);
    cls_10557c88_delete((cls_10557c88 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
