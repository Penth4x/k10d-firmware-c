/* @k10d FUN_104d6444 @ 0x104d6444
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 245_param_table_access (address-natural: after read_field_at_offset_0x794 0x104d6436)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d6444(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x798) = param_2;
  return;
}
