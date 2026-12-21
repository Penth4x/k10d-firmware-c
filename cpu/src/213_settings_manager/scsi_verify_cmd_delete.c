/* @k10d cls_105b77c0_delete @ 0x104aec2a
 * name: verified (structural evidence: stores vtable 0x105b77c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b77c0 (vtable 0x105b77c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b77c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_cmd_base.h"

void scsi_verify_cmd_delete(cls_105b77c0 *param_1,uint param_2)

{
  if (param_1 != (cls_105b77c0 *)0x0) {
    param_1->field_0x18 = 0x105b77c0/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
