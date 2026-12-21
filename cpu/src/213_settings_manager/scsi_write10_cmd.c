#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_block_dev.h"
#include "scsi_cmd_base.h"
#include "scsi_cdb_base.h"
#include "scsi_write10_cmd.h"

/* @k10d cls_105b77e8_new @ 0x104aeccc
 * name: verified (structural evidence: heap_alloc(0x38) when NULL; stores vtable 0x105b77e8; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b77e8 (vtable 0x105b77e8, 0x38 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x38) when NULL; stores vtable 0x105b77e8; returns param_1
 * @end */
cls_105b7748 * scsi_write10_cmd_new(cls_105b77e8 *param_1)

{
  if ((param_1 != (cls_105b77e8 *)0x0) ||
     (param_1 = (cls_105b77e8 *)heap_alloc((void *)0x38), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    scsi_cmd_base_new((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1));
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b77e8/*ROM*/;
    *(uint32_t *)&((cls_105b7748 *)param_1)->field_0x20 = 0;
    ((cls_105b7748 *)param_1)->field_0x24 = (uintptr_t)((uint32_t *)0x0);
    ((cls_105b7748 *)param_1)->field16_0x28 = 0;
    ((cls_105b7748 *)param_1)->field17_0x2c = (uintptr_t)((uint32_t *)0x0);
    *(uint32_t *)&((cls_105b7748 *)param_1)->field18_0x30 = 0;
    ((cls_105b7748 *)param_1)->field22_0x34 = 0;
  }
  return (cls_105b7748 *)param_1;
}

/* @k10d cls_105b77e8_delete @ 0x104aed1c
 * name: verified (structural evidence: stores vtable 0x105b77e8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b77e8 (vtable 0x105b77e8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b77e8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_write10_cmd_delete(cls_105b77e8 *param_1,uint param_2)

{
  if (param_1 != (cls_105b77e8 *)0x0) {
    param_1->field_0x18 = 0x105b77e8/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d init_buffer_dimensions_and_clamp_size @ 0x104aed54
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores parameters into a struct, queries two dimension values, computes a clamped size,
 *   and calls an initialization helper.
 * summary:
 *   The function writes param_4 and param_2 into offsets 0x28 and 0x20 of the object. It
 *   reads a value from the pointer at offset 0x28+8 into offset 0x34. It calls
 *   dispatch_virtual_slot_two_104af096 twice with arguments (2,4) and (7,2) to retrieve
 *   values stored at offsets 0x2c and 0x30. It multiplies these two values to compute a
 *   maximum size, clamps param_3 to this maximum if it is smaller, and stores the result at
 *   offset 0x24. Finally, it calls invoke_virtual_slot_1 with the object, the value at
 *   offset 0x20, and the clamped size at offset 0x24.
 * @end */
void scsi_write10_cmd_exec(cls_105b77e8 *param_1,int param_2,uint param_3,int param_4)

{
  uint32_t *puVar1;
  int iVar2;
  uint32_t uClamped;
  
  param_1->field_0x28 = param_4;
  *(int *)&param_1->field_0x20 = param_2;
  param_1->field_0x34 = *(uint32_t *)(param_1->field_0x28 + 8);
  puVar1 = (uint32_t *)scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),2,4);
  param_1->field_0x2c = (uintptr_t)(puVar1);
  iVar2 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),7,2);
  param_1->field_0x30 = iVar2;
  puVar1 = (uint32_t *)(iVar2 * param_1->field_0x34);
  param_1->field_0x24 = (uintptr_t)(puVar1);
  uClamped = 0;
  if (param_3 <= (uint32_t)(puVar1) && (int)puVar1 - param_3 != 0) {
    param_1->field_0x24 = (uintptr_t)((uint32_t *)param_3);
    uClamped = 1;
  }
  scsi_cdb_base_recv_data((ScsiCdbBase *)(uintptr_t)((int *)param_1),*(uint32_t *)&param_1->field_0x20,(int)param_1->field_0x24,uClamped);
  return;
}

/* @k10d process_buffer_chunk @ 0x104aedc4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_write10_cmd_continue(cls_105b77e8 *param_1)

{
  uint32_t *puVar1;
  int iVar2;
  uint32_t uVar3;
  int iVar4;
  uint uVar5;
  uint32_t uClamped;
  
  if (param_1->field_0x24 != (uint32_t)((uint32_t *)0x0)) {
    uVar5 = (uint)param_1->field_0x24 / (uint)param_1->field_0x34;
    iVar2 = scsi_write10_cmd_write_chunk(param_1,param_1->field_0x2c,*(int *)&param_1->field_0x20,uVar5,
                         (int *)param_1->field_0x28);
    param_1->field_0x2c = (uintptr_t)((uint32_t *)((int)param_1->field_0x2c + uVar5));
    iVar4 = param_1->field_0x30 - uVar5;
    param_1->field_0x30 = iVar4;
    puVar1 = (uint32_t *)(iVar4 * param_1->field_0x34);
    if ((iVar2 != 0) && (puVar1 != (uint32_t *)0x0)) {
      uClamped = 0;
      if ((uint32_t)(puVar1) < param_1->field_0x24) {
        param_1->field_0x24 = (uintptr_t)(puVar1);
        uClamped = 1;
      }
      uVar3 = scsi_cdb_base_recv_data((ScsiCdbBase *)(uintptr_t)((int *)param_1),*(uint32_t *)&param_1->field_0x20,
                           (int)param_1->field_0x24,uClamped);
      return uVar3;
    }
  }
  scsi_write10_cmd_reset(param_1);
  return 0;
}

/* @k10d dispatch_param5_status_handler @ 0x104aee8a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status code from param_5 and calls one of several handler functions on param_1
 *   based on the result.
 * summary:
 *   The function first validates that param_3 and param_5 are non-null; if not, it calls
 *   zero_struct_fields_20_to_30_104aef4a and returns 0. Otherwise it calls
 *   check_status_or_field_condition on param_5 to get a status code. If the code is 0, it
 *   calls call_virtual_method_on_object_104af572 with the remaining parameters; on success
 *   it calls invoke_virtual_slot_two_104ae294 and returns 1, otherwise it calls
 *   zero_struct_fields_20_to_30_104aef4a and returns 0. For non-zero status codes (3, 8, 6,
 *   or other), it calls zero_struct_fields_20_to_30_104aef4a followed by a specific handler
 *   (invoke_virtual_slot_two_104ae334, invoke_virtual_slot_two_104ae2e4,
 *   invoke_virtual_slot_two_104ae30c, or invoke_virtual_slot_two_104ae3d4) and returns 0.
 *   The caller is a virtual method slot 3 of class cls_105b77e8.
 * @end */
uint32_t
scsi_write10_cmd_write_chunk(void *param_1,uint32_t param_2,int param_3,uint32_t param_4,int *param_5)

{
  int iVar1;
  uint32_t uVar2;
  
  if ((param_3 == 0) || (param_5 == (int *)0x0)) {
    scsi_write10_cmd_reset(param_1);
    uVar2 = 0;
  }
  else {
    iVar1 = usb_msc_block_dev_check_write((int)param_5,param_2,param_4);
    if (iVar1 == 0) {
      iVar1 = usb_msc_block_dev_write_sectors(param_5,param_2,param_4,param_3);
      if (iVar1 == 0) {
        scsi_cmd_base_set_sense_ok((ScsiCmdBase *)(uintptr_t)(param_1));
        uVar2 = 1;
      }
      else {
        scsi_write10_cmd_reset(param_1);
        uVar2 = 0;
      }
    }
    else if (iVar1 == 3) {
      scsi_write10_cmd_reset(param_1);
      scsi_cmd_base_set_sense_no_medium((ScsiCmdBase *)(uintptr_t)(param_1));
      uVar2 = 0;
    }
    else if (iVar1 == 8) {
      scsi_write10_cmd_reset(param_1);
      scsi_cmd_base_set_sense_invalid_cdb((ScsiCmdBase *)(uintptr_t)(param_1));
      uVar2 = 0;
    }
    else if (iVar1 == 6) {
      scsi_write10_cmd_reset(param_1);
      scsi_cmd_base_set_sense_medium_err((ScsiCmdBase *)(uintptr_t)(param_1));
      uVar2 = 0;
    }
    else {
      scsi_write10_cmd_reset(param_1);
      scsi_cmd_base_set_sense_write_prot((ScsiCmdBase *)(uintptr_t)((int)param_1));
      uVar2 = 0;
    }
  }
  return uVar2;
}

/* @k10d zero_struct_fields_20_to_30_104aef4a @ 0x104aef4a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Sets five consecutive 32-bit fields at offsets 0x20-0x30 of the object pointed to by
 *   param_1 to zero.
 * summary:
 *   The function writes the value 0 to five consecutive 4-byte locations within the
 *   structure passed in param_1. It has no callees and performs no other operations. It is
 *   called as virtual method slot 3 of class cls_105b77e8 and by
 *   dispatch_param5_status_handler.
 * @end */
void scsi_write10_cmd_reset(void *param_1)

{
  *(uint32_t *)((int)param_1 + 0x20) = 0;
  *(uint32_t *)((int)param_1 + 0x24) = 0;
  *(uint32_t *)((int)param_1 + 0x28) = 0;
  *(uint32_t *)((int)param_1 + 0x2c) = 0;
  *(uint32_t *)((int)param_1 + 0x30) = 0;
  return;
}
