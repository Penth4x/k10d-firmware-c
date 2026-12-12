/* @k10d FUN_10369250 @ 0x10369250
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 013_ae_bracketing_control (address-natural: after set_mode_flags_by_event 0x10369156)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10369250(int param_1)

{
  *(uint8_t *)(param_1 + 0x2c2) = 1;
  return;
}
