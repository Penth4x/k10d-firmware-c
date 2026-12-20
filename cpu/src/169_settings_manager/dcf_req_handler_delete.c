/* @k10d dcf_req_handler_delete @ 0x1047d6e0
 * name: verified (structural evidence: stores vtable 0x105aacd8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aacd8 (vtable 0x105aacd8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aacd8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_req_handler_delete(cls_105aacd8 *param_1, uint param_2)

{
  if (param_1 != (cls_105aacd8 *)0x0) {
    param_1->field_0x0 = 0x105aacd8/*ROM*/;
    reset_vtable_and_free_if_flagged_10428264(&param_1->base_1059e4e0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
