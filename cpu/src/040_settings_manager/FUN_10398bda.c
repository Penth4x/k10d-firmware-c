/* @k10d FUN_10398bda @ 0x10398bda
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 040_settings_manager (address-natural: after read_offset_0x28_field 0x10398bd4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10398bda(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x2c) = param_2;
  return;
}
