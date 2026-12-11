/* @k10d FUN_104d5814 @ 0x104d5814
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 245_param_table_access (address-natural: after call_subroutine_with_field_9c 0x104d5808)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d5814(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0xa0) = param_2;
  return;
}
