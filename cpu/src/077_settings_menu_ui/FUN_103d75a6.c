/* @k10d FUN_103d75a6 @ 0x103d75a6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 077_settings_menu_ui (address-natural: after write_setting_from_ram_byte 0x103d7534)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d75a6(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x30;
  return 0x30;
}
