/* @k10d cls_105d7168_delete @ 0x10520a4a
 * name: verified (structural evidence: stores vtable 0x105d7168 to *this; heap_free(this) under (param_2 & 1))
 * unit: 279_settings_handle_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105d7168 (vtable 0x105d7168): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105d7168 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "nv_settings_block_base.h"

void cls_105d7168_delete(cls_105d7168 *param_1,uint param_2)

{
  if (param_1 != (cls_105d7168 *)0x0) {
    param_1->field_0x0 = (uint)(uintptr_t)&DAT_105d7168/*ROM*/;
    nv_settings_block_base_delete((NvSettingsBlockBase *)&param_1->base_105ab830, 0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
