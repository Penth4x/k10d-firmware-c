#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_block_dev.h"
#include "scsi_cdb_base.h"
#include "scsi_cmd_base.h"
#include "scsi_read10_cmd.h"

/* @k10d cls_105b7670_new @ 0x104add90
 * name: verified (structural evidence: heap_alloc(0x38) when NULL; stores vtable 0x105b7670; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7670 (vtable 0x105b7670, 0x38 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x38) when NULL; stores vtable 0x105b7670; returns param_1
 * @end */
ScsiRead10Cmd * scsi_read10_cmd_new(ScsiRead10Cmd *self)

{
  if ((self != (ScsiRead10Cmd *)0x0) ||
     (self = (ScsiRead10Cmd *)heap_alloc((void *)0x38), self != (ScsiRead10Cmd *)0x0)) {
    scsi_cmd_base_new((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)self));
    self->base.field_0x18 = 0x105b7670/*ROM*/;
    self->xfer_buf = (void *)0x0;
    self->buf_cap = 0;
    self->block_dev = (int *)0x0;
    self->next_lba = 0;
    self->rem_blocks = 0;
    self->block_size = 0;
  }
  return self;
}

/* @k10d cls_105b7670_delete @ 0x104adde0
 * name: verified (structural evidence: stores vtable 0x105b7670 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7670 (vtable 0x105b7670): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7670 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_read10_cmd_delete(ScsiRead10Cmd *self,uint param_2)

{
  if (self != (ScsiRead10Cmd *)0x0) {
    self->base.field_0x18 = 0x105b7670/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)self),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d init_object_with_two_ids_104ade18 @ 0x104ade18
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by copying four fields from parameters and calling a helper with
 *   two computed values.
 * summary:
 *   The function takes an object pointer (param_1) and three other parameters. It calls
 *   dispatch_virtual_slot_two_104af096 twice with different arguments to compute two
 *   values, then writes param_2, param_3, and param_4 into the object at offsets 0x20,
 *   0x24, and 0x28 respectively. It also copies a value from param_4+8 into the object at
 *   offset 0x34. Finally, it calls dispatch_buffer_write_request with the object pointer
 *   and the two computed values. The specific roles of the parameters and the helper
 *   functions are not determinable from the pseudocode alone.
 * @end */
void scsi_read10_cmd_exec(ScsiRead10Cmd *self,uint32_t param_2,uint32_t param_3,int param_4)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)self),2,4);
  uVar2 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)self),7,2);
  self->block_size = *(uint32_t *)(param_4 + 8);
  self->xfer_buf = (void *)(uintptr_t)param_2;
  self->buf_cap = param_3;
  self->block_dev = (int *)(uintptr_t)param_4;
  scsi_read10_cmd_transfer_chunk(self,iVar1,uVar2);
  return;
}

/* @k10d dispatch_on_offset_0x30 @ 0x104ade68
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a flag at offset 0x30 and either calls two initializers or a helper with fields
 *   at 0x2c and 0x30.
 * summary:
 *   The function reads a uint at offset 0x30 of the object. If zero, it calls
 *   zero_struct_fields_20_to_30_104adfa2 and invoke_virtual_slot_two_104ae294, returning 0.
 *   Otherwise, it calls dispatch_buffer_write_request with the object pointer, the int at
 *   offset 0x2c, and the uint at offset 0x30, returning the result. The specific subsystem
 *   is not identifiable from the provided callees.
 * @end */
uint32_t scsi_read10_cmd_continue(ScsiRead10Cmd *self)

{
  uint32_t uVar1;
  
  if (self->rem_blocks == 0) {
    uVar1 = 0;
    scsi_read10_cmd_reset(self);
    scsi_cmd_base_set_sense_ok((ScsiCmdBase *)(uintptr_t)(self));
  }
  else {
    uVar1 = scsi_read10_cmd_transfer_chunk(self,(int)self->next_lba,self->rem_blocks);
  }
  return uVar1;
}

/* @k10d dispatch_buffer_write_request @ 0x104ade98
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates and routes a write request to a buffer object, handling offset clamping and
 *   error states.
 * summary:
 *   The function checks if the requested write range (param_2 + param_3 * element_size)
 *   exceeds the current buffer size (param_1+0x24). If it does, it clamps the offset and
 *   length to fit within the buffer. It then calls dispatch_virtual_method_with_lock to
 *   perform the operation, likely a write or copy, using the buffer pointers stored at
 *   param_1+0x20 and param_1+0x28. Based on the return code from
 *   dispatch_virtual_method_with_lock, it invokes different error handlers
 *   (invoke_virtual_slot_two_104ae334, invoke_virtual_slot_two_104ae30c,
 *   invoke_virtual_slot_two_104ae3ac) or a success handler
 *   (invoke_virtual_slot_two_104af0c8). Finally, it calls invoke_virtual_slot_4_104af106 to
 *   finalize the state.
 * @end */
uint32_t scsi_read10_cmd_transfer_chunk(ScsiRead10Cmd *self,int param_2,uint param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  void *pvVar4;
  int *piVar5;
  uint uVar6;
  
  pvVar4 = self->xfer_buf;
  piVar5 = self->block_dev;
  uVar3 = self->block_size;
  if (self->buf_cap < uVar3 * param_3) {
    uVar6 = self->buf_cap / uVar3;
    self->next_lba = param_2 + uVar6;
    self->rem_blocks = param_3 - uVar6;
    param_3 = uVar6;
  }
  else {
    scsi_read10_cmd_reset(self);
  }
  if (((pvVar4 != 0) && (piVar5 != (int *)0x0)) && (uVar3 != 0)) {
    iVar1 = usb_msc_block_dev_read_sectors((UsbMscBlockDev *)(uintptr_t)(piVar5),pvVar4,param_2,param_3);
    if (iVar1 == 0) {
      uVar2 = scsi_cdb_base_send_data((ScsiCdbBase *)(uintptr_t)((int *)self),pvVar4,param_3 * uVar3);
      return uVar2;
    }
    if (iVar1 == 3) {
      scsi_read10_cmd_reset(self);
      scsi_cmd_base_set_sense_no_medium((ScsiCmdBase *)(uintptr_t)((void *)self));
      goto LAB_104adf90;
    }
    if (((iVar1 == 6) || (iVar1 == 8)) || (iVar1 == 9)) {
      scsi_read10_cmd_reset(self);
      scsi_cmd_base_set_sense_medium_err((ScsiCmdBase *)(uintptr_t)((void *)self));
      goto LAB_104adf90;
    }
  }
  scsi_read10_cmd_reset(self);
  scsi_cmd_base_set_sense_read_err((ScsiCmdBase *)(uintptr_t)((int)self));
LAB_104adf90:
  uVar2 = scsi_cdb_base_send_status_fail((ScsiCdbBase *)(uintptr_t)((int *)self));
  return uVar2;
}

/* @k10d zero_struct_fields_20_to_30_104adfa2 @ 0x104adfa2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets five consecutive 32-bit fields at offsets 0x20-0x30 of the object pointed to by
 *   param_1 to zero.
 * summary:
 *   The function writes the value 0 to five consecutive 4-byte locations within the memory
 *   block starting at param_1. It has no callees and performs no other operations. The
 *   specific role of the object or the meaning of these fields cannot be determined from
 *   the provided pseudocode.
 * @end */
void scsi_read10_cmd_reset(ScsiRead10Cmd *self)

{
  self->xfer_buf = (void *)0x0;
  self->buf_cap = 0;
  self->block_dev = (int *)0x0;
  self->next_lba = 0;
  self->rem_blocks = 0;
  return;
}
