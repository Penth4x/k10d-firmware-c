#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_hdc_ctrl_base.h"

/* @k10d cls_105b73a8_new @ 0x104acc88
 * name: verified (structural evidence: heap_alloc(0x14) when NULL; stores vtable 0x105b73a8; returns param_1)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Constructor of class cls_105b73a8 (vtable 0x105b73a8, 0x14 bytes): heap-allocates the
 *   object when this is NULL, initialises it, returns it.
 * summary:
 *   VERIFIED: heap_alloc(0x14) when NULL; stores vtable 0x105b73a8; returns param_1
 * @end */
cls_1059e2e0 * usb_hdc_ctrl_base_new(cls_105b73a8 *param_1)

{
  if ((param_1 != (cls_105b73a8 *)0x0) ||
     (param_1 = (cls_105b73a8 *)heap_alloc((void *)0x14), (cls_1059e2e0 *)param_1 != (cls_1059e2e0 *)0x0)) {
    cls_1059e2e0_new((cls_1059e2e0 *)param_1);
    ((cls_1059e2e0 *)param_1)->field_0x4 = 0x105b73a8/*ROM*/;
    ((uint32_t *)&((((cls_1059e2e0 *)param_1)->field_0x8)))[0] = 0x105b73f0/*ROM*/;
    ((cls_1059e2e0 *)param_1)->field3_0x10 = 0;
  }
  return (cls_1059e2e0 *)param_1;
}

/* @k10d cls_105b73a8_delete @ 0x104accce
 * name: verified (structural evidence: stores vtable 0x105b73a8 to *this; heap_free(this) under (param_2 & 1))
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b73a8 (vtable 0x105b73a8): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b73a8 to *this; heap_free(this) under (param_2 & 1)
 * @end */
void usb_hdc_ctrl_base_delete(cls_105b73a8 *param_1,uint param_2)

{
  if (param_1 != (cls_105b73a8 *)0x0) {
    param_1->field_0x4 = 0x105b73a8/*ROM*/;
    ((uint32_t *)&(param_1->field_0x8))[0] = 0x105b73f0/*ROM*/;
    cls_1059e2e0_delete((cls_1059e2e0 *)param_1,0);
    if ((param_2 & 1) != 0) {
      heap_free((void *)param_1);
    }
  }
  return;
}

/* @k10d invoke_virtual_slot_5_104acd10 @ 0x104acd10
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_base_notify_slot5(void *param_1,int param_2)

{
  int iVar1;
  
  iVar1 = **(int **)((int)param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[5].fn)((int)*(int **)((int)param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[5].adj,param_2);
  return;
}

/* @k10d invoke_virtual_slot_three_104acd2c @ 0x104acd2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_base_notify_slot4(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[4].fn)((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[4].adj);
  return;
}

/* @k10d invoke_virtual_slot_two_104acd48 @ 0x104acd48
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_base_notify_slot2(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[2].fn)((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[2].adj,param_2);
  return;
}

/* @k10d invoke_virtual_slot_two_104acd64 @ 0x104acd64
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_base_notify_slot3(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[3].fn)((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[3].adj);
  return;
}

/* @k10d invoke_virtual_slot_7_104acd80 @ 0x104acd80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_base_notify_slot7(void *param_1)

{
  int iVar1;
  
  iVar1 = **(int **)((int)param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[7].fn)((int)*(int **)((int)param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[7].adj);
  return;
}

/* @k10d invoke_virtual_slot_8_104acd9c @ 0x104acd9c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_base_notify_slot8(void *param_1)

{
  int iVar1;
  
  iVar1 = **(int **)((int)param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[8].fn)((int)*(int **)((int)param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[8].adj);
  return;
}

/* @k10d invoke_virtual_slot_seven_104acdb8 @ 0x104acdb8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_base_notify_slot9(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[9].fn)((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[9].adj);
  return;
}

/* @k10d invoke_virtual_slot_10_104acdd4 @ 0x104acdd4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_base_notify_slot10(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[10].fn)((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[10].adj);
  return;
}

/* @k10d invoke_virtual_slot_11_104acdf0 @ 0x104acdf0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_base_notify_slot11(void *param_1)

{
  int iVar1;
  
  iVar1 = **(int **)((int)param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[11].fn)((int)*(int **)((int)param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[11].adj);
  return;
}

/* @k10d invoke_virtual_slot_12_104ace0c @ 0x104ace0c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_base_notify_slot12(void *param_1)

{
  int iVar1;
  
  iVar1 = **(int **)((int)param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[12].fn)((int)*(int **)((int)param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[12].adj);
  return;
}

/* @k10d invoke_virtual_slot_14_104ace28 @ 0x104ace28
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_base_notify_slot14(int param_1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[14].fn)((int)*(int **)(param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[14].adj);
  return;
}

/* @k10d invoke_virtual_slot_15_104ace44 @ 0x104ace44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 213_settings_manager (unit names are model-proposed)
 * @end */
void usb_hdc_ctrl_base_notify_slot15(void *param_1)

{
  int iVar1;
  
  iVar1 = **(int **)((int)param_1 + 0x10);
  (((vtbl_entry*)(iVar1))[15].fn)((int)*(int **)((int)param_1 + 0x10) + (int)((vtbl_entry*)(iVar1))[15].adj);
  return;
}
