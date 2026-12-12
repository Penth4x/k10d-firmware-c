/* @k10d FUN_1037a608 @ 0x1037a608
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 035_menu_item_manager (address-natural: after register_menu_item_and_set_flag_1037a5a8 0x1037a5a8)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1037a608(int param_1,uint16_t param_2,uint16_t param_3)

{
  *(uint16_t *)(param_1 + 0x3e) = param_2;
  *(uint16_t *)(param_1 + 0x40) = param_3;
  return;
}
