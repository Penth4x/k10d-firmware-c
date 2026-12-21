#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_block_dev.h"
#include "scsi_cmd_base.h"
#include "scsi_test_unit_ready_cmd.h"

/* @k10d cls_105b7798_new @ 0x104aeb20
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b7798; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7798 (vtable 0x105b7798, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b7798; returns param_1
 * @end */
cls_105b7748 * scsi_test_unit_ready_cmd_new(cls_105b7798 *param_1)

{
  if ((param_1 != (cls_105b7798 *)0x0) ||
     (param_1 = (cls_105b7798 *)heap_alloc((void *)0x20), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    scsi_cmd_base_new((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1));
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b7798/*ROM*/;
  }
  return (cls_105b7748 *)param_1;
}

/* @k10d cls_105b7798_delete @ 0x104aeb56
 * name: verified (structural evidence: stores vtable 0x105b7798 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7798 (vtable 0x105b7798): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7798 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_test_unit_ready_cmd_delete(cls_105b7798 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7798 *)0x0) {
    param_1->field_0x18 = 0x105b7798/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)param_1),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_on_query_result @ 0x104aeb8e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Queries a state via dispatch_state_based_on_flag_104af61a and dispatches to one of four
 *   handlers based on the returned code.
 * summary:
 *   Calls dispatch_state_based_on_flag_104af61a(param_4,0,0) to obtain an integer status.
 *   If the result is 0 it calls invoke_virtual_slot_two_104ae294(param_1); if 3 it calls
 *   invoke_virtual_slot_two_104ae334(param_1); if 1, 4, or 6 it calls
 *   invoke_virtual_slot_two_104ae30c(param_1); otherwise it calls
 *   invoke_virtual_slot_two_104ae3ac(param_1). Always returns 0. The specific meaning of
 *   the status codes and the handlers is not determinable from the pseudocode alone.
 * @end */
uint32_t scsi_test_unit_ready_cmd_exec(cls_105b7798 *param_1,uint32_t param_2,uint32_t param_3,int *param_4)

{
  int iVar1;
  
  iVar1 = usb_msc_block_dev_check_read(param_4,0,0);
  if (iVar1 == 0) {
    scsi_cmd_base_set_sense_ok((ScsiCmdBase *)(uintptr_t)(param_1));
  }
  else if (iVar1 == 3) {
    scsi_cmd_base_set_sense_no_medium((ScsiCmdBase *)(uintptr_t)(param_1));
  }
  else if (((iVar1 == 1) || (iVar1 == 4)) || (iVar1 == 6)) {
    scsi_cmd_base_set_sense_medium_err((ScsiCmdBase *)(uintptr_t)(param_1));
  }
  else {
    scsi_cmd_base_set_sense_read_err((ScsiCmdBase *)(uintptr_t)((int)param_1));
  }
  return 0;
}
