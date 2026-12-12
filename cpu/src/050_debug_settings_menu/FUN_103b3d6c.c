/* @k10d FUN_103b3d6c @ 0x103b3d6c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 050_debug_settings_menu (address-natural: after initialize_object_with_virtual_call_103b3c76 0x103b3c76)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_103b3d6c(int param_1)

{
  return *(char *)(param_1 + 0x66) == '\0';
}
