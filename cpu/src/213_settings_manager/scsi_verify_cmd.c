#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_block_dev.h"
#include "scsi_cmd_base.h"
#include "scsi_cdb_base.h"
#include "scsi_verify_cmd.h"

/* @k10d cls_105b77c0_new @ 0x104aebf4
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b77c0; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b77c0 (vtable 0x105b77c0, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b77c0; returns param_1
 * @end */
cls_105b7748 * scsi_verify_cmd_new(cls_105b77c0 *param_1)

{
  if ((param_1 != (cls_105b77c0 *)0x0) ||
     (param_1 = (cls_105b77c0 *)heap_alloc((void *)0x20), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    scsi_cmd_base_new((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1));
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b77c0/*ROM*/;
  }
  return (cls_105b7748 *)param_1;
}

/* @k10d cls_105b77c0_delete @ 0x104aec2a
 * name: verified (structural evidence: stores vtable 0x105b77c0 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b77c0 (vtable 0x105b77c0): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b77c0 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_verify_cmd_delete(cls_105b77c0 *param_1,uint param_2)

{
  if (param_1 != (cls_105b77c0 *)0x0) {
    param_1->field_0x18 = 0x105b77c0/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_on_two_lookup_results @ 0x104aec62
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls two lookup helpers with fixed parameters, passes results to a third function, and
 *   branches to one of three handlers based on the return code.
 * summary:
 *   The function invokes dispatch_virtual_slot_two_104af096 twice with param_1 and constant
 *   pairs (2,4) and (7,2). It passes the two results to dispatch_virtual_slot_8_104af5ca
 *   along with param_4. Depending on the return value of dispatch_virtual_slot_8_104af5ca
 *   (0, 9, or other), it calls one of three distinct handlers:
 *   invoke_virtual_slot_two_104ae294, invoke_virtual_slot_two_104ae3ac, or
 *   invoke_virtual_slot_two_104ae2e4. The function always returns 0.
 * @end */
uint32_t scsi_verify_cmd_exec(cls_105b77c0 *param_1,uint32_t param_2,uint32_t param_3,int *param_4)

{
  uint32_t uVar1;
  uint32_t uVar2;
  int iVar3;
  
  uVar1 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),2,4);
  uVar2 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)param_1),7,2);
  iVar3 = usb_msc_block_dev_verify_sectors(param_4,uVar1,uVar2);
  if (iVar3 == 0) {
    scsi_cmd_base_set_sense_ok((ScsiCmdBase *)(uintptr_t)(param_1));
  }
  else if (iVar3 == 9) {
    scsi_cmd_base_set_sense_read_err((ScsiCmdBase *)(uintptr_t)((int)param_1));
  }
  else {
    scsi_cmd_base_set_sense_invalid_cdb((ScsiCmdBase *)(uintptr_t)(param_1));
  }
  return 0;
}
