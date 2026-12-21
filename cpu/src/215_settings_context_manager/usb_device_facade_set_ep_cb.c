/* @k10d FUN_104b3e0e @ 0x104b3e0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_device_mgr.h"

void usb_device_facade_set_ep_cb(uint32_t param_1,uint32_t param_2)

{
  uint32_t uVar1;
  
  uVar1 = (uint32_t)(uintptr_t)usb_device_mgr_get_instance();
  usb_device_mgr_set_ep_cb((UsbDeviceMgr *)(uintptr_t)(uVar1),(void *)(uintptr_t)param_2);
  return;
}
