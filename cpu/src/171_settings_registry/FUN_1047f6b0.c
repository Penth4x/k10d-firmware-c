/* @k10d FUN_1047f6b0 @ 0x1047f6b0
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 16 bytes)
 * unit: 171_settings_registry (address-natural: after set_byte_at_offset_0x15 0x1047f688)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1047f6b0(int *param_1,uint32_t param_2)

{
  *(char *)(*param_1 + 0x1a) = (char)param_2;
  *(char *)(*param_1 + 0x1b) = (char)((uint)param_2 >> 8);
  return;
}
