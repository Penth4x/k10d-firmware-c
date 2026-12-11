/* @k10d FUN_1050b0de @ 0x1050b0de
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 269_display_channel_manager (address-natural: after set_object_flag_and_reset 0x1050b07e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1050b0de(int param_1)

{
  if (*(int *)(param_1 + 0x18) == 0) {
    *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x20);
  }
  else {
    *(int *)(param_1 + 0x18) = (*(int *)(param_1 + 0x20) + *(int *)(param_1 + 0x18)) / 2;
  }
  return *(uint32_t *)(param_1 + 0x18);
}
