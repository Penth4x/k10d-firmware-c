/* @k10d FUN_104752ec @ 0x104752ec
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 167_settings_manager (address-natural: after call_helper_with_offset_pointer_104752e2 0x104752e2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint FUN_104752ec(int param_1)

{
  return *(uint *)(param_1 + 0x24) & 0xffff;
}
