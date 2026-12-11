/* @k10d FUN_104d7ce8 @ 0x104d7ce8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 10 bytes)
 * unit: 246_debug_menu_settings (address-natural: after advance_index_and_call_handler 0x104d7ca4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104d7ce8(int param_1)

{
  *(uint32_t *)(param_1 + 0x148) = 0;
  return;
}
