/* @k10d FUN_10427ef6 @ 0x10427ef6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 52 bytes)
 * unit: 107_settings_manager (address-natural: after allocate_free_slot_in_table_10427ec6 0x10427ec6)
 * purpose:
 *   Reached from the candidate only through 9 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10427ef6(int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0;
  iVar1 = 0;
  do {
    if (*(int *)(param_1 + 4 + iVar1) == param_2) {
      *(uint32_t *)(iVar2 * 4 + param_1 + 4) = 0;
      *(uint32_t *)(iVar2 * 4 + param_1 + 0x84) = 0;
      return 1;
    }
    iVar1 = iVar1 + 4;
    iVar2 = iVar2 + 1;
  } while (iVar1 < 0x80);
  return 0;
}
