#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_cdb_base.h"
#include "scsi_cmd_base.h"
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
ScsiUnsupportedFailCmd * scsi_unsupported_fail_cmd_new(ScsiUnsupportedFailCmd *self)

{
  if ((self != (ScsiUnsupportedFailCmd *)0x0) ||
     (self = (ScsiUnsupportedFailCmd *)heap_alloc((void *)0x20), self != (ScsiUnsupportedFailCmd *)0x0)) {
    scsi_cmd_base_new((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)self));
    self->base.field_0x18 = 0x105b76c0/*ROM*/;
  }
  return self;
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
void scsi_unsupported_fail_cmd_delete(ScsiUnsupportedFailCmd *self,uint param_2)

{
  if (self != (ScsiUnsupportedFailCmd *)0x0) {
    self->base.field_0x18 = 0x105b76c0/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)self),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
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
void scsi_unsupported_fail_cmd_exec(ScsiUnsupportedFailCmd *self)

{
  scsi_cmd_base_set_sense_invalid_op((ScsiCmdBase *)(uintptr_t)((uint32_t)self));
  scsi_cdb_base_send_status_fail((ScsiCdbBase *)(uintptr_t)((int *)self));
  return;
}
