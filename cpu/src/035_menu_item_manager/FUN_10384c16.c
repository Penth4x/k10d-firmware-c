/* @k10d FUN_10384c16 @ 0x10384c16
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 035_menu_item_manager (address-natural: after invoke_virtual_slot_two_with_one 0x10384bb6)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10384c16(int param_1,int param_2,uint16_t param_3,uint16_t param_4)

{
  *(uint16_t *)(param_2 * 2 + param_1 + 0x34) = param_3;
  *(uint16_t *)(param_2 * 2 + param_1 + 0x54) = param_4;
  return;
}
