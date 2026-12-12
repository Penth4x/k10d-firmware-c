/* @k10d FUN_1045f956 @ 0x1045f956
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 133_settings_manager (address-natural: after read_two_byte_value_at_offset_1045f92e 0x1045f92e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1045f956(int param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_2 * 8 + 0x105a6144/*ROM*/);
  uVar1 = 0;
  if ((*(char *)(param_1 + 4 + iVar2 + 1) != '\0') || (*(char *)(param_1 + 4 + iVar2) != '\0')) {
    uVar1 = 1;
  }
  return uVar1;
}
