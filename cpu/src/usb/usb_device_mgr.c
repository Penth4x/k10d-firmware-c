#include "frv_intrinsics.h"
#include "runtime_list_ops.h"
#include "globals.h"
#include "funcs.h"
#include "sr_calibration.h"
#include "settings_mgr_288.h"
#include "capture_param_mgr.h"
#include "rtos_task.h"
#include "usb_mode_config.h"
#include "usb_mode_registry.h"
#include "usb_pipe_pair.h"
#include "usb_device_task.h"
#include "usb_ep0_pipe.h"
#include "usb_msc_data_pipe.h"
#include "usb_ptp_data_pipe.h"
#include "usb_desc_mgr.h"
#include "usb_hdc_mgr.h"
#include "usb_ctrl_dispatcher.h"
#include "usb_device_mgr.h"
#include "usb_desc_helpers.h"
#include "camera_mode_ops_b.h"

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
UsbDeviceMgr *usb_device_mgr_get_instance(void)
{
  if (iRam80049280 == 0) {
    iRam80049280 = 1;
    usb_device_mgr_new((UsbDeviceMgr *)0x80049234/*SDRAM*/);
    prepend_to_singly_linked_list((void *)0x800106d8/*SDRAM*/);
  }
  return (UsbDeviceMgr *)0x80049234/*SDRAM*/;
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
uint32_t usb_device_mgr_init(UsbDeviceMgr *self,uint32_t param_2)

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
  self->req_get_max_lun = (void *)(uintptr_t)(iVar4);
  iVar4 = (uintptr_t)(cls_105fa6fc_new((cls_105fa6fc *)0x0));
  self->req_ptp_cancel = (void *)(uintptr_t)(iVar4);
  iVar4 = (uintptr_t)(cls_105fa6d4_new((cls_105fa6d4 *)0x0));
  self->req_ptp_reset = (void *)(uintptr_t)(iVar4);
  iVar4 = (uintptr_t)(cls_105fa6ac_new((cls_105fa6ac *)0x0));
  self->req_ptp_status = (void *)(uintptr_t)(iVar4);
  frame_.auStack_10[0] = 0;
  frame_.auStack_10[1] = 1;
  iVar4 = usb_device_mgr_build_ep_array(self,0,&frame_.auStack_10[0],2);
  self->ep_set_0 = (void **)(uintptr_t)(iVar4);
  iVar4 = usb_device_mgr_build_ep_array(self,1,&frame_.auStack_10[0],2);
  self->ep_set_1 = (void **)(uintptr_t)(iVar4);
  uVar8 = lookup_table_entry_by_key(uVar2,0,0,1);
  uVar9 = lookup_table_entry_by_key(uVar2,0,1,1);
  iVar4 = usb_device_mgr_build_ctrl_pipes(self,uVar8,uVar9);
  self->ctrl_pipes_0 = (void **)(uintptr_t)(iVar4);
  uVar8 = lookup_table_entry_by_key(uVar2,2,0,1);
  uVar9 = lookup_table_entry_by_key(uVar2,2,1,1);
  iVar4 = usb_device_mgr_build_ctrl_pipes(self,uVar8,uVar9);
  self->ctrl_pipes_1 = (void **)(uintptr_t)(iVar4);
  uVar8 = lookup_table_entry_by_key(uVar2,3,0,1);
  uVar9 = lookup_table_entry_by_key(uVar2,3,1,1);
  iVar4 = usb_device_mgr_build_ctrl_pipes(self,uVar8,uVar9);
  self->ctrl_pipes_2 = (void **)(uintptr_t)(iVar4);
  uVar8 = lookup_table_entry_by_key(uVar2,2,0,1);
  iVar4 = lookup_table_entry_by_key(uVar2,2,1,1);
  iVar4 = usb_device_mgr_build_ep0_handlers(self,uVar8,iVar4,0x80);
  self->ep0_handlers = (void **)(uintptr_t)(iVar4);
  iVar4 = usb_device_mgr_build_std_reqs(self,pbVar3);
  self->std_reqs = (void **)(uintptr_t)(iVar4);
  iVar4 = (uintptr_t)(usb_device_mgr_build_class_reqs(self,(uint32_t)(pbVar3)));
  self->mode_tables = (void **)(uintptr_t)(iVar4);
  iVar4 = (uintptr_t)(usb_ep0_pipe_new((UsbEp0Pipe *)(uintptr_t)((cls_105b7f20 *)0x0),0x200));
  self->ep0_pipe = (UsbEp0Pipe *)(uintptr_t)(iVar4);
  pcVar5 = (cls_105b7f38 *)heap_alloc((void *)0x1c);
  if (pcVar5 == (cls_105b7f38 *)0x0) {
    pcVar5 = (cls_105b7f38 *)0x0;
  }
  else {
    usb_msc_data_pipe_new((UsbMscDataPipe *)(uintptr_t)(pcVar5));
  }
  self->msc_pipe = (UsbMscDataPipe *)(uintptr_t)((int)pcVar5);
  pcVar6 = (cls_105b7f50 *)heap_alloc((void *)0x1c);
  if (pcVar6 == (cls_105b7f50 *)0x0) {
    pcVar6 = (cls_105b7f50 *)0x0;
  }
  else {
    usb_ptp_data_pipe_new((UsbPtpDataPipe *)(uintptr_t)(pcVar6));
  }
  self->ptp_pipe = (UsbPtpDataPipe *)(uintptr_t)((int)pcVar6);
  iVar4 = (int)(uintptr_t)self->mode_tables;
  iVar10 = (int)(uintptr_t)self->ep0_pipe;
  iVar11 = (int)(uintptr_t)self->msc_pipe;
  *piVar12 = (int)pcVar6;
  iVar4 = usb_device_mgr_register_all_reqs(self,iVar4,iVar10,iVar11,*piVar12);
  self->mode_ring = (void *)(uintptr_t)(iVar4);
  piVar7 = (int *)heap_alloc((void *)0x4c);
  self->dev_task = (UsbDeviceTask *)(uintptr_t)((int)piVar7);
  if (piVar7 != (int *)0x0) {
    usb_device_task_new((UsbDeviceTask *)piVar7);
    (((vtbl_entry*)(*piVar7))[2].fn)((int)((vtbl_entry*)(*piVar7))[2].adj + (int)piVar7,0);
    piVar7 = (int *)(int)(uintptr_t)self->dev_task;
    iVar4 = *piVar7;
    sVar1 = *(short *)(iVar4 + 0xa8);
    uVar2 = (uint32_t)(uintptr_t)usb_hdc_mgr_get_ctrl((UsbHdcMgr *)(uintptr_t)((int)(pbVar3)));
    (((vtbl_entry*)(iVar4))[21].fn)((int)piVar7 + (int)sVar1,uVar2);
    *(int *)((int)(uintptr_t)&self->dev_task->ep0_pipe) = (int)(uintptr_t)self->ep0_pipe;
    *(int *)((int)(uintptr_t)&self->dev_task->msc_pipe) = (int)(uintptr_t)self->msc_pipe;
    *(int *)((int)(uintptr_t)&self->dev_task->ptp_pipe) = (int)(uintptr_t)self->ptp_pipe;
    *(int *)((int)(uintptr_t)&self->dev_task->mode_ring) = (int)(uintptr_t)self->mode_ring;
  }
  if (self->dev_task == (UsbDeviceTask *)0x0) {
    iVar4 = 0;
  }
  else {
    iVar4 = (int)(uintptr_t)&self->dev_task->vtable_1c;
  }
  usb_ep0_pipe_set_cb((UsbEp0Pipe *)(uintptr_t)((int)(uintptr_t)self->ep0_pipe),(void *)(uintptr_t)iVar4);
  if (self->dev_task == (UsbDeviceTask *)0x0) {
    iVar4 = 0;
  }
  else {
    iVar4 = (int)(uintptr_t)&self->dev_task->vtable_18;
  }
  *(int *)((int)(uintptr_t)self->req_ptp_cancel + 8) = iVar4;
  if (self->dev_task == (UsbDeviceTask *)0x0) {
    iVar4 = 0;
  }
  else {
    iVar4 = (int)(uintptr_t)&self->dev_task->vtable_18;
  }
  *(int *)((int)(uintptr_t)self->req_ptp_reset + 4) = iVar4;
  return 1;
}

/* @k10d invoke_virtual_slot_3_on_object_array @ 0x104b1a26
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_mgr_start(UsbDeviceMgr *self, uint32_t param_x1)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  
  uVar2 = 0;
  do {
    iVar1 = uVar2 * 4;
    iVar3 = **(int **)((int)(uintptr_t)self->ep_set_0 + iVar1);
    (((vtbl_entry*)(iVar3))[5].fn)((int)*(int **)((int)(uintptr_t)self->ep_set_0 + iVar1) + (int)((vtbl_entry*)(iVar3))[5].adj,0);
    iVar3 = **(int **)((int)(uintptr_t)self->ep_set_1 + iVar1);
    uVar2 = uVar2 + 1 & 0xff;
    (((vtbl_entry*)(iVar3))[5].fn)
              ((int)*(int **)((int)(uintptr_t)self->ep_set_1 + iVar1) + (int)((vtbl_entry*)(iVar3))[5].adj,0);
    iVar3 = **(int **)((int)(uintptr_t)self->ep_set_0 + iVar1);
    (((vtbl_entry*)(iVar3))[3].fn)((int)*(int **)((int)(uintptr_t)self->ep_set_0 + iVar1) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
    iVar3 = **(int **)((int)(uintptr_t)self->ep_set_1 + iVar1);
    (((vtbl_entry*)(iVar3))[3].fn)
              ((int)*(int **)((int)(uintptr_t)self->ep_set_1 + iVar1) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
  } while (uVar2 < 2);
  uVar2 = 0;
  do {
    iVar1 = uVar2 * 4;
    iVar3 = **(int **)((int)(uintptr_t)self->ctrl_pipes_0 + iVar1);
    (((vtbl_entry*)(iVar3))[3].fn)
              ((int)*(int **)((int)(uintptr_t)self->ctrl_pipes_0 + iVar1) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
    iVar3 = **(int **)((int)(uintptr_t)self->ctrl_pipes_1 + iVar1);
    uVar2 = uVar2 + 1 & 0xff;
    (((vtbl_entry*)(iVar3))[3].fn)
              ((int)*(int **)((int)(uintptr_t)self->ctrl_pipes_1 + iVar1) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
    iVar3 = **(int **)((int)(uintptr_t)self->ctrl_pipes_2 + iVar1);
    (((vtbl_entry*)(iVar3))[3].fn)
              ((int)*(int **)((int)(uintptr_t)self->ctrl_pipes_2 + iVar1) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
    iVar3 = **(int **)((int)(uintptr_t)self->ep0_handlers + iVar1);
    (((vtbl_entry*)(iVar3))[3].fn)
              ((int)*(int **)((int)(uintptr_t)self->ep0_handlers + iVar1) + (int)((vtbl_entry*)(iVar3))[3].adj,0);
  } while (uVar2 < 2);
  iVar1 = **(int **)(int)(uintptr_t)self->std_reqs;
  (((vtbl_entry*)(iVar1))[3].fn)((int)*(int **)(int)(uintptr_t)self->std_reqs + (int)((vtbl_entry*)(iVar1))[3].adj,0);
  iVar1 = **(int **)((int)(uintptr_t)self->std_reqs + 4);
  (((vtbl_entry*)(iVar1))[3].fn)((int)*(int **)((int)(uintptr_t)self->std_reqs + 4) + (int)((vtbl_entry*)(iVar1))[3].adj,0);
  iVar1 = **(int **)((int)(uintptr_t)self->std_reqs + 8);
  (((vtbl_entry*)(iVar1))[3].fn)((int)*(int **)((int)(uintptr_t)self->std_reqs + 8) + (int)((vtbl_entry*)(iVar1))[3].adj,0);
  iVar1 = *(int *)(int)(uintptr_t)self->ep0_pipe;
  (((vtbl_entry*)(iVar1))[2].fn)((int)(uintptr_t)self->ep0_pipe + (int)((vtbl_entry*)(iVar1))[2].adj);
  iVar1 = *(int *)(int)(uintptr_t)self->msc_pipe;
  (((vtbl_entry*)(iVar1))[2].fn)((int)(uintptr_t)self->msc_pipe + (int)((vtbl_entry*)(iVar1))[2].adj);
  iVar1 = *(int *)(int)(uintptr_t)self->ptp_pipe;
  (((vtbl_entry*)(iVar1))[2].fn)((int)(uintptr_t)self->ptp_pipe + (int)((vtbl_entry*)(iVar1))[2].adj);
  usb_mode_registry_stub_one((UsbModeRegistry *)(uintptr_t)((uint32_t)((int)(uintptr_t)self->mode_ring)));
  iVar1 = *(int *)(int)(uintptr_t)self->dev_task;
  (((vtbl_entry*)(iVar1))[3].fn)((int)(uintptr_t)self->dev_task + (int)((vtbl_entry*)(iVar1))[3].adj,0);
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
void usb_device_mgr_teardown(UsbDeviceMgr *self)

{
  int *piVar1;
  uint uVar2;
  int iVar3;
  
  piVar1 = (int *)(int)(uintptr_t)self->req_ptp_reset;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  self->req_ptp_reset = (void *)(uintptr_t)(0);
  piVar1 = (int *)(int)(uintptr_t)self->req_ptp_cancel;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  self->req_ptp_cancel = (void *)(uintptr_t)(0);
  piVar1 = (int *)(int)(uintptr_t)self->req_get_max_lun;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  self->req_get_max_lun = (void *)(uintptr_t)(0);
  piVar1 = (int *)(int)(uintptr_t)self->dev_task;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  self->dev_task = (UsbDeviceTask *)(uintptr_t)(0);
  usb_mode_registry_delete((UsbModeRegistry *)(uintptr_t)((int)(uintptr_t)self->mode_ring),3);
  self->mode_ring = (void *)(uintptr_t)(0);
  heap_free_2((void *)(uintptr_t)((int)(uintptr_t)self->mode_tables));
  self->mode_tables = (void **)(uintptr_t)(0);
  piVar1 = (int *)(int)(uintptr_t)self->ptp_pipe;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  self->ptp_pipe = (UsbPtpDataPipe *)(uintptr_t)(0);
  piVar1 = (int *)(int)(uintptr_t)self->msc_pipe;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  self->msc_pipe = (UsbMscDataPipe *)(uintptr_t)(0);
  piVar1 = (int *)(int)(uintptr_t)self->ep0_pipe;
  if (piVar1 != (int *)0x0) {
    (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
  }
  self->ep0_pipe = (UsbEp0Pipe *)(uintptr_t)(0);
  heap_free_2((void *)(uintptr_t)((int)(uintptr_t)self->field_38));
  uVar2 = 2;
  do {
    iVar3 = (uVar2 - 1) * 4;
    piVar1 = *(int **)((int)(uintptr_t)self->ep0_handlers + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    uVar2 = uVar2 - 1 & 0xff;
    *(uint32_t *)((int)(uintptr_t)self->ep0_handlers + iVar3) = 0;
  } while (uVar2 != 0);
  heap_free_2((void *)(uintptr_t)((int)(uintptr_t)self->ep0_handlers));
  self->ep0_handlers = (void **)(uintptr_t)(0);
  uVar2 = 2;
  do {
    iVar3 = (uVar2 - 1) * 4;
    piVar1 = *(int **)((int)(uintptr_t)self->ctrl_pipes_2 + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    uVar2 = uVar2 - 1 & 0xff;
    *(uint32_t *)((int)(uintptr_t)self->ctrl_pipes_2 + iVar3) = 0;
  } while (uVar2 != 0);
  heap_free_2((void *)(uintptr_t)((int)(uintptr_t)self->ctrl_pipes_2));
  self->ctrl_pipes_2 = (void **)(uintptr_t)(0);
  uVar2 = 2;
  do {
    iVar3 = (uVar2 - 1) * 4;
    piVar1 = *(int **)((int)(uintptr_t)self->ctrl_pipes_1 + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    uVar2 = uVar2 - 1 & 0xff;
    *(uint32_t *)((int)(uintptr_t)self->ctrl_pipes_1 + iVar3) = 0;
  } while (uVar2 != 0);
  heap_free_2((void *)(uintptr_t)((int)(uintptr_t)self->ctrl_pipes_1));
  self->ctrl_pipes_1 = (void **)(uintptr_t)(0);
  uVar2 = 2;
  do {
    iVar3 = (uVar2 - 1) * 4;
    piVar1 = *(int **)((int)(uintptr_t)self->ctrl_pipes_0 + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    uVar2 = uVar2 - 1 & 0xff;
    *(uint32_t *)((int)(uintptr_t)self->ctrl_pipes_0 + iVar3) = 0;
  } while (uVar2 != 0);
  heap_free_2((void *)(uintptr_t)((int)(uintptr_t)self->ctrl_pipes_0));
  self->ctrl_pipes_0 = (void **)(uintptr_t)(0);
  uVar2 = 2;
  do {
    iVar3 = (uVar2 - 1) * 4;
    piVar1 = *(int **)((int)(uintptr_t)self->ep_set_0 + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    uVar2 = uVar2 - 1 & 0xff;
    *(uint32_t *)((int)(uintptr_t)self->ep_set_0 + iVar3) = 0;
  } while (uVar2 != 0);
  heap_free_2((void *)(uintptr_t)((int)(uintptr_t)self->ep_set_0));
  self->ep_set_0 = (void **)(uintptr_t)(0);
  uVar2 = 2;
  do {
    iVar3 = (uVar2 - 1) * 4;
    piVar1 = *(int **)((int)(uintptr_t)self->ep_set_1 + iVar3);
    if (piVar1 != (int *)0x0) {
      (((vtbl_entry*)(*piVar1))[1].fn)((int)*(short *)(*piVar1 + 8) + (int)piVar1,3);
    }
    uVar2 = uVar2 - 1 & 0xff;
    *(uint32_t *)((int)(uintptr_t)self->ep_set_1 + iVar3) = 0;
  } while (uVar2 != 0);
  heap_free_2((void *)(uintptr_t)((int)(uintptr_t)self->ep_set_1));
  self->ep_set_1 = (void **)(uintptr_t)(0);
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
 *   result as the sole argument to rtos_task_start. It performs no other operations
 *   and returns void. The role of the object field and the callee is not determinable from
 *   the provided information.
 * @end */
void usb_device_mgr_diag_stack(UsbDeviceMgr *self)
{
  rtos_task_start((RtosTask *)self->dev_task->task_base);
  return;
}

/* @k10d update_object_state_and_call_vtable @ 0x104b1e76
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_mgr_set_ep_cb(UsbDeviceMgr *self, void *cb)
{
  usb_msc_data_pipe_set_cb(self->msc_pipe, cb);
  usb_ptp_data_pipe_set_cb(self->ptp_pipe, cb);
  *(uint32_t *)((uint8_t *)self->req_ptp_status + 4) = (uint32_t)(uintptr_t)cb;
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
void usb_device_mgr_on_vbus(UsbDeviceMgr *self, uint32_t param_x1)
{
  int iVar1;

  iVar1 = (int)self->dev_task->vtable;
  (((vtbl_entry *)iVar1)[20].fn)((int)(uintptr_t)self->dev_task + (int)((vtbl_entry *)iVar1)[20].adj, param_x1);
  return;
}

/* @k10d FUN_104b1ec2 @ 0x104b1ec2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 214_settings_manager (address-natural: after invoke_virtual_method_on_nested_object_104b1ea6 0x104b1ea6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void *usb_device_mgr_get_hdc_iface(UsbDeviceMgr *self)
{
  if (self->dev_task == (UsbDeviceTask *)0x0) {
    return (void *)0x0;
  }
  return (void *)&self->dev_task->vtable_1c;
}

/* @k10d FUN_104b1ed4 @ 0x104b1ed4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 214_settings_manager (address-natural: after invoke_virtual_method_on_nested_object_104b1ea6 0x104b1ea6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
void usb_device_mgr_set_max_lun(UsbDeviceMgr *self, char num_luns)
{
  **(char **)((uint8_t *)self->req_get_max_lun + 0xc) = (char)(num_luns - 1);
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
int usb_device_mgr_build_ep_array(UsbDeviceMgr *self,uint32_t param_2,void *param_3,int param_4)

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
      iVar2 = usb_device_mgr_build_get_desc_req(self,param_2,*(uint32_t *)((int)param_3 + iVar3));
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
int usb_device_mgr_build_ctrl_pipes(UsbDeviceMgr *self,ushort param_2,uint16_t param_3)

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
int usb_device_mgr_build_ep0_handlers(UsbDeviceMgr *self,ushort param_2,int param_3,int param_4)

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
  self->field_38 = (void *)(uintptr_t)(uVar2);
  uVar3 = 0;
  do {
    iVar4 = uVar3 * 4;
    uVar2 = (uint32_t)(uintptr_t)usb_bulk_pipe_handler_new((UsbBulkPipeHandler *)0, (uint32_t)auStack_c[uVar3], (uint32_t)(uintptr_t)self->field_38, (uint32_t)(param_4 * param_3));
    uVar3 = uVar3 + 1 & 0xff;
    *(uint32_t *)(iVar1 + iVar4) = uVar2;
  } while (uVar3 < 2);
  return iVar1;
}

/* @k10d build_object_with_nested_refs @ 0x104b1fec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
int usb_device_mgr_build_get_desc_req(UsbDeviceMgr *self,uint32_t param_2,uint32_t param_3)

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
  usb_ctrl_dispatcher_register_req((UsbCtrlDispatcher *)(uintptr_t)((int *)(iVar2)),(void *)(uintptr_t)(uint32_t)(uintptr_t)self->req_get_max_lun,0xfe);
  usb_ctrl_dispatcher_register_req((UsbCtrlDispatcher *)(uintptr_t)((int *)(iVar2)),(void *)(uintptr_t)(uint32_t)(uintptr_t)self->req_ptp_cancel,100);
  usb_ctrl_dispatcher_register_req((UsbCtrlDispatcher *)(uintptr_t)((int *)(iVar2)),(void *)(uintptr_t)(uint32_t)(uintptr_t)self->req_ptp_reset,0x66);
  usb_ctrl_dispatcher_register_req((UsbCtrlDispatcher *)(uintptr_t)((int *)(iVar2)),(void *)(uintptr_t)(uint32_t)(uintptr_t)self->req_ptp_reset,0xff);
  usb_ctrl_dispatcher_register_req((UsbCtrlDispatcher *)(uintptr_t)((int *)(iVar2)),(void *)(uintptr_t)(uint32_t)(uintptr_t)self->req_ptp_status,0x67);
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
int usb_device_mgr_build_std_reqs(UsbDeviceMgr *self,byte *param_2)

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
      iVar3 = (uintptr_t)(usb_pipe_pair_new((UsbPipePair *)(uintptr_t)((cls_105b8160 *)0x0)));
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
uint32_t * usb_device_mgr_build_class_reqs(UsbDeviceMgr *self, uint32_t param_x1)

{
  uint32_t *puVar1;
  uint32_t uVar2;
  
  self->mode_count = 4;
  puVar1 = (uint32_t *)heap_alloc_2(0x10);
  uVar2 = (uintptr_t)usb_mode_config_new((UsbModeConfig *)0x0,3,1,1);
  *puVar1 = uVar2;
  usb_mode_config_alloc((UsbModeConfig *)(uintptr_t)uVar2);
  usb_mode_config_set_ep0_ep((UsbModeConfig *)(uintptr_t)uVar2,0,(void *)(uintptr_t)*(uint32_t *)self->std_reqs);
  usb_mode_config_set_ep0_ep((UsbModeConfig *)(uintptr_t)uVar2,1,(void *)(uintptr_t)*(uint32_t *)self->ctrl_pipes_0);
  usb_mode_config_set_ep0_ep((UsbModeConfig *)(uintptr_t)uVar2,2,(void *)(uintptr_t)*(uint32_t *)self->ep_set_0);
  usb_mode_config_set_msc_ep((UsbModeConfig *)(uintptr_t)uVar2,0,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->std_reqs + 4));
  usb_mode_config_set_ptp_ep((UsbModeConfig *)(uintptr_t)uVar2,0,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->std_reqs + 8));
  uVar2 = (uintptr_t)usb_mode_config_new((UsbModeConfig *)0x0,3,1,1);
  puVar1[1] = uVar2;
  usb_mode_config_alloc((UsbModeConfig *)(uintptr_t)uVar2);
  usb_mode_config_set_ep0_ep((UsbModeConfig *)(uintptr_t)uVar2,0,(void *)(uintptr_t)*(uint32_t *)self->std_reqs);
  usb_mode_config_set_ep0_ep((UsbModeConfig *)(uintptr_t)uVar2,1,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->ctrl_pipes_0 + 4));
  usb_mode_config_set_ep0_ep((UsbModeConfig *)(uintptr_t)uVar2,2,(void *)(uintptr_t)*(uint32_t *)self->ep_set_1);
  usb_mode_config_set_msc_ep((UsbModeConfig *)(uintptr_t)uVar2,0,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->std_reqs + 4));
  usb_mode_config_set_ptp_ep((UsbModeConfig *)(uintptr_t)uVar2,0,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->std_reqs + 8));
  uVar2 = (uintptr_t)usb_mode_config_new((UsbModeConfig *)0x0,3,3,2);
  puVar1[2] = uVar2;
  usb_mode_config_alloc((UsbModeConfig *)(uintptr_t)uVar2);
  usb_mode_config_set_ep0_ep((UsbModeConfig *)(uintptr_t)uVar2,0,(void *)(uintptr_t)*(uint32_t *)self->std_reqs);
  usb_mode_config_set_ep0_ep((UsbModeConfig *)(uintptr_t)uVar2,1,(void *)(uintptr_t)*(uint32_t *)self->ctrl_pipes_0);
  usb_mode_config_set_ep0_ep((UsbModeConfig *)(uintptr_t)uVar2,2,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->ep_set_0 + 4));
  usb_mode_config_set_msc_ep((UsbModeConfig *)(uintptr_t)uVar2,0,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->std_reqs + 4));
  usb_mode_config_set_msc_ep((UsbModeConfig *)(uintptr_t)uVar2,1,(void *)(uintptr_t)*(uint32_t *)self->ep0_handlers);
  usb_mode_config_set_msc_ep((UsbModeConfig *)(uintptr_t)uVar2,2,(void *)(uintptr_t)*(uint32_t *)self->ctrl_pipes_1);
  usb_mode_config_set_ptp_ep((UsbModeConfig *)(uintptr_t)uVar2,0,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->std_reqs + 8));
  usb_mode_config_set_ptp_ep((UsbModeConfig *)(uintptr_t)uVar2,1,(void *)(uintptr_t)*(uint32_t *)self->ctrl_pipes_2);
  uVar2 = (uintptr_t)usb_mode_config_new((UsbModeConfig *)0x0,3,3,2);
  puVar1[3] = uVar2;
  usb_mode_config_alloc((UsbModeConfig *)(uintptr_t)uVar2);
  usb_mode_config_set_ep0_ep((UsbModeConfig *)(uintptr_t)uVar2,0,(void *)(uintptr_t)*(uint32_t *)self->std_reqs);
  usb_mode_config_set_ep0_ep((UsbModeConfig *)(uintptr_t)uVar2,1,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->ctrl_pipes_0 + 4));
  usb_mode_config_set_ep0_ep((UsbModeConfig *)(uintptr_t)uVar2,2,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->ep_set_1 + 4));
  usb_mode_config_set_msc_ep((UsbModeConfig *)(uintptr_t)uVar2,0,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->std_reqs + 4));
  usb_mode_config_set_msc_ep((UsbModeConfig *)(uintptr_t)uVar2,1,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->ep0_handlers + 4));
  usb_mode_config_set_msc_ep((UsbModeConfig *)(uintptr_t)uVar2,2,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->ctrl_pipes_1 + 4));
  usb_mode_config_set_ptp_ep((UsbModeConfig *)(uintptr_t)uVar2,0,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->std_reqs + 8));
  usb_mode_config_set_ptp_ep((UsbModeConfig *)(uintptr_t)uVar2,1,(void *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->ctrl_pipes_2 + 4));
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
usb_device_mgr_register_all_reqs(UsbDeviceMgr *self,int param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5)

{
  uint32_t uVar1;
  int iVar2;
  uint uVar3;
  
  uVar1 = (uintptr_t)usb_mode_registry_new((UsbModeRegistry *)0x0,2,2);
  self->mode_ring = (void *)(uintptr_t)uVar1;
  uVar3 = 0;
  usb_mode_registry_alloc((UsbModeRegistry *)(uintptr_t)uVar1);
  if ((char)self->mode_count != '\0') {
    do {
      iVar2 = uVar3 * 4;
      usb_mode_config_set_ep0_pipe((UsbModeConfig *)(uintptr_t)*(uint32_t *)(param_2 + iVar2),(UsbEp0Pipe *)(uintptr_t)param_3);
      usb_mode_config_set_msc_pipe((UsbModeConfig *)(uintptr_t)*(uint32_t *)(param_2 + iVar2),(UsbMscDataPipe *)(uintptr_t)param_4);
      usb_mode_config_set_ptp_pipe((UsbModeConfig *)(uintptr_t)*(uint32_t *)(param_2 + iVar2),(UsbPtpDataPipe *)(uintptr_t)param_5);
      uVar3 = uVar3 + 1 & 0xff;
    } while (uVar3 < self->mode_count);
  }
  usb_mode_registry_register((UsbModeRegistry *)self->mode_ring,(UsbModeConfig *)(uintptr_t)*(uint32_t *)self->mode_tables,(ushort)1,(short)1);
  usb_mode_registry_register((UsbModeRegistry *)self->mode_ring,(UsbModeConfig *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->mode_tables + 4),(ushort)1,(short)2);
  usb_mode_registry_register((UsbModeRegistry *)self->mode_ring,(UsbModeConfig *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->mode_tables + 8),(ushort)2,(short)1);
  usb_mode_registry_register((UsbModeRegistry *)self->mode_ring,(UsbModeConfig *)(uintptr_t)*(uint32_t *)((int)(uintptr_t)self->mode_tables + 0xc),(ushort)2,(short)2);
  return (uint32_t)(uintptr_t)self->mode_ring;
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
void usb_device_mgr_new(UsbDeviceMgr *self)
{
  if ((self != (UsbDeviceMgr *)0x0) ||
     (self = (UsbDeviceMgr *)heap_alloc((void *)sizeof(UsbDeviceMgr)), self != (UsbDeviceMgr *)0x0)) {
    self->ep_set_0 = (void **)0x0;
    self->ep_set_1 = (void **)0x0;
    self->ctrl_pipes_0 = (void **)0x0;
    self->ctrl_pipes_1 = (void **)0x0;
    self->ctrl_pipes_2 = (void **)0x0;
    self->std_reqs = (void **)0x0;
    self->mode_count = 0;
    self->mode_tables = (void **)0x0;
    self->mode_ring = (void *)0x0;
    self->req_get_max_lun = (void *)0x0;
    self->req_ptp_cancel = (void *)0x0;
    self->req_ptp_reset = (void *)0x0;
    self->req_ptp_status = (void *)0x0;
    self->ep0_handlers = (void **)0x0;
    self->field_38 = (void *)0x0;
    self->ep0_pipe = (UsbEp0Pipe *)0x0;
    self->msc_pipe = (UsbMscDataPipe *)0x0;
    self->ptp_pipe = (UsbPtpDataPipe *)0x0;
    self->dev_task = (UsbDeviceTask *)0x0;
  }
  return;
}

/* @k10d free_heap_if_flag_set_104b24e0 @ 0x104b24e0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
void usb_device_mgr_delete(UsbDeviceMgr *self, uint param_2)
{
  if ((self != (UsbDeviceMgr *)0x0) && ((param_2 & 1) != 0)) {
    heap_free((void *)self);
  }
  return;
}
