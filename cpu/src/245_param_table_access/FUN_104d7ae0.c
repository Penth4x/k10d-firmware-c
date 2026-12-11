/* @k10d FUN_104d7ae0 @ 0x104d7ae0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 245_param_table_access (address-natural: after zero_struct_fields_104d7aa6 0x104d7aa6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d7ae0(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x114) = param_2;
  return;
}
