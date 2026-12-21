/* @k10d cls_105b7698_new @ 0x104adfba
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b7698; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7698 (vtable 0x105b7698, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b7698; returns param_1
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105b7748 * scsi_unsupported_ok_cmd_new(cls_105b7698 *param_1)

{
  if ((param_1 != (cls_105b7698 *)0x0) ||
     (param_1 = (cls_105b7698 *)heap_alloc((void *)0x20), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    cls_105b7748_new((cls_105b7748 *)param_1);
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b7698/*ROM*/;
  }
  return (cls_105b7748 *)param_1;
}
