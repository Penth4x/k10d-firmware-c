/* @k10d FUN_103ef9e6 @ 0x103ef9e6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 085_sr_settings_menu (address-natural: after build_mode_specific_menu 0x103ee8da)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103ef9e6(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x3a;
  return 0x3a;
}
