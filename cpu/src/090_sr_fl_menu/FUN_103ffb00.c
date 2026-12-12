/* @k10d FUN_103ffb00 @ 0x103ffb00
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 090_sr_fl_menu (address-natural: after set_field_and_register_menu_items_103ffa9e 0x103ffa9e)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103ffb00(int param_1)

{
  *(uint8_t *)(param_1 + 0x22) = 0x2e;
  return 0x2e;
}
