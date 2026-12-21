/* @k10d store_and_init_pointer @ 0x104ace92
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 213_settings_manager (unit names are model-proposed)
 * purpose:
 *   Stores a pointer returned by a helper into the object at offset 4 and calls an
 *   initializer on it.
 * summary:
 *   The function calls get_or_init_ram_buffer_104aba0c to obtain a byte pointer, stores it
 *   in the first field of the object pointed to by param_1 (at offset 4), and then calls
 *   initialize_exposure_metering_state on that pointer. It returns 1. The specific roles of
 *   the callees are unknown, so the operation is described mechanically as storing and
 *   initializing a pointer member.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "usb_hdc_mgr.h"

uint32_t usb_hdc_subsystem_init(cls_105b7418 *param_1)

{
  byte *pbVar1;
  
  pbVar1 = (byte *)usb_hdc_mgr_get_instance();
  *(byte **)((byte *)param_1 + 4) = pbVar1;
  usb_hdc_mgr_init((UsbHdcMgr *)(uintptr_t)(pbVar1));
  return 1;
}
