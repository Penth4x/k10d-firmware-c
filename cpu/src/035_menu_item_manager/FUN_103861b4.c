/* @k10d FUN_103861b4 @ 0x103861b4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 035_menu_item_manager (address-natural: after invoke_virtual_slot_one_10386142 0x10386142)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103861b4(int param_1,uint16_t param_2,uint16_t param_3)

{
  *(uint16_t *)(param_1 + 0x48) = param_2;
  *(uint16_t *)(param_1 + 0x4a) = param_3;
  return;
}
