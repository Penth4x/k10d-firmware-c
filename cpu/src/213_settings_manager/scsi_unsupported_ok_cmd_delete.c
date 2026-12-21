/* @k10d cls_105b7698_delete @ 0x104adff0
 * name: verified (structural evidence: stores vtable 0x105b7698 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7698 (vtable 0x105b7698): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7698 to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void scsi_unsupported_ok_cmd_delete(cls_105b7698 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7698 *)0x0) {
    param_1->field_0x18 = 0x105b7698/*ROM*/;
    cls_105b7748_delete((cls_105b7748 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}
