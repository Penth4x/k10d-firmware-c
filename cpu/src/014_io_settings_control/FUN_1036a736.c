/* @k10d FUN_1036a736 @ 0x1036a736
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 64 bytes)
 * unit: 014_io_settings_control (address-natural: after store_mode_flag_at_offset_0x2ac 0x1036a702)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1036a736(int param_1)

{
  *(uint8_t *)(param_1 + 0x2b1) = 0;
  *(uint8_t *)(param_1 + 0x2b2) = 0;
  *(uint8_t *)(param_1 + 0x2b3) = 0;
  *(uint8_t *)(param_1 + 0x2b4) = 0;
  *(uint8_t *)(param_1 + 0x2bd) = 0;
  *(uint8_t *)(param_1 + 0x2be) = 0;
  *(uint8_t *)(param_1 + 0x2b9) = 1;
  *(uint8_t *)(param_1 + 0x2ba) = 1;
  *(uint8_t *)(param_1 + 699) = 1;
  *(uint8_t *)(param_1 + 700) = 1;
  *(uint8_t *)(param_1 + 0x2bf) = 1;
  *(uint8_t *)(param_1 + 0x2c0) = 1;
  *(uint8_t *)(param_1 + 0x2c1) = 0;
  *(uint8_t *)(param_1 + 0x2c2) = 0;
  return;
}
