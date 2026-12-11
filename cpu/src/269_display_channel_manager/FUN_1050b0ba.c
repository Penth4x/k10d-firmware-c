/* @k10d FUN_1050b0ba @ 0x1050b0ba
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 269_display_channel_manager (address-natural: after set_object_flag_and_reset 0x1050b07e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1050b0ba(int param_1)

{
  if (*(int *)(param_1 + 0x14) == 0) {
    *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x1c);
  }
  else {
    *(int *)(param_1 + 0x14) = (*(int *)(param_1 + 0x1c) + *(int *)(param_1 + 0x14)) / 2;
  }
  return *(uint32_t *)(param_1 + 0x14);
}
