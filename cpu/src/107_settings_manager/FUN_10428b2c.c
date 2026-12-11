/* @k10d FUN_10428b2c @ 0x10428b2c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 84 bytes)
 * unit: 107_settings_manager (address-natural: after copy_bytes_to_struct_offset_10428a0e 0x10428a0e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10428b2c(int param_1,int param_2,uint8_t param_3,int param_4)

{
  if (param_4 == 0) {
    *(uint8_t *)(param_1 + 0x98 + param_2) = param_3;
  }
  else if (param_4 == 1) {
    if ((0x127 < param_2) && (param_2 < 0x1a8)) {
      *(uint8_t *)(param_1 + param_2 + 0x118) = param_3;
    }
  }
  else if (((param_4 == 2) && (0x127 < param_2)) && (param_2 < 0x1a8)) {
    *(uint8_t *)(param_1 + param_2 + 0x198) = param_3;
  }
  return;
}
