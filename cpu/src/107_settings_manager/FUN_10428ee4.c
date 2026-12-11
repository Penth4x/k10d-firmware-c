/* @k10d FUN_10428ee4 @ 0x10428ee4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 86 bytes)
 * unit: 107_settings_manager (address-natural: after copy_channel_bytes_from_struct 0x10428dcc)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_10428ee4(int param_1,int param_2,int param_3)

{
  uint8_t uVar1;
  
  if (param_3 == 0) {
    uVar1 = *(uint8_t *)(param_1 + 0x98 + param_2);
  }
  else {
    if (param_3 == 1) {
      if ((0x127 < param_2) && (param_2 < 0x1a8)) {
        return *(uint8_t *)(param_1 + param_2 + 0x118);
      }
    }
    else if (((param_3 == 2) && (0x127 < param_2)) && (param_2 < 0x1a8)) {
      return *(uint8_t *)(param_1 + param_2 + 0x198);
    }
    uVar1 = 0;
  }
  return uVar1;
}
