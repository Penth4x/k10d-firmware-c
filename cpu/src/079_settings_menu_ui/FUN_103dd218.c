/* @k10d FUN_103dd218 @ 0x103dd218
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 079_settings_menu_ui (address-natural: after dispatch_setup_event 0x103dc8fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103dd218(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x3e;
  return 0x3e;
}
