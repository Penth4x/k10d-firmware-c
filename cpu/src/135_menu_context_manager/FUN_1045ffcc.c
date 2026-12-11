/* @k10d FUN_1045ffcc @ 0x1045ffcc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 4 bytes)
 * unit: 135_menu_context_manager (address-natural: after check_field_bit_or_string 0x1045ff56)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1045ffcc(int param_1,int param_2)

{
  int iVar1;
  
  iVar1 = 0x17;
  do {
    iVar1 = iVar1 + -1;
    *(uint8_t *)(iVar1 + param_1 + 4) = *(uint8_t *)(iVar1 + param_2);
  } while (iVar1 != 0);
  return;
}
