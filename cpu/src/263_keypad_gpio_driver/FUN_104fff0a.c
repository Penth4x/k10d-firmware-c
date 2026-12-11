/* @k10d FUN_104fff0a @ 0x104fff0a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 88 bytes)
 * unit: 263_keypad_gpio_driver (address-natural: after adjust_image_processor_gain_104ffb94 0x104ffb94)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104fff0a(uint32_t param_1,uint param_2,uint param_3,int param_4,uint param_5)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (param_4 == 1) {
    if ((param_2 & 0xf) != 0) {
      uVar1 = 0xc;
    }
    if ((param_3 & 7) != 0) {
      uVar1 = 0xc;
    }
  }
  else if (param_4 == 2) {
    if ((param_2 & 0xf) != 0) {
      uVar1 = 0xc;
    }
    if ((param_3 & 0xf) != 0) {
      uVar1 = 0xc;
    }
  }
  else {
    uVar1 = 0xf;
  }
  if (0x2000 < (int)param_2) {
    uVar1 = 0xc;
  }
  if (0x1000 < (int)param_3) {
    uVar1 = 0xc;
  }
  if (16700000 < param_5) {
    uVar1 = 0xc;
  }
  return uVar1;
}
