#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_block_dev.h"
#include "scsi_cdb_base.h"
#include "scsi_cmd_base.h"
#include "scsi_read_capacity_cmd.h"

/* @k10d cls_105b7648_new @ 0x104adc7c
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b7648; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7648 (vtable 0x105b7648, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b7648; returns param_1
 * @end */
ScsiReadCapacityCmd * scsi_read_capacity_cmd_new(ScsiReadCapacityCmd *self)

{
  if ((self != (ScsiReadCapacityCmd *)0x0) ||
     (self = (ScsiReadCapacityCmd *)heap_alloc((void *)0x20), self != (ScsiReadCapacityCmd *)0x0)) {
    scsi_cmd_base_new((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)self));
    self->base.field_0x18 = 0x105b7648/*ROM*/;
  }
  return self;
}

/* @k10d cls_105b7648_delete @ 0x104adcb2
 * name: verified (structural evidence: stores vtable 0x105b7648 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7648 (vtable 0x105b7648): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7648 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_read_capacity_cmd_delete(ScsiReadCapacityCmd *self,uint param_2)

{
  if (self != (ScsiReadCapacityCmd *)0x0) {
    self->base.field_0x18 = 0x105b7648/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)self),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d dispatch_state_transition_104adcea @ 0x104adcea
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates a minimum size parameter and dispatches to one of several state-change
 *   handlers based on a status code.
 * summary:
 *   The function first checks if param_3 is at least 8, returning 0 if not. It calls
 *   dispatch_state_based_on_flag_104af61a to retrieve a status code. Depending on the code
 *   (0, 1, 3, 4, or other), it calls different handlers (invoke_virtual_slot_two_104ae294,
 *   invoke_virtual_slot_two_104ae35c, invoke_virtual_slot_two_104ae30c,
 *   invoke_virtual_slot_two_104ae334) and potentially invoke_virtual_slot_two_104af0c8.
 *   Finally, it calls invoke_virtual_slot_4_104af106 and returns its result. The specific
 *   camera subsystem is not identifiable from the provided callees.
 * @end */
uint32_t scsi_read_capacity_cmd_exec(ScsiReadCapacityCmd *self,int *param_2,uint param_3,int *param_4)

{
  int iVar1;
  uint32_t uVar2;
  
  if (param_3 == 0) {
    return 0;
  }
  if (param_3 < 8) {
    return 0;
  }
  iVar1 = usb_msc_block_dev_check_read((UsbMscBlockDev *)(uintptr_t)(param_4),0,0);
  if (iVar1 == 0) {
    iVar1 = usb_msc_block_dev_get_sector_count((UsbMscBlockDev *)(uintptr_t)(param_4));
    if (iVar1 != 0) {
      *param_2 = iVar1;
      param_2[1] = param_4[2];
      uVar2 = scsi_cdb_base_send_data((ScsiCdbBase *)(uintptr_t)((int *)self),param_2,8);
      scsi_cmd_base_set_sense_ok((ScsiCmdBase *)(uintptr_t)(self));
      return uVar2;
    }
  }
  else {
    if (iVar1 == 1) {
      scsi_cmd_base_set_sense_medium_changed((ScsiCmdBase *)(uintptr_t)(self));
      goto LAB_104add78;
    }
    if ((iVar1 != 3) && (iVar1 != 4)) {
      scsi_cmd_base_set_sense_medium_err((ScsiCmdBase *)(uintptr_t)(self));
      goto LAB_104add78;
    }
  }
  scsi_cmd_base_set_sense_no_medium((ScsiCmdBase *)(uintptr_t)(self));
LAB_104add78:
  uVar2 = scsi_cdb_base_send_status_fail((ScsiCdbBase *)(uintptr_t)((int *)self));
  return uVar2;
}

/* @k10d return_0_stub_104add8c @ 0x104add8c
 * name: by shape (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 213_settings_manager (address-natural: after dispatch_state_transition_104adcea 0x104adcea)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
uint32_t scsi_read_capacity_cmd_continue(void)

{
  return 0;
}
