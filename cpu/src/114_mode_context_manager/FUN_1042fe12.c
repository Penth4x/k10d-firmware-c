/* @k10d FUN_1042fe12 @ 0x1042fe12
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 114_mode_context_manager (address-natural: after read_field_at_offset_0x6c 0x1042fdfa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1042fe12(int param_1)

{
  return *(uint32_t *)(param_1 + 0xa4);
}
