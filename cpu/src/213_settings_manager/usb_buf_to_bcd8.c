/* @k10d FUN_104acae4 @ 0x104acae4
 * unit: 213_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint usb_buf_to_bcd8(uint param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  if ((int)param_1 < 100) {
    if (9 < (int)param_1) {
      do {
        param_1 = param_1 - 10 & 0xff;
        uVar1 = uVar1 + 0x10 & 0xff;
      } while (9 < param_1);
    }
    uVar1 = uVar1 + param_1 & 0xff;
  }
  return uVar1;
}
