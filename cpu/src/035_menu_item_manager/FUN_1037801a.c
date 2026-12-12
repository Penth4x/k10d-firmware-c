/* @k10d FUN_1037801a @ 0x1037801a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 035_menu_item_manager (address-natural: after invoke_virtual_slot_one_10377fba 0x10377fba)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1037801a(int param_1,uint16_t param_2,uint16_t param_3)

{
  *(uint16_t *)(param_1 + 0x38) = param_2;
  *(uint16_t *)(param_1 + 0x3a) = param_3;
  return;
}
