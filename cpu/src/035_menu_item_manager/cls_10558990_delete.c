/* @k10d cls_10558990_delete @ 0x1037ac20
 * name: verified (structural evidence: stores vtable 0x10558990 to *this; heap_free(this) under (param_2 & 1))
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_10558990 (vtable 0x10558990): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x10558990 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_10558990_delete(cls_10558990 *param_1,uint param_2)

{
  if (param_1 != (cls_10558990 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_10558990/*ROM*/;
    *(uint32_t *)&param_1->field_0x4 = (uint32_t)&DAT_10558a18/*ROM*/;
    *(uint32_t *)&param_1->field_0x8 = (uint32_t)&DAT_10558a40/*ROM*/;
    cls_10559fc0_delete((cls_10559fc0 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
