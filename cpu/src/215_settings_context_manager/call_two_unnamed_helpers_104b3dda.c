/* @k10d call_two_unnamed_helpers_104b3dda @ 0x104b3dda
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 215_settings_context_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_device_mgr.h"

void call_two_unnamed_helpers_104b3dda(void)

{
  usb_device_mgr_diag_stack((UsbDeviceMgr *)(uintptr_t)(usb_device_mgr_get_instance()));
  return;
}
