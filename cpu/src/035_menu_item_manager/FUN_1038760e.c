/* @k10d FUN_1038760e @ 0x1038760e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 035_menu_item_manager (address-natural: after dispatch_virtual_slot_two_103875ae 0x103875ae)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1038760e(int param_1,int param_2,uint16_t param_3,uint16_t param_4)

{
  *(uint16_t *)(param_2 * 2 + param_1 + 0x34) = param_3;
  *(uint16_t *)(param_2 * 2 + param_1 + 0x46) = param_4;
  return;
}
