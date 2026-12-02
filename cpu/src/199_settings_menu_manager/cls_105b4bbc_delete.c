/* @k10d cls_105b4bbc_delete @ 0x10494b3a
 * name: verified (structural evidence: stores vtable 0x105b4bbc to *this; heap_free(this) under (param_2 & 1))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b4bbc (vtable 0x105b4bbc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b4bbc to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cls_105b4bbc_delete(cls_105b4bbc *param_1,uint param_2)

{
  if (param_1 != (cls_105b4bbc *)0x0) {
    param_1->field_0xc = (uint)(uint32_t *)&DAT_105b4bbc/*ROM*/;
    cls_105b49ec_delete((cls_105b49ec *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
