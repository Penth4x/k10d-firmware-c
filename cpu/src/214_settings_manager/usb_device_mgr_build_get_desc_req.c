/* @k10d build_object_with_nested_refs @ 0x104b1fec
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 214_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_ctrl_dispatcher.h"
#include "usb_desc_mgr.h"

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
