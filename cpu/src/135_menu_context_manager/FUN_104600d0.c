/* @k10d FUN_104600d0 @ 0x104600d0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 135_menu_context_manager (address-natural: after read_masked_byte_at_offset_104600b4 0x104600b4)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104600d0(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x10;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 4) = *(uint8_t *)(iVar1 + param_2);
  } while (iVar1 != 0);
  return;
}
