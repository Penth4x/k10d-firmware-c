/* @k10d FUN_103d6242 @ 0x103d6242
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 077_settings_menu_ui (address-natural: after FUN_103d623c 0x103d623c)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d6242(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x35;
  return 0x35;
}
