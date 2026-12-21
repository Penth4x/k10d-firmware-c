#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "scsi_cdb_base.h"
#include "scsi_cmd_base.h"
#include "scsi_mode_page_table.h"
#include "scsi_mode_sense_cmd.h"

/* @k10d cls_105b75f8_new @ 0x104ada68
 * name: verified (structural evidence: heap_alloc(0x28) when NULL; stores vtable 0x105b75f8; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b75f8 (vtable 0x105b75f8, 0x28 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x28) when NULL; stores vtable 0x105b75f8; returns param_1
 * @end */
ScsiModeSenseCmd * scsi_mode_sense_cmd_new(ScsiModeSenseCmd *self,int param_2)

{
  if ((self != (ScsiModeSenseCmd *)0x0) ||
     (self = (ScsiModeSenseCmd *)heap_alloc((void *)0x28), self != (ScsiModeSenseCmd *)0x0)) {
    scsi_cmd_base_new((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)self));
    self->base.field_0x18 = 0x105b75f8/*ROM*/;
    self->alloc_len_off = *(uint8_t *)(param_2 + 0x105b75f0/*ROM*/);
    self->alloc_len_sz = *(uint8_t *)(param_2 + 0x105b75f3/*ROM*/);
    self->pages = (ScsiModePageTable *)0x0;
  }
  return self;
}

/* @k10d cls_105b75f8_delete @ 0x104adabe
 * name: verified (structural evidence: stores vtable 0x105b75f8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b75f8 (vtable 0x105b75f8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b75f8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_mode_sense_cmd_delete(ScsiModeSenseCmd *self,uint param_2)

{
  if (self != (ScsiModeSenseCmd *)0x0) {
    self->base.field_0x18 = 0x105b75f8/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)self),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d process_buffer_with_two_params @ 0x104adaf6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates input parameters and dispatches to a processing routine based on object
 *   state.
 * summary:
 *   Checks if param_2 and param_3 are non-zero. If valid, calls
 *   dispatch_virtual_slot_two_104af096 twice to retrieve configuration values from the
 *   object (using hardcoded 2,1 and dynamic bytes at offsets 8 and 0x21). Passes these
 *   along with param_1[9] and param_2 to dispatch_on_param_two_value. Depending on the
 *   result, it either calls invoke_virtual_slot_two_104ae2e4 and
 *   invoke_virtual_slot_4_104af106 or invoke_virtual_slot_two_104af0c8, returning the
 *   result of the final call.
 * @end */
uint32_t scsi_mode_sense_cmd_exec(ScsiModeSenseCmd *self,void *param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  
  uVar1 = 0;
  if ((param_2 != 0) && (param_3 != 0)) {
    iVar2 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)self),2,1);
    uVar1 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)self),(uint)self->alloc_len_off,
                         (uint)self->alloc_len_sz);
    iVar2 = scsi_mode_page_table_build(self->pages,iVar2,param_2,uVar1);
    if (iVar2 == 0) {
      scsi_cmd_base_set_sense_invalid_cdb((ScsiCmdBase *)(uintptr_t)(self));
      uVar1 = scsi_cdb_base_send_status_fail((ScsiCdbBase *)(uintptr_t)((int *)self));
    }
    else {
      uVar1 = scsi_cdb_base_send_data((ScsiCdbBase *)(uintptr_t)((int *)self),param_2,iVar2);
    }
  }
  return uVar1;
}
