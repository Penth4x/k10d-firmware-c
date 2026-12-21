#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_msc_block_dev.h"
#include "scsi_cdb_base.h"
#include "scsi_cmd_base.h"
#include "scsi_prevent_allow_cmd.h"

/* @k10d cls_105b7620_new @ 0x104adb6a
 * name: verified (structural evidence: heap_alloc(0x20) when NULL; stores vtable 0x105b7620; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b7620 (vtable 0x105b7620, 0x20 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x20) when NULL; stores vtable 0x105b7620; returns param_1
 * @end */
ScsiPreventAllowCmd * scsi_prevent_allow_cmd_new(ScsiPreventAllowCmd *self)

{
  if ((self != (ScsiPreventAllowCmd *)0x0) ||
     (self = (ScsiPreventAllowCmd *)heap_alloc((void *)0x20), self != (ScsiPreventAllowCmd *)0x0)) {
    scsi_cmd_base_new((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)self));
    self->base.field_0x18 = 0x105b7620/*ROM*/;
  }
  return self;
}

/* @k10d cls_105b7620_delete @ 0x104adba0
 * name: verified (structural evidence: stores vtable 0x105b7620 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b7620 (vtable 0x105b7620): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b7620 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void scsi_prevent_allow_cmd_delete(ScsiPreventAllowCmd *self,uint param_2)

{
  if (self != (ScsiPreventAllowCmd *)0x0) {
    self->base.field_0x18 = 0x105b7620/*ROM*/;
    scsi_cmd_base_delete((ScsiCmdBase *)(uintptr_t)((cls_105b7748 *)self),0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)self);
    }
  }
  return;
}

/* @k10d dispatch_state_transition_104adbd8 @ 0x104adbd8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_prevent_allow_cmd_exec(ScsiPreventAllowCmd *self,uint32_t param_2,uint32_t param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  
  (void)param_2;
  (void)param_3;
  uVar1 = scsi_cdb_base_read_be((ScsiCdbBase *)(uintptr_t)((int)self),4,1);
  uVar1 = uVar1 & 3;
  if (uVar1 == 0) {
    iVar2 = usb_msc_block_dev_set_prevent((UsbMscBlockDev *)(uintptr_t)(param_4),0,0);
  }
  else if (uVar1 == 2) {
    iVar2 = usb_msc_block_dev_set_prevent((UsbMscBlockDev *)(uintptr_t)(param_4),1,0);
  }
  else if (uVar1 == 1) {
    iVar2 = usb_msc_block_dev_set_prevent((UsbMscBlockDev *)(uintptr_t)(param_4),0,1);
  }
  else {
    if (uVar1 != 3) {
      scsi_cmd_base_set_sense_invalid_cdb((ScsiCmdBase *)(uintptr_t)(self));
      return 0;
    }
    iVar2 = usb_msc_block_dev_set_prevent((UsbMscBlockDev *)(uintptr_t)(param_4),1,1);
  }
  if (iVar2 == 0) {
    scsi_cmd_base_set_sense_ok((ScsiCmdBase *)(uintptr_t)(self));
  }
  else {
    scsi_cmd_base_set_sense_medium_changed((ScsiCmdBase *)(uintptr_t)(self));
  }
  return 0;
}
