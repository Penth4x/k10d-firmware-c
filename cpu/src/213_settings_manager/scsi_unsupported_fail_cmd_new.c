/* @k10d cls_105b76c0_new @ 0x104ae046
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b76c0; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b76c0 (vtable 0x105b76c0, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b76c0; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b7748 * scsi_unsupported_fail_cmd_new(cls_105b76c0 *param_1)

{
  if ((param_1 != (cls_105b76c0 *)0x0) ||
     (param_1 = (cls_105b76c0 *)heap_alloc((void *)0x20), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    cls_105b7748_new((cls_105b7748 *)param_1);
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b76c0/*ROM*/;
  }
  return (cls_105b7748 *)param_1;
}
