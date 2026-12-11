/* @k10d FUN_104e32b0 @ 0x104e32b0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 38 bytes)
 * unit: 251_buffer_state_manager (address-natural: after lookup_table_entry_by_index_104e31de 0x104e31de)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e32b0(int param_1,uint param_2,int param_3)

{
  uint32_t uVar1;
  
  if ((((int)param_2 < 0x4001) || (0x400e < (int)param_2)) || (param_3 == 0)) {
    uVar1 = 0;
  }
  else {
    *(int *)(param_1 + (param_2 & 0xf) * 4) = param_3;
    uVar1 = 1;
  }
  return uVar1;
}
