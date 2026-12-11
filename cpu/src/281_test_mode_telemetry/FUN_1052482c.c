/* @k10d FUN_1052482c @ 0x1052482c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 281_test_mode_telemetry (address-natural: after apply_setting_pair_to_target 0x10524786)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint8_t FUN_1052482c(int param_1)

{
  return *(uint8_t *)(param_1 + 4);
}
