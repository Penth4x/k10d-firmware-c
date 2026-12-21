/* @k10d cls_105b7798_delete @ 0x104aeb56
 * name: verified (structural evidence: stores vtable 0x105b7798 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7798 (vtable 0x105b7798): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7798 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_cmd_base.h"

void scsi_test_unit_ready_cmd_delete(cls_105b7798 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7798 *)0x0) {
    param_1->field_0x18 = 0x105b7798/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
