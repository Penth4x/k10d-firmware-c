/* @k10d FUN_1047bc36 @ 0x1047bc36
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 34 bytes)
 * unit: 167_settings_manager (address-natural: after clear_flag_if_check_passes 0x1047bc12)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1047bc36(int param_1)

{
  int iVar1;
  int iVar2;
  
  iVar1 = **(int **)(*(int *)(param_1 + 0x70) + 0xc);
  iVar2 = 6;
  do {
    iVar2 = iVar2 + -1;
    *(uint8_t *)(iVar2 + iVar1) = *(uint8_t *)(iVar2 + param_1 + 0x48);
  } while (iVar2 != 0);
  *(uint32_t *)(param_1 + 0x34) = 0;
  return;
}
