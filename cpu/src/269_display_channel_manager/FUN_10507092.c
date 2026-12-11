/* @k10d FUN_10507092 @ 0x10507092
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 269_display_channel_manager (address-natural: after copy_structured_record_10507034 0x10507034)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10507092(int param_1,uint32_t param_2)

{
  *(uint8_t *)(param_1 + 8) = 1;
  *(uint32_t *)(param_1 + 0xc) = param_2;
  return;
}
