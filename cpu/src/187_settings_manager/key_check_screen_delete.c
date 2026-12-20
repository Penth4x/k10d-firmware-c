/* @k10d key_check_screen_delete @ 0x1048a9c4
 * name: verified (structural evidence: stores vtable 0x105b3ae4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 187_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b3ae4 (vtable 0x105b3ae4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b3ae4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "svc_screen_base.h"

void key_check_screen_delete(cls_105b3ae4 *param_1,uint param_2)

{
  if (param_1 != (cls_105b3ae4 *)0x0) {
    *(uint32_t *)&param_1->field_0x48 = (uint32_t)&DAT_105b3ae4/*ROM*/;
    svc_screen_base_delete((SvcScreenBase *)(uintptr_t)((int)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
