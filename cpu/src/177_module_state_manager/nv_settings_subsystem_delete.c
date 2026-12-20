/* @k10d nv_settings_subsystem_delete @ 0x10484362
 * name: verified (structural evidence: stores vtable 0x105ab8d4 to *this; heap_free(this) under (param_2 & 1))
 * unit: 177_module_state_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105ab8d4 (vtable 0x105ab8d4): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105ab8d4 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void nv_settings_subsystem_delete(cls_105ab8d4 *param_1,uint param_2)

{
  if (param_1 != (cls_105ab8d4 *)0x0) {
    *(uint32_t *)&param_1->field_0x0 = (uint32_t)&DAT_105ab8d4/*ROM*/;
    nv_settings_subsystem_stop(param_1);
    reset_vtable_and_free_if_owned_1042792a((void *)&param_1->field_0x0,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
