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
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_ep0_pipe.h"
#include "usb_msc_data_pipe.h"
#include "usb_ptp_data_pipe.h"
#include "usb_desc_mgr.h"
#include "usb_hdc_mgr.h"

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
