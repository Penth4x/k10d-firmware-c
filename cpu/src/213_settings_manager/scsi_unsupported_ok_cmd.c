#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_unsupported_ok_cmd.h"

/* @k10d cls_105b7698_new @ 0x104adfba
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b7698; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7698 (vtable 0x105b7698, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b7698; returns param_1
 * @end */
cls_105b7748 * scsi_unsupported_ok_cmd_new(cls_105b7698 *param_1)

{
  if ((param_1 != (cls_105b7698 *)0x0) ||
     (param_1 = (cls_105b7698 *)heap_alloc((void *)0x20), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    cls_105b7748_new((cls_105b7748 *)param_1);
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b7698/*ROM*/;
  }
  return (cls_105b7748 *)param_1;
}

/* @k10d cls_105b7698_delete @ 0x104adff0
 * name: verified (structural evidence: stores vtable 0x105b7698 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7698 (vtable 0x105b7698): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7698 to *this; heap_free(this) under (param_2 & 1)
 * @end */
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

/* @k10d call_two_helpers_with_param_104ae028 @ 0x104ae028
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes two unnamed helper functions, passing the input pointer to the second.
 * summary:
 *   The function takes a single pointer argument. It first calls
 *   invoke_virtual_slot_two_104ae2bc with no arguments, then calls
 *   invoke_virtual_slot_3_104af0e6 passing the input pointer. No other operations, memory
 *   accesses, or state changes are visible in the pseudocode. The specific roles of the
 *   callees are unknown, so the overall behavior is limited to this two-step dispatch.
 * @end */
void scsi_unsupported_ok_cmd_exec(cls_105b7698 *param_1)

{
  invoke_virtual_slot_two_104ae2bc((uint32_t)param_1);
  invoke_virtual_slot_3_104af0e6((void *)param_1);
  return;
}
