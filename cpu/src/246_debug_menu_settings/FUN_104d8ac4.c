/* @k10d FUN_104d8ac4 @ 0x104d8ac4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 6 bytes)
 * unit: 246_debug_menu_settings (address-natural: after initialize_struct_with_subobjects 0x104d8a56)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d8ac4(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0xcc) = param_2;
  return;
}
