/* @k10d FUN_103dd212 @ 0x103dd212
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 079_settings_menu_ui (address-natural: after dispatch_setup_event 0x103dc8fc)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_103dd212(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x1c) = param_2;
  return;
}
