/* @k10d FUN_104b359e @ 0x104b359e
 * unit: 214_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t usb_device_task_set_desc_mgr(int param_1,int param_2)

{
  *(int *)(param_1 + 0x24) = param_2;
  *(int *)(param_2 + 0x10) = param_1 + 0x18;
  return 1;
}
