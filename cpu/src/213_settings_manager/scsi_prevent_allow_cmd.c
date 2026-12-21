#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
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
cls_105b7748 * scsi_prevent_allow_cmd_new(cls_105b7620 *param_1)

{
  if ((param_1 != (cls_105b7620 *)0x0) ||
     (param_1 = (cls_105b7620 *)heap_alloc((void *)0x20), (cls_105b7748 *)param_1 != (cls_105b7748 *)0x0)) {
    cls_105b7748_new((cls_105b7748 *)param_1);
    ((cls_105b7748 *)param_1)->field_0x18 = 0x105b7620/*ROM*/;
  }
  return (cls_105b7748 *)param_1;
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
void scsi_prevent_allow_cmd_delete(cls_105b7620 *param_1,uint param_2)

{
  if (param_1 != (cls_105b7620 *)0x0) {
    param_1->field_0x18 = 0x105b7620/*ROM*/;
    cls_105b7748_delete((cls_105b7748 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d dispatch_state_transition_104adbd8 @ 0x104adbd8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
uint32_t scsi_prevent_allow_cmd_exec(cls_105b7620 *param_1,uint32_t param_2,uint32_t param_3,int *param_4)

{
  uint uVar1;
  int iVar2;
  
  uVar1 = dispatch_virtual_slot_two_104af096((int)param_1,4,1);
  uVar1 = uVar1 & 3;
  if (uVar1 == 0) {
    iVar2 = set_object_state_flags(param_4,0,0);
  }
  else if (uVar1 == 2) {
    iVar2 = set_object_state_flags(param_4,1,0);
  }
  else if (uVar1 == 1) {
    iVar2 = set_object_state_flags(param_4,0,1);
  }
  else {
    if (uVar1 != 3) {
      invoke_virtual_slot_two_104ae2e4(param_1);
      return 0;
    }
    iVar2 = set_object_state_flags(param_4,1,1);
  }
  if (iVar2 == 0) {
    invoke_virtual_slot_two_104ae294(param_1);
  }
  else {
    invoke_virtual_slot_two_104ae35c(param_1);
  }
  return 0;
}
