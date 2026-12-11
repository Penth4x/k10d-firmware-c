/* @k10d FUN_104e4bb6 @ 0x104e4bb6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 14 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after iterate_object_array_virtual 0x104e4ac4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_104e4bb6(int param_1)

{
  return *(int *)(param_1 + 4) - *(int *)(param_1 + 0x18);
}
