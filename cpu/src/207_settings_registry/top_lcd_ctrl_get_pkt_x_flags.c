/* @k10d FUN_104aa1b0 @ 0x104aa1b0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 207_settings_registry (address-natural: after FUN_104aa1aa 0x104aa1aa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t top_lcd_ctrl_get_pkt_x_flags(int param_1)

{
  uint32_t uVar1;
  
  if ((*(int *)(param_1 + 0x40) < 1) || (*(int *)(param_1 + 0x44) < 1)) {
    if (*(int *)(param_1 + 0x40) < 1) {
      uVar1 = 2;
      if (*(int *)(param_1 + 0x44) < 1) {
        uVar1 = 0;
      }
    }
    else {
      uVar1 = 1;
    }
  }
  else {
    uVar1 = 3;
  }
  return uVar1;
}
