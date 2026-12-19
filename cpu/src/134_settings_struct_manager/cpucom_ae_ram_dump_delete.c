/* @k10d cpucom_ae_ram_dump_delete @ 0x1045fde8
 * name: verified (structural evidence: stores vtable 0x105a6d44 to *this; heap_free(this) under (param_2 & 1))
 * unit: 134_settings_struct_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105a6d44 (vtable 0x105a6d44): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105a6d44 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void cpucom_ae_ram_dump_delete(cls_105a6d44 *param_1,uint param_2)

{
  if (param_1 != (cls_105a6d44 *)0x0) {
    param_1->field_0x0 = (uint32_t)&DAT_105a6d44/*ROM*/;
    reset_vtable_and_free_if_flagged_10496932((void *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
