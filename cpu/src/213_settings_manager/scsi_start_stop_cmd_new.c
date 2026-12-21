/* @k10d cls_105b7770_new @ 0x104ae92e
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b7770; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7770 (vtable 0x105b7770, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b7770; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_cmd_base.h"

cls_105b7748 * scsi_start_stop_cmd_new(cls_105b7770 *param_1)

{
  if ((param_1 != (cls_105b7770 *)0x0) ||
     (param_1 = (cls_105b7770 *)heap_alloc((void *)0x20), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    scsi_cmd_base_new((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1));
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b7770/*ROM*/;
  }
  return (cls_105b7748 *)param_1;
}
