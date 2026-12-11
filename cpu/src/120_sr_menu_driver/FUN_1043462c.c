/* @k10d FUN_1043462c @ 0x1043462c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 22 bytes)
 * unit: 120_sr_menu_driver (address-natural: after process_mode_setting_updates 0x10434410)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1043462c(int param_1)

{
  *(uint8_t *)(param_1 + 0x51) = 0;
  *(uint8_t *)(param_1 + 0x55) = 0;
  *(uint8_t *)(param_1 + 0x56) = 0;
  *(uint8_t *)(param_1 + 0x5a) = 0;
  return;
}
