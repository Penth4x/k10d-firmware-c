/* @k10d cls_1056328c_delete @ 0x10397e78
 * name: verified (structural evidence: stores vtable 0x1056328c to *this; heap_free(this) under (param_2 & 1))
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_1056328c (vtable 0x1056328c): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x1056328c to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_1056328c_delete(cls_1056328c *param_1,uint param_2)

{
  if (param_1 != (cls_1056328c *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_1056328c/*ROM*/;
    *(uint32_t *)&param_1->field_0x4 = (uint32_t)&DAT_105632fc/*ROM*/;
    *(uint32_t *)&param_1->field_0x8 = (uint32_t)&DAT_10563324/*ROM*/;
    cls_10563dd8_delete((cls_10563dd8 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
