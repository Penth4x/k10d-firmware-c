/* @k10d FUN_1051db2e @ 0x1051db2e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 228 bytes)
 * unit: 277_ae_settings_manager (address-natural: after initialize_settings_block 0x1051da0c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_1051db2e(int param_1,int param_2,int param_3)

{
  if (param_3 == 0) {
    if ((0x127 < param_2) && (param_2 < 0x1a8)) {
      return *(uint8_t *)(param_1 + param_2 + -0xd4);
    }
    if ((0x1a7 < param_2) && (param_2 < 0x228)) {
      return *(uint8_t *)(param_1 + param_2 + -0xd4);
    }
    if ((0x227 < param_2) && (param_2 < 0x2a8)) {
      return *(uint8_t *)(param_1 + param_2 + -0xd4);
    }
  }
  else if (param_3 == 1) {
    if ((0x127 < param_2) && (param_2 < 0x1a8)) {
      return *(uint8_t *)(param_1 + param_2 + -0x54);
    }
    if ((0x1a7 < param_2) && (param_2 < 0x228)) {
      return *(uint8_t *)(param_1 + param_2 + -0xd4);
    }
  }
  else if (param_3 == 2) {
    if ((0x127 < param_2) && (param_2 < 0x1a8)) {
      return *(uint8_t *)(param_1 + param_2 + 0x2c);
    }
    if ((0x227 < param_2) && (param_2 < 0x2a8)) {
      return *(uint8_t *)(param_1 + param_2 + -0xd4);
    }
  }
  return 0;
}
