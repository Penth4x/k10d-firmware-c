/* @k10d FUN_1045c290 @ 0x1045c290
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 20 bytes)
 * unit: 129_settings_pair_manager (address-natural: after compute_and_store_two_offsets 0x1045c1f2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045c290(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 8;
  do {
    iVar1 = iVar1 + -4;
    *(uint32_t *)(iVar1 + param_1) = *(uint32_t *)(iVar1 + param_2);
  } while (iVar1 != 0);
  return;
}
