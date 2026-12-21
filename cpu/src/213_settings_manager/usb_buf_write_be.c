/* @k10d FUN_104acb86 @ 0x104acb86
 * unit: 213_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t usb_buf_write_be(int param_1,uint param_2,uint param_3)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_3 < 4) {
    if (0 < (int)param_3) {
      do {
        *(char *)(param_1 + param_3 + -1) = (char)param_2;
        param_3 = param_3 - 1 & 0xff;
        param_2 = param_2 >> 8;
      } while (param_3 != 0);
    }
    uVar1 = 1;
  }
  return uVar1;
}
