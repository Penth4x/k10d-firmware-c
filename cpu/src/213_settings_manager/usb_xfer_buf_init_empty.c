/* @k10d FUN_104ad2d4 @ 0x104ad2d4
 * unit: 213_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void usb_xfer_buf_init_empty(uint32_t *param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4)

{
  *param_1 = param_2;
  param_1[1] = param_3;
  param_1[2] = 0;
  param_1[3] = 0;
  *(uint8_t *)(param_1 + 4) = param_4;
  return;
}
