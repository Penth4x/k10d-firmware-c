/* @k10d FUN_104abed0 @ 0x104abed0
 * unit: 210_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t usb_hdc_mgr_get_ctrl(int param_1)

{
  return *(uint32_t *)(param_1 + 0x28);
}
