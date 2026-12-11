/* @k10d FUN_104e4bc4 @ 0x104e4bc4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 252_factory_diagnostic_screen (address-natural: after iterate_object_array_virtual 0x104e4ac4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104e4bc4(int param_1)

{
  return *(uint32_t *)(param_1 + 0x18);
}
