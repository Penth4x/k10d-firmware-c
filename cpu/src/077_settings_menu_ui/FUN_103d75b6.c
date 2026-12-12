/* @k10d FUN_103d75b6 @ 0x103d75b6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 077_settings_menu_ui (address-natural: after write_setting_from_ram_byte 0x103d7534)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103d75b6(int param_1,uint8_t param_2)

{
  *(uint8_t *)(param_1 + 0x21) = param_2;
  return;
}
