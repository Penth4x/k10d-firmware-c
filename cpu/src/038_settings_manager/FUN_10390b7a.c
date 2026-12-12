/* @k10d FUN_10390b7a @ 0x10390b7a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 038_settings_manager (address-natural: after set_flag_and_invoke_virtual 0x10390b40)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10390b7a(int param_1)

{
  *(uint8_t *)(param_1 + 0x5e) = 1;
  return;
}
