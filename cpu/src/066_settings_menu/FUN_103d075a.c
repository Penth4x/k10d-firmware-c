/* @k10d FUN_103d075a @ 0x103d075a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 066_settings_menu (address-natural: after store_param_and_flag_by_id 0x103d0706)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d075a(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x3b;
  return 0x3b;
}
