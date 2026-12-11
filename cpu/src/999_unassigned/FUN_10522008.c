/* @k10d FUN_10522008 @ 0x10522008
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 999_unassigned (address-natural: after compute_offset_from_field 0x10521ff0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10522008(int param_1)

{
  return *(uint32_t *)(param_1 + 0x10);
}
