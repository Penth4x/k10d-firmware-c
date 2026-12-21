#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_unsupported_fail_cmd.h"

/* @k10d cls_105b76c0_new @ 0x104ae046
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b76c0; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b76c0 (vtable 0x105b76c0, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b76c0; returns param_1
 * @end */
cls_105b7748 * scsi_unsupported_fail_cmd_new(cls_105b76c0 *param_1)

{
  if ((param_1 != (cls_105b76c0 *)0x0) ||
     (param_1 = (cls_105b76c0 *)heap_alloc((void *)0x20), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    cls_105b7748_new((cls_105b7748 *)param_1);
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b76c0/*ROM*/;
  }
  return (cls_105b7748 *)param_1;
}

/* @k10d cls_105b76c0_delete @ 0x104ae07c
 * name: verified (structural evidence: stores vtable 0x105b76c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b76c0 (vtable 0x105b76c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b76c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_unsupported_fail_cmd_delete(cls_105b76c0 *param_1,uint param_2)

{
  if (param_1 != (cls_105b76c0 *)0x0) {
    param_1->field_0x18 = 0x105b76c0/*ROM*/;
    cls_105b7748_delete((cls_105b7748 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d call_two_unnamed_helpers_104ae0b4 @ 0x104ae0b4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two helper functions, passing the input pointer to the second one.
 * summary:
 *   This function acts as a thin wrapper that calls invoke_virtual_slot_two_104ae2bc with
 *   no arguments, then calls invoke_virtual_slot_4_104af106 with param_1. It is virtual
 *   slot 2 of class cls_105b76c0. No side effects or data manipulation are visible in this
 *   function itself.
 * @end */
void scsi_unsupported_fail_cmd_exec(cls_105b76c0 *param_1)

{
  invoke_virtual_slot_two_104ae2bc((uint32_t)param_1);
  invoke_virtual_slot_4_104af106(&param_1->field_0x0);
  return;
}
