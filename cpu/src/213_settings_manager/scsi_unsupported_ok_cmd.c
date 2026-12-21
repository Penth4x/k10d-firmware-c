#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_cdb_base.h"
#include "scsi_cmd_base.h"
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
ScsiUnsupportedOkCmd * scsi_unsupported_ok_cmd_new(ScsiUnsupportedOkCmd *self)

{
  if ((self != (ScsiUnsupportedOkCmd *)0x0) ||
     (self = (ScsiUnsupportedOkCmd *)heap_alloc((void *)0x20), self != (ScsiUnsupportedOkCmd *)0x0)) {
    scsi_cmd_base_new((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)self));
    self->base.field_0x18 = 0x105b7698/*ROM*/;
  }
  return self;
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
void scsi_unsupported_ok_cmd_delete(ScsiUnsupportedOkCmd *self,uint param_2)

{
  if (self != (ScsiUnsupportedOkCmd *)0x0) {
    self->base.field_0x18 = 0x105b7698/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)self),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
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
void scsi_unsupported_ok_cmd_exec(ScsiUnsupportedOkCmd *self)

{
  scsi_cmd_base_set_sense_invalid_op((ScsiCmdBase *)(uintptr_t)((uint32_t)self));
  scsi_cdb_base_send_status_ok((ScsiCdbBase *)(uintptr_t)((void *)self));
  return;
}
