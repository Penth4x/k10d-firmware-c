/* @k10d FUN_104b26bc @ 0x104b26bc
 * unit: 214_settings_manager (recovered via Ghidra decompile; stock-exec leak target; cleaned via clean.apply_all)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t usb_ctrl_dispatcher_register_req(int *param_1,uint32_t param_2,uint param_3)

{
  uint uVar1;
  
  uVar1 = 0;
  do {
    if (param_3 == *(byte *)(uVar1 + 0x105b7ecc/*ROM*/)) {
      *(uint32_t *)(*param_1 + uVar1 * 4) = param_2;
      return 1;
    }
    uVar1 = uVar1 + 1;
  } while (uVar1 < 0x10);
  return 0;
}
