/* @k10d FUN_103ffb10 @ 0x103ffb10
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 090_sr_fl_menu (address-natural: after set_field_and_register_menu_items_103ffa9e 0x103ffa9e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103ffb10(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x22) = param_2;
  return;
}
