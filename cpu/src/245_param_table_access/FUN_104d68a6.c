/* @k10d FUN_104d68a6 @ 0x104d68a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 245_param_table_access (address-natural: after write_field_at_offset_0x2370 0x104d6896)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104d68a6(int param_1)

{
  int iVar1;
  uint32_t uVar2;
  
  iVar1 = *(int *)(param_1 + 0x2370);
  if ((((iVar1 == 6) || (iVar1 == 7)) || (iVar1 == 8)) || (iVar1 == -1)) {
    uVar2 = 1;
  }
  else {
    uVar2 = 0;
  }
  return uVar2;
}
