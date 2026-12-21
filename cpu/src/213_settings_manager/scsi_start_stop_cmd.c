#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_block_dev.h"
#include "scsi_cmd_base.h"
#include "scsi_cdb_base.h"
#include "scsi_start_stop_cmd.h"

/* @k10d cls_105b7770_new @ 0x104ae92e
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b7770; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7770 (vtable 0x105b7770, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b7770; returns param_1
 * @end */
cls_105b7748 * scsi_start_stop_cmd_new(cls_105b7770 *param_1)

{
  if ((param_1 != (cls_105b7770 *)0x0) ||
     (param_1 = (cls_105b7770 *)heap_alloc((void *)0x20), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    scsi_cmd_base_new((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1));
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b7770/*ROM*/;
  }
  return (cls_105b7748 *)param_1;
}

/* @k10d cls_105b7770_delete @ 0x104ae964
 * name: verified (structural evidence: stores vtable 0x105b7770 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7770 (vtable 0x105b7770): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7770 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_start_stop_cmd_delete(cls_105b7770 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7770 *)0x0) {
    param_1->field_0x18 = 0x105b7770/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_state_transition_104ae99c @ 0x104ae99c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_start_stop_cmd_exec(cls_105b7770 *param_1,uint32_t param_2,uint32_t param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  bool bVar3;
  
  uVar1 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),4,1);
  iVar2 = usb_msc_block_dev_is_ready(param_4);
  if (iVar2 != 0) {
    scsi_cmd_base_set_sense_no_medium((ScsiCmdBase *)(uintptr_t)(param_1));
    return 0;
  }
  if ((uVar1 & 0xf0) == 0) {
    bVar3 = scsi_start_stop_cmd_set_loej_start(param_1,uVar1,param_4);
    if (bVar3) goto LAB_104ae9e8;
  }
  else {
    bVar3 = scsi_start_stop_cmd_set_power_cond(param_1,uVar1,param_4);
    if (bVar3) {
LAB_104ae9e8:
      scsi_cmd_base_set_sense_ok((ScsiCmdBase *)(uintptr_t)(param_1));
      return 0;
    }
  }
  scsi_cmd_base_set_sense_medium_err((ScsiCmdBase *)(uintptr_t)(param_1));
  return 0;
}

/* @k10d dispatch_mode_change_request_104aea08 @ 0x104aea08
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Maps a 4-bit mode code to a priority, queries a state function, and updates the object
 *   state accordingly.
 * summary:
 *   The function extracts bits 4-7 of param_2 to determine a mode category (0x10-0x40). It
 *   calls invoke_virtual_method_and_store_result with a corresponding priority value (4, 3,
 *   2, or 1) and param_3. Based on the result, it calls either
 *   invoke_virtual_slot_two_104ae294 (on success/zero) or invoke_virtual_slot_two_104ae35c
 *   (on non-zero) to update the state of param_1. If the mode code is invalid, it calls
 *   invoke_virtual_slot_two_104ae2e4 and returns false. This appears to be a state machine
 *   transition handler for a camera mode or subsystem.
 * @end */
bool scsi_start_stop_cmd_set_power_cond(void *param_1,uint param_2,int *param_3)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = param_2 & 0xf0;
  if (uVar1 == 0x10) {
    iVar2 = usb_msc_block_dev_set_power(param_3,4);
  }
  else if (uVar1 == 0x20) {
    iVar2 = usb_msc_block_dev_set_power(param_3,3);
  }
  else if (uVar1 == 0x30) {
    iVar2 = usb_msc_block_dev_set_power(param_3,2);
  }
  else {
    if (uVar1 != 0x40) {
      scsi_cmd_base_set_sense_invalid_cdb((ScsiCmdBase *)(uintptr_t)(param_1));
      return false;
    }
    iVar2 = usb_msc_block_dev_set_power(param_3,1);
  }
  if (iVar2 == 0) {
    scsi_cmd_base_set_sense_ok((ScsiCmdBase *)(uintptr_t)(param_1));
  }
  else {
    scsi_cmd_base_set_sense_medium_changed((ScsiCmdBase *)(uintptr_t)(param_1));
  }
  return iVar2 == 0;
}

/* @k10d dispatch_operation_by_mode @ 0x104aea9a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches a specific operation based on the lower two bits of param_2 and updates the
 *   state of param_1 based on the result.
 * summary:
 *   The function extracts a 2-bit mode from param_2 and calls one of four helper functions
 *   (start_async_operation, invoke_virtual_method_and_store_result, or
 *   check_byte_at_offset_0x16) with varying arguments. Based on whether the helper returns
 *   zero, it calls either invoke_virtual_slot_two_104ae294 or
 *   invoke_virtual_slot_two_104ae35c to update the state of the object in param_1. It
 *   returns true if the operation succeeded (helper returned 0).
 * @end */
bool scsi_start_stop_cmd_set_loej_start(void *param_1,uint param_2,int *param_3)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = param_2 & 3;
  if (uVar1 == 3) {
    iVar2 = usb_msc_block_dev_load_media(param_3);
  }
  else if (uVar1 == 1) {
    iVar2 = usb_msc_block_dev_set_power(param_3,4);
  }
  else if (uVar1 == 0) {
    iVar2 = usb_msc_block_dev_set_power(param_3,3);
  }
  else {
    if (uVar1 != 2) {
      scsi_cmd_base_set_sense_invalid_cdb((ScsiCmdBase *)(uintptr_t)(param_1));
      return false;
    }
    iVar2 = usb_msc_block_dev_eject((int)param_3);
  }
  if (iVar2 == 0) {
    scsi_cmd_base_set_sense_ok((ScsiCmdBase *)(uintptr_t)(param_1));
  }
  else {
    scsi_cmd_base_set_sense_medium_changed((ScsiCmdBase *)(uintptr_t)(param_1));
  }
  return iVar2 == 0;
}
