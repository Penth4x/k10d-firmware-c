#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_device_task.h"
#include "usb_ep0_pipe.h"
#include "usb_msc_data_pipe.h"
#include "usb_ptp_data_pipe.h"
#include "usb_desc_mgr.h"
#include "usb_hdc_mgr.h"
#include "usb_ctrl_dispatcher.h"
#include "usb_device_mgr.h"

/* @k10d get_or_init_ram_buffer_104b172a @ 0x104b172a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Returns a pointer to a RAM buffer, initializing it once via two helper calls if a flag
 *   is unset.
 * summary:
 *   Checks the global flag iRam80049280; if zero, sets it to 1 and calls
 *   alloc_and_zero_struct_104b247a and prepend_to_singly_linked_list with SDRAM addresses.
 *   Always returns the constant pointer 0x80049234. The callees' roles are unknown, so the
 *   specific subsystem cannot be determined.
 * @end */
uint32_t usb_device_mgr_get_instance(void)

{
  if (iRam80049280 == 0) {
    iRam80049280 = 1;
    usb_device_mgr_new((void *)0x80049234/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800106d8/*SDRAM*/);
  }
  return 0x80049234/*SDRAM*/;
}

/* @k10d init_object_with_subobjects_104b1762 @ 0x104b1762
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Initializes a large object by allocating and linking multiple sub-objects and setting
 *   up internal pointers.
 * summary:
 *   The function populates a structure (param_1) with pointers to newly created objects
 *   from various classes (cls_105d70a0, cls_105fa6fc, etc.). It calls helper functions
 *   (map_array_with_helper, alloc_two_object_array) to initialize specific fields and
 *   allocates heap memory for additional state (cls_105b7f20, cls_105b7f38, etc.). It sets
 *   up virtual method pointers and internal links between these sub-objects, returning 1 on
 *   success.
 * @end */
uint32_t usb_device_mgr_init(int *param_1,uint32_t param_2)

{
  short sVar1;
  uint32_t uVar2;
  byte *pbVar3;
  int iVar4;
  uint16_t uVar8;
  uint16_t uVar9;
  cls_105b7f38 *pcVar5;
  cls_105b7f50 *pcVar6;
  int *piVar7;
  int iVar10;
  int iVar11;
  int *piVar12;
  /* stock frame offsets 0x24..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_24[1];
    uint8_t pad_0_[16];
    uint32_t auStack_10[2];
  } frame_;
  piVar12 = (int *)frame_.auStack_24;
  uVar2 = (uint32_t)(uintptr_t)usb_desc_mgr_get_instance();
  usb_desc_mgr_init((UsbDescMgr *)(uintptr_t)((uint32_t *)(uVar2)),(int)(param_2));
  pbVar3 = (byte *)usb_hdc_mgr_get_instance();
  uVar2 = get_or_init_sram_block_1052b652();
  iVar4 = (uintptr_t)(cls_105d70a0_new((cls_105d70a0 *)0x0));
  param_1[9] = iVar4;
  iVar4 = (uintptr_t)(cls_105fa6fc_new((cls_105fa6fc *)0x0));
  param_1[10] = iVar4;
  iVar4 = (uintptr_t)(cls_105fa6d4_new((cls_105fa6d4 *)0x0));
  param_1[0xb] = iVar4;
  iVar4 = (uintptr_t)(cls_105fa6ac_new((cls_105fa6ac *)0x0));
  param_1[0xc] = iVar4;
  frame_.auStack_10[0] = 0;
  frame_.auStack_10[1] = 1;
  iVar4 = usb_device_mgr_build_ep_array(param_1,0,&frame_.auStack_10[0],2);
  *param_1 = iVar4;
  iVar4 = usb_device_mgr_build_ep_array(param_1,1,&frame_.auStack_10[0],2);
  param_1[1] = iVar4;
  uVar8 = lookup_table_entry_by_key(uVar2,0,0,1);
  uVar9 = lookup_table_entry_by_key(uVar2,0,1,1);
  iVar4 = usb_device_mgr_build_ctrl_pipes(param_1,uVar8,uVar9);
  param_1[2] = iVar4;
  uVar8 = lookup_table_entry_by_key(uVar2,2,0,1);
  uVar9 = lookup_table_entry_by_key(uVar2,2,1,1);
  iVar4 = usb_device_mgr_build_ctrl_pipes(param_1,uVar8,uVar9);
  param_1[3] = iVar4;
  uVar8 = lookup_table_entry_by_key(uVar2,3,0,1);
  uVar9 = lookup_table_entry_by_key(uVar2,3,1,1);
  iVar4 = usb_device_mgr_build_ctrl_pipes(param_1,uVar8,uVar9);
  param_1[4] = iVar4;
  uVar8 = lookup_table_entry_by_key(uVar2,2,0,1);
  iVar4 = lookup_table_entry_by_key(uVar2,2,1,1);
  iVar4 = usb_device_mgr_build_ep0_handlers(param_1,uVar8,iVar4,0x80);
  param_1[0xd] = iVar4;
  iVar4 = usb_device_mgr_build_std_reqs(param_1,pbVar3);
  param_1[5] = iVar4;
  iVar4 = (uintptr_t)(usb_device_mgr_build_class_reqs((int *)(param_1),(uint32_t)(pbVar3)));
  param_1[7] = iVar4;
  iVar4 = (uintptr_t)(usb_ep0_pipe_new((UsbEp0Pipe *)(uintptr_t)((cls_105b7f20 *)0x0),0x200));
  param_1[0xf] = iVar4;
  pcVar5 = (cls_105b7f38 *)heap_alloc((void *)0x1c);
  if (pcVar5 == (cls_105b7f38 *)0x0) {
    pcVar5 = (cls_105b7f38 *)0x0;
  }
  else {
    usb_msc_data_pipe_new((UsbMscDataPipe *)(uintptr_t)(pcVar5));
  }
  param_1[0x10] = (int)pcVar5;
  pcVar6 = (cls_105b7f50 *)heap_alloc((void *)0x1c);
  if (pcVar6 == (cls_105b7f50 *)0x0) {
    pcVar6 = (cls_105b7f50 *)0x0;
  }
  else {
    usb_ptp_data_pipe_new((UsbPtpDataPipe *)(uintptr_t)(pcVar6));
  }
  param_1[0x11] = (int)pcVar6;
  iVar4 = param_1[7];
  iVar10 = param_1[0xf];
  iVar11 = param_1[0x10];
  *piVar12 = (int)pcVar6;
  iVar4 = usb_device_mgr_register_all_reqs((int)param_1,iVar4,iVar10,iVar11,*piVar12);
  param_1[8] = iVar4;
  piVar7 = (int *)heap_alloc((void *)0x4c);
  param_1[0x12] = (int)piVar7;
  if (piVar7 != (int *)0x0) {
    usb_device_task_new(piVar7);
    (((vtbl_entry*)(*piVar7))[2].fn)((int)((vtbl_entry*)(*piVar7))[2].adj + (int)piVar7,0);
    piVar7 = (int *)param_1[0x12];
    iVar4 = *piVar7;
    sVar1 = *(short *)(iVar4 + 0xa8);
    uVar2 = (uint32_t)(uintptr_t)usb_hdc_mgr_get_ctrl((UsbHdcMgr *)(uintptr_t)((int)(pbVar3)));
    (((vtbl_entry*)(iVar4))[21].fn)((int)piVar7 + (int)sVar1,uVar2);
    *(int *)(param_1[0x12] + 0x28) = param_1[0xf];
    *(int *)(param_1[0x12] + 0x2c) = param_1[0x10];
    *(int *)(param_1[0x12] + 0x30) = param_1[0x11];
    *(int *)(param_1[0x12] + 0x34) = param_1[8];
  }
  if (param_1[0x12] == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = param_1[0x12] + 0x1c;
  }
  usb_ep0_pipe_set_cb((UsbEp0Pipe *)(uintptr_t)(param_1[0xf]),(void *)(uintptr_t)iVar4);
  if (param_1[0x12] == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = param_1[0x12] + 0x18;
  }
  *(int *)(param_1[10] + 8) = iVar4;
  if (param_1[0x12] == 0) {
    iVar4 = 0;
  }
  else {
    iVar4 = param_1[0x12] + 0x18;
  }
  *(int *)(param_1[0xb] + 4) = iVar4;
  return 1;
}

/* @k10d invoke_virtual_slot_3_on_object_array @ 0x104b1a26
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_mgr_start(int *param_1, uint32_t param_x1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = 0;
  do {
    iVar1 = uVar2 * 4;
    iVar3 = **(int **)(*param_1 + iVar1);
    (((vtbl_entry*)(iVar3))[5].fn)((int)*(int **)(*param_1 + iVar1) + (int)((vtbl_entry*)(iVar3))[5].adj,0);
    iVar3 = **(int **)(param_1[1] + iVar1);
    uVar2 = uVar2 + 1 & 0xff;
    (((vtbl_entry*)(iVar3))[5].fn)
              ((int)*(int **)(param_1[1] + iVar1) + (int)((vtbl_entry*)(iVar3))[5].adj,0);
    iVar3 = **(int **)(*param_1 + iVar1);
    (((vtbl_entry*)(iVar3))[3].fn)((int)*(int **)(*param_1 + iVar1) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
    iVar3 = **(int **)(param_1[1] + iVar1);
    (((vtbl_entry*)(iVar3))[3].fn)
              ((int)*(int **)(param_1[1] + iVar1) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
  } while (uVar2 < 2);
  uVar2 = 0;
  do {
    iVar1 = uVar2 * 4;
    iVar3 = **(int **)(param_1[2] + iVar1);
    (((vtbl_entry*)(iVar3))[3].fn)
              ((int)*(int **)(param_1[2] + iVar1) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
    iVar3 = **(int **)(param_1[3] + iVar1);
    uVar2 = uVar2 + 1 & 0xff;
    (((vtbl_entry*)(iVar3))[3].fn)
              ((int)*(int **)(param_1[3] + iVar1) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
    iVar3 = **(int **)(param_1[4] + iVar1);
    (((vtbl_entry*)(iVar3))[3].fn)
              ((int)*(int **)(param_1[4] + iVar1) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
    iVar3 = **(int **)(param_1[0xd] + iVar1);
    (((vtbl_entry*)(iVar3))[3].fn)
              ((int)*(int **)(param_1[0xd] + iVar1) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
  } while (uVar2 < 2);
  iVar1 = **(int **)param_1[5];
  (((vtbl_entry*)(iVar1))[3].fn)((int)*(int **)param_1[5] + (int)((vtbl_entry*)(iVar1))[3].adj,0);
  iVar1 = **(int **)(param_1[5] + 4);
  (((vtbl_entry*)(iVar1))[3].fn)((int)*(int **)(param_1[5] + 4) + (int)((vtbl_entry*)(iVar1))[3].adj,0);
  iVar1 = **(int **)(param_1[5] + 8);
  (((vtbl_entry*)(iVar1))[3].fn)((int)*(int **)(param_1[5] + 8) + (int)((vtbl_entry*)(iVar1))[3].adj,0);
  iVar1 = *(int *)param_1[0xf];
  (((vtbl_entry*)(iVar1))[2].fn)(param_1[0xf] + (int)((vtbl_entry*)(iVar1))[2].adj);
  iVar1 = *(int *)param_1[0x10];
  (((vtbl_entry*)(iVar1))[2].fn)(param_1[0x10] + (int)((vtbl_entry*)(iVar1))[2].adj);
  iVar1 = *(int *)param_1[0x11];
  (((vtbl_entry*)(iVar1))[2].fn)(param_1[0x11] + (int)((vtbl_entry*)(iVar1))[2].adj);
  return_1_stub_104b423a((uint32_t)(param_1[8]));
  iVar1 = *(int *)param_1[0x12];
  (((vtbl_entry*)(iVar1))[3].fn)(param_1[0x12] + (int)((vtbl_entry*)(iVar1))[3].adj,0);
  return;
}

/* @k10d release_object_member_refs @ 0x104b1bbc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a struct's pointer fields, invoking a virtual method with argument 3 on
 *   each non-null object and freeing the container arrays.
 * summary:
 *   The function systematically processes fields at indices 0 through 0x12 of the input
 *   structure. For each field containing an object pointer, it calls virtual slot 1 (offset
 *   0xc) with the value 3, likely signaling a release or close operation. It also calls
 *   heap_free_2 on several fields, which appears to be a deallocation or cleanup routine
 *   for the container pointers. All processed fields are set to zero to prevent double-
 *   frees.
 * @end */
void usb_device_mgr_teardown(int *param_1)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  
  piVar1 = (int *)param_1[0xb];
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  param_1[0xb] = 0;
  piVar1 = (int *)param_1[10];
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  param_1[10] = 0;
  piVar1 = (int *)param_1[9];
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  param_1[9] = 0;
  piVar1 = (int *)param_1[0x12];
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  param_1[0x12] = 0;
  free_heap_block_if_flagged_104b4186(param_1[8],3);
  param_1[8] = 0;
  heap_free_2((void *)(uintptr_t)(param_1[7]));
  param_1[7] = 0;
  piVar1 = (int *)param_1[0x11];
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  param_1[0x11] = 0;
  piVar1 = (int *)param_1[0x10];
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  param_1[0x10] = 0;
  piVar1 = (int *)param_1[0xf];
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  param_1[0xf] = 0;
  heap_free_2((void *)(uintptr_t)(param_1[0xe]));
  uVar2 = 2;
  do {
    iVar3 = (uVar2 - 1) * 4;
    piVar1 = *(int **)(param_1[0xd] + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    uVar2 = uVar2 - 1 & 0xff;
    *(uint32_t *)(param_1[0xd] + iVar3) = 0;
  } while (uVar2 != 0);
  heap_free_2((void *)(uintptr_t)(param_1[0xd]));
  param_1[0xd] = 0;
  uVar2 = 2;
  do {
    iVar3 = (uVar2 - 1) * 4;
    piVar1 = *(int **)(param_1[4] + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    uVar2 = uVar2 - 1 & 0xff;
    *(uint32_t *)(param_1[4] + iVar3) = 0;
  } while (uVar2 != 0);
  heap_free_2((void *)(uintptr_t)(param_1[4]));
  param_1[4] = 0;
  uVar2 = 2;
  do {
    iVar3 = (uVar2 - 1) * 4;
    piVar1 = *(int **)(param_1[3] + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    uVar2 = uVar2 - 1 & 0xff;
    *(uint32_t *)(param_1[3] + iVar3) = 0;
  } while (uVar2 != 0);
  heap_free_2((void *)(uintptr_t)(param_1[3]));
  param_1[3] = 0;
  uVar2 = 2;
  do {
    iVar3 = (uVar2 - 1) * 4;
    piVar1 = *(int **)(param_1[2] + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    uVar2 = uVar2 - 1 & 0xff;
    *(uint32_t *)(param_1[2] + iVar3) = 0;
  } while (uVar2 != 0);
  heap_free_2((void *)(uintptr_t)(param_1[2]));
  param_1[2] = 0;
  uVar2 = 2;
  do {
    iVar3 = (uVar2 - 1) * 4;
    piVar1 = *(int **)(*param_1 + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    uVar2 = uVar2 - 1 & 0xff;
    *(uint32_t *)(*param_1 + iVar3) = 0;
  } while (uVar2 != 0);
  heap_free_2((void *)(uintptr_t)(*param_1));
  *param_1 = 0;
  uVar2 = 2;
  do {
    iVar3 = (uVar2 - 1) * 4;
    piVar1 = *(int **)(param_1[1] + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    uVar2 = uVar2 - 1 & 0xff;
    *(uint32_t *)(param_1[1] + iVar3) = 0;
  } while (uVar2 != 0);
  heap_free_2((void *)(uintptr_t)(param_1[1]));
  param_1[1] = 0;
  return;
}

/* @k10d call_helper_with_offset_field_104b1e62 @ 0x104b1e62
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Reads a pointer from offset 0x48 of the object and calls a helper with that pointer
 *   plus 4.
 * summary:
 *   The function dereferences the integer at param_1 + 0x48, adds 4 to it, and passes the
 *   result as the sole argument to kernel_diag_taskstack. It performs no other operations
 *   and returns void. The role of the object field and the callee is not determinable from
 *   the provided information.
 * @end */
void usb_device_mgr_diag_stack(int param_1)

{
  kernel_diag_taskstack((cls_105a2c1c *)((*(int *)(param_1 + 0x48) + 4)));
  return;
}

/* @k10d update_object_state_and_call_vtable @ 0x104b1e76
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_mgr_set_ep_cb(int param_1,uint32_t param_2)

{
  usb_msc_data_pipe_set_cb((UsbMscDataPipe *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x40))), (void *)(uintptr_t)(param_2));
  usb_ptp_data_pipe_set_cb((UsbPtpDataPipe *)(uintptr_t)((int)(*(uint32_t *)(param_1 + 0x44))), (void *)(uintptr_t)(param_2));
  *(uint32_t *)(*(int *)(param_1 + 0x30) + 4) = param_2;
  return;
}

/* @k10d invoke_virtual_method_on_nested_object_104b1ea6 @ 0x104b1ea6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object stored at offset 0x48 of the input object.
 * summary:
 *   The function dereferences the pointer at offset 0x48 of param_1 to get an object
 *   pointer. It then performs a virtual call to the method at offset 0xa4 of that nested
 *   object, passing the nested object as the 'this' pointer. No other side effects or
 *   specific camera subsystem behavior are evident from the pseudocode alone.
 * @end */
void usb_device_mgr_on_vbus(int param_1, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = **(int **)(param_1 + 0x48);
  (((vtbl_entry*)(iVar1))[20].fn)((int)*(int **)(param_1 + 0x48) + (int)((vtbl_entry*)(iVar1))[20].adj,param_x1);
  return;
}

/* @k10d FUN_104b1ec2 @ 0x104b1ec2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 214_settings_manager (address-natural: after invoke_virtual_method_on_nested_object_104b1ea6 0x104b1ea6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
int usb_device_mgr_get_hdc_iface(int param_1)

{
  int iVar1;
  
  if (*(int *)(param_1 + 0x48) == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = *(int *)(param_1 + 0x48) + 0x1c;
  }
  return iVar1;
}

/* @k10d FUN_104b1ed4 @ 0x104b1ed4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 214_settings_manager (address-natural: after invoke_virtual_method_on_nested_object_104b1ea6 0x104b1ea6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void usb_device_mgr_set_max_lun(int param_1,char param_2)

{
  **(char **)(*(int *)(param_1 + 0x24) + 0xc) = param_2 + -1;
  return;
}

/* @k10d map_array_with_helper @ 0x104b1ee2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates an int array and fills it by applying build_object_with_nested_refs to each
 *   element of a source array.
 * summary:
 *   Allocates param_4 * 4 bytes via heap_alloc_2. Iterates param_4 times, calling
 *   build_object_with_nested_refs with param_1, param_2, and the i-th element of the array
 *   at param_3. Stores the result in the newly allocated array and returns the pointer.
 * @end */
int usb_device_mgr_build_ep_array(void *param_1,uint32_t param_2,void *param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  
  iVar1 = heap_alloc_2(param_4 << 2);
  uVar4 = 0;
  if (0 < param_4) {
    do {
      iVar3 = uVar4 * 4;
      iVar2 = usb_device_mgr_build_get_desc_req((int)param_1,param_2,*(uint32_t *)((int)param_3 + iVar3));
      uVar4 = uVar4 + 1 & 0xff;
      *(int *)(iVar1 + iVar3) = iVar2;
    } while ((int)uVar4 < param_4);
  }
  return iVar1;
}

/* @k10d alloc_two_object_array @ 0x104b1f28
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
int usb_device_mgr_build_ctrl_pipes(void *param_1,ushort param_2,uint16_t param_3)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  ushort auStack_c [2];
  
  iVar1 = heap_alloc_2(8);
  auStack_c[0] = param_2;
  auStack_c[1] = param_3;
  uVar3 = 0;
  do {
    iVar4 = uVar3 * 4;
    uVar2 = (uint32_t)cls_105d7118_new((cls_105d7118 *)0x0,(uint)auStack_c[uVar3]);
    uVar3 = uVar3 + 1 & 0xff;
    *(uint32_t *)(iVar1 + iVar4) = uVar2;
  } while (uVar3 < 2);
  return iVar1;
}

/* @k10d allocate_two_element_array @ 0x104b1f74
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a two-element array of pointers, each pointing to a newly created object of
 *   size param_3*param_4.
 * summary:
 *   The function allocates memory for an array of two pointers and a data buffer of size
 *   param_3*param_4*4 bytes. It stores the data buffer pointer at offset 0x38 of param_1.
 *   It then loops twice, calling cls_1061e14c_new to create two objects, passing the data
 *   buffer and dimensions as arguments, and stores the resulting pointers in the allocated
 *   array. The function returns the pointer to the array of object pointers.
 * @end */
int usb_device_mgr_build_ep0_handlers(void *param_1,ushort param_2,int param_3,int param_4)

{
  int iVar1;
  uint32_t uVar2;
  uint uVar3;
  int iVar4;
  ushort auStack_c [2];
  
  iVar1 = heap_alloc_2(8);
  heap_alloc_2(8);
  auStack_c[1] = (ushort)param_3;
  auStack_c[0] = param_2;
  uVar2 = heap_alloc_2(param_4 * param_3 * 4);
  *(uint32_t *)((int)param_1 + 0x38) = uVar2;
  uVar3 = 0;
  do {
    iVar4 = uVar3 * 4;
    uVar2 = (uint32_t)(cls_1061e14c_new((cls_1061e14c *)0x0,(uint)auStack_c[uVar3], *(uint32_t *)((int)param_1 + 0x38),param_4 * param_3));
    uVar3 = uVar3 + 1 & 0xff;
    *(uint32_t *)(iVar1 + iVar4) = uVar2;
  } while (uVar3 < 2);
  return iVar1;
}

/* @k10d build_object_with_nested_refs @ 0x104b1fec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
int usb_device_mgr_build_get_desc_req(int param_1,uint32_t param_2,uint32_t param_3)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  uint32_t uVar4;
  
  uVar1 = (uintptr_t)(cls_105d7078_new((cls_105d7078 *)0x0));
  iVar2 = (uintptr_t)(usb_ctrl_dispatcher_new((UsbCtrlDispatcher *)0));
  iVar3 = (uintptr_t)(cls_105c20d0_new((cls_105c20d0 *)0x0));
  uVar4 = (uint32_t)(uintptr_t)usb_desc_mgr_get_instance();
  usb_desc_mgr_select_speed((UsbDescMgr *)(uintptr_t)((uint32_t *)(uVar4)),uVar1,param_2,param_3);
  usb_ctrl_dispatcher_register_req((UsbCtrlDispatcher *)(uintptr_t)((int *)(iVar2)),(void *)(uintptr_t)uVar1,6);
  usb_ctrl_dispatcher_register_req((UsbCtrlDispatcher *)(uintptr_t)((int *)(iVar2)),(void *)(uintptr_t)*(uint32_t *)(param_1 + 0x24),0xfe);
  usb_ctrl_dispatcher_register_req((UsbCtrlDispatcher *)(uintptr_t)((int *)(iVar2)),(void *)(uintptr_t)*(uint32_t *)(param_1 + 0x28),100);
  usb_ctrl_dispatcher_register_req((UsbCtrlDispatcher *)(uintptr_t)((int *)(iVar2)),(void *)(uintptr_t)*(uint32_t *)(param_1 + 0x2c),0x66);
  usb_ctrl_dispatcher_register_req((UsbCtrlDispatcher *)(uintptr_t)((int *)(iVar2)),(void *)(uintptr_t)*(uint32_t *)(param_1 + 0x2c),0xff);
  usb_ctrl_dispatcher_register_req((UsbCtrlDispatcher *)(uintptr_t)((int *)(iVar2)),(void *)(uintptr_t)*(uint32_t *)(param_1 + 0x30),0x67);
  uVar1 = (uintptr_t)(cls_105d70c8_new((cls_105d70c8 *)0x0));
  uVar4 = (uintptr_t)(cls_105d70f0_new((cls_105d70f0 *)0x0));
  **(uint32_t **)(iVar2 + 0x10) = uVar1;
  *(uint32_t *)(*(int *)(iVar2 + 0x10) + 4) = uVar4;
  *(int *)(iVar3 + 8) = iVar2;
  return iVar3;
}

/* @k10d build_object_array_from_source @ 0x104b20c0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates an array of new objects and copies two 4-byte fields from a source array into
 *   each.
 * summary:
 *   Reads a count from the first byte of param_2, heap-allocates count*4 bytes for an array
 *   of pointers, and allocates a new object per entry via cls_105b8160_new. For each entry
 *   it copies 4 bytes from the array at *(param_2+0x20) into offset 4 and 4 bytes from the
 *   array at *(param_2+0x24) into offset 8 of the new object, storing the object pointer in
 *   the result array. Returns the pointer to the allocated array.
 * @end */
int usb_device_mgr_build_std_reqs(void *param_1,byte *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  
  uVar5 = (uint)*param_2;
  uVar4 = 0;
  iVar2 = heap_alloc_2(uVar5 << 2);
  if (uVar5 != 0) {
    do {
      iVar3 = (uintptr_t)(cls_105b8160_new((cls_105b8160 *)0x0));
      iVar1 = uVar4 * 4;
      *(int *)(iVar2 + iVar1) = iVar3;
      *(uint32_t *)(iVar3 + 4) = *(uint32_t *)(*(int *)(param_2 + 0x20) + iVar1);
      uVar4 = uVar4 + 1 & 0xff;
      *(uint32_t *)(iVar3 + 8) = *(uint32_t *)(*(int *)(param_2 + 0x24) + iVar1);
    } while (uVar4 < uVar5);
  }
  return iVar2;
}

/* @k10d build_four_entry_parameter_table @ 0x104b2112
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
uint32_t * usb_device_mgr_build_class_reqs(int *param_1, uint32_t param_x1)

{
  uint32_t *puVar1;
  uint32_t uVar2;
  
  *(uint8_t *)(param_1 + 6) = 4;
  puVar1 = (uint32_t *)heap_alloc_2(0x10);
  uVar2 = (uintptr_t)(alloc_and_init_28_byte_struct((uint8_t *)0x0,3,1,1));
  *puVar1 = uVar2;
  allocate_struct_buffers((byte *)uVar2);
  cond_store_indexed_f10_104b3fbc(uVar2,0,*(uint32_t *)param_1[5]);
  cond_store_indexed_f10_104b3fbc(uVar2,1,*(uint32_t *)param_1[2]);
  cond_store_indexed_f10_104b3fbc(uVar2,2,*(uint32_t *)*param_1);
  cond_store_indexed_f14_104b3fd8(uVar2,0,*(uint32_t *)(param_1[5] + 4));
  cond_store_indexed_f18_104b3ff4(uVar2,0,*(uint32_t *)(param_1[5] + 8));
  uVar2 = (uintptr_t)(alloc_and_init_28_byte_struct((uint8_t *)0x0,3,1,1));
  puVar1[1] = uVar2;
  allocate_struct_buffers((byte *)uVar2);
  cond_store_indexed_f10_104b3fbc(uVar2,0,*(uint32_t *)param_1[5]);
  cond_store_indexed_f10_104b3fbc(uVar2,1,*(uint32_t *)(param_1[2] + 4));
  cond_store_indexed_f10_104b3fbc(uVar2,2,*(uint32_t *)param_1[1]);
  cond_store_indexed_f14_104b3fd8(uVar2,0,*(uint32_t *)(param_1[5] + 4));
  cond_store_indexed_f18_104b3ff4(uVar2,0,*(uint32_t *)(param_1[5] + 8));
  uVar2 = (uintptr_t)(alloc_and_init_28_byte_struct((uint8_t *)0x0,3,3,2));
  puVar1[2] = uVar2;
  allocate_struct_buffers((byte *)uVar2);
  cond_store_indexed_f10_104b3fbc(uVar2,0,*(uint32_t *)param_1[5]);
  cond_store_indexed_f10_104b3fbc(uVar2,1,*(uint32_t *)param_1[2]);
  cond_store_indexed_f10_104b3fbc(uVar2,2,*(uint32_t *)(*param_1 + 4));
  cond_store_indexed_f14_104b3fd8(uVar2,0,*(uint32_t *)(param_1[5] + 4));
  cond_store_indexed_f14_104b3fd8(uVar2,1,*(uint32_t *)param_1[0xd]);
  cond_store_indexed_f14_104b3fd8(uVar2,2,*(uint32_t *)param_1[3]);
  cond_store_indexed_f18_104b3ff4(uVar2,0,*(uint32_t *)(param_1[5] + 8));
  cond_store_indexed_f18_104b3ff4(uVar2,1,*(uint32_t *)param_1[4]);
  uVar2 = (uintptr_t)(alloc_and_init_28_byte_struct((uint8_t *)0x0,3,3,2));
  puVar1[3] = uVar2;
  allocate_struct_buffers((byte *)uVar2);
  cond_store_indexed_f10_104b3fbc(uVar2,0,*(uint32_t *)param_1[5]);
  cond_store_indexed_f10_104b3fbc(uVar2,1,*(uint32_t *)(param_1[2] + 4));
  cond_store_indexed_f10_104b3fbc(uVar2,2,*(uint32_t *)(param_1[1] + 4));
  cond_store_indexed_f14_104b3fd8(uVar2,0,*(uint32_t *)(param_1[5] + 4));
  cond_store_indexed_f14_104b3fd8(uVar2,1,*(uint32_t *)(param_1[0xd] + 4));
  cond_store_indexed_f14_104b3fd8(uVar2,2,*(uint32_t *)(param_1[3] + 4));
  cond_store_indexed_f18_104b3ff4(uVar2,0,*(uint32_t *)(param_1[5] + 8));
  cond_store_indexed_f18_104b3ff4(uVar2,1,*(uint32_t *)(param_1[4] + 4));
  return puVar1;
}

/* @k10d configure_parameter_array @ 0x104b2394
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a handle, applies three settings to an array of items, and configures four
 *   sub-parameters.
 * summary:
 *   The function calls alloc_two_byte_pair_record to obtain a handle stored at
 *   param_1+0x20. It iterates through an array of pointers in param_2 (counted by
 *   param_1+0x18), calling three functions at 0x104b3f8c, 0x104b3f9c, and 0x104b3fac for
 *   each element with parameters param_3, param_4, and param_5. Finally, it calls
 *   insert_entry_into_ring_buffer four times with values from a structure pointed to by
 *   param_1+0x1c, using indices (1,1), (1,2), (2,1), and (2,2). The handle is returned.
 * @end */
uint32_t
usb_device_mgr_register_all_reqs(int param_1,int param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5)

{
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  
  uVar1 = (uintptr_t)(alloc_two_byte_pair_record((uint8_t *)0x0,2,2));
  *(uint32_t *)(param_1 + 0x20) = uVar1;
  uVar3 = 0;
  alloc_and_zero_2d_array((byte *)uVar1);
  if (*(char *)(param_1 + 0x18) != '\0') {
    do {
      iVar2 = uVar3 * 4;
      cond_store_field_0x4_104b3f8c(*(uint32_t *)(param_2 + iVar2),param_3);
      cond_store_field_0x8_104b3f9c(*(uint32_t *)(param_2 + iVar2),param_4);
      cond_store_field_0xc_104b3fac(*(uint32_t *)(param_2 + iVar2),param_5);
      uVar3 = uVar3 + 1 & 0xff;
    } while (uVar3 < *(byte *)(param_1 + 0x18));
  }
  insert_entry_into_ring_buffer((byte *)(*(uint32_t *)(param_1 + 0x20)),(int)(**(uint32_t **)(param_1 + 0x1c)),(ushort)(1),(short)(1));
  insert_entry_into_ring_buffer((byte *)(*(uint32_t *)(param_1 + 0x20)),(int)(*(uint32_t *)(*(int *)(param_1 + 0x1c) + 4)),(ushort)(1),(short)(2));
  insert_entry_into_ring_buffer((byte *)(*(uint32_t *)(param_1 + 0x20)),(int)(*(uint32_t *)(*(int *)(param_1 + 0x1c) + 8)),(ushort)(2),(short)(1));
  insert_entry_into_ring_buffer((byte *)(*(uint32_t *)(param_1 + 0x20)),(int)(*(uint32_t *)(*(int *)(param_1 + 0x1c) + 0xc)),(ushort)(2),(short)(2));
  return *(uint32_t *)(param_1 + 0x20);
}

/* @k10d alloc_and_zero_struct_104b247a @ 0x104b247a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 214_settings_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a 0x4c-byte heap block (or uses a provided pointer) and zeroes all 19 words
 *   of it.
 * summary:
 *   If param_1 is NULL, calls heap_alloc(0x4c) to obtain a 76-byte buffer; otherwise uses
 *   the caller-supplied pointer. In either case, writes zero to every 4-byte slot (indices
 *   0..0x12) plus one explicit byte at offset 0x18, fully clearing the structure. No other
 *   side effects or device I/O are performed.
 * @end */
void usb_device_mgr_new(uint32_t *param_1)

{
  if ((param_1 != (uint32_t *)0x0) ||
     (param_1 = (uint32_t *)heap_alloc((void *)0x4c), param_1 != (uint32_t *)0x0)) {
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
    param_1[3] = 0;
    param_1[4] = 0;
    param_1[5] = 0;
    *(uint8_t *)(param_1 + 6) = 0;
    param_1[7] = 0;
    param_1[8] = 0;
    param_1[9] = 0;
    param_1[10] = 0;
    param_1[0xb] = 0;
    param_1[0xc] = 0;
    param_1[0xd] = 0;
    param_1[0xe] = 0;
    param_1[0xf] = 0;
    param_1[0x10] = 0;
    param_1[0x11] = 0;
    param_1[0x12] = 0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104b24e0 @ 0x104b24e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_mgr_delete(int param_1,uint param_2)

{
  if ((param_1 != 0) && ((param_2 & 1) != 0)) {
    heap_free((void *)(param_1));
  }
  return;
}
