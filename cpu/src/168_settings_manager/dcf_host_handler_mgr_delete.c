/* @k10d dcf_host_handler_mgr_delete @ 0x1047d128
 * name: verified (structural evidence: stores vtable 0x105aabd0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 168_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105aabd0 (vtable 0x105aabd0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105aabd0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dcf_host_handler_mgr_delete(cls_105aabd0 *param_1,uint param_2)

{
  if (param_1 != (cls_105aabd0 *)0x0) {
    *(void **)&param_1->field_0x0 = (void *)0x105aabd0/*ROM*/;
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
