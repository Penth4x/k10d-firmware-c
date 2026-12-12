/* @k10d FUN_1037a628 @ 0x1037a628
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 035_menu_item_manager (address-natural: after store_value_and_call_two_helpers 0x1037a612)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1037a628(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x30) = param_2;
  return;
}
