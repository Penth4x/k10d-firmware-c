/* @k10d FUN_10387620 @ 0x10387620
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 035_menu_item_manager (address-natural: after dispatch_virtual_slot_two_103875ae 0x103875ae)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10387620(int param_1,uint16_t param_2,uint16_t param_3)

{
  *(uint16_t *)(param_1 + 0x62) = param_2;
  *(uint16_t *)(param_1 + 100) = param_3;
  return;
}
