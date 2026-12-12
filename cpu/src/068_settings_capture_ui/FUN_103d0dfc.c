/* @k10d FUN_103d0dfc @ 0x103d0dfc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 068_settings_capture_ui (address-natural: after call_single_helper_103d0dda 0x103d0dda)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_103d0dfc(int param_1)

{
  *(uint8_t *)(param_1 + 0x21) = 0x33;
  return 0x33;
}
