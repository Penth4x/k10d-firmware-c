/* @k10d FUN_1049f748 @ 0x1049f748
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 205_settings_manager (address-natural: after init_object_with_pointer_and_vcall_1049f70a 0x1049f70a)
 * purpose:
 *   Reached from the candidate only through 1 vtable slot; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_1049f748(int param_1)

{
  return **(int **)(param_1 + 0x20) + 0xc;
}
