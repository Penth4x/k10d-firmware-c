/* @k10d FUN_104ad2ea @ 0x104ad2ea
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 213_settings_manager (address-natural: after FUN_104ad2d4 0x104ad2d4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void usb_xfer_buf_init_full(uint32_t *param_1,uint32_t param_2,uint32_t param_3,uint8_t param_4)

{
  *param_1 = param_2;
  param_1[1] = param_3;
  param_1[2] = 0;
  param_1[3] = param_3;
  *(uint8_t *)(param_1 + 4) = param_4;
  return;
}
