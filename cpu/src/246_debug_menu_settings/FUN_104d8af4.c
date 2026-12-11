/* @k10d FUN_104d8af4 @ 0x104d8af4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 246_debug_menu_settings (address-natural: after add_offset_to_pointer_104d8ad0 0x104d8ad0)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d8af4(int param_1,uint32_t param_2)

{
  *(uint32_t *)(param_1 + 0x8bc) = param_2;
  return;
}
