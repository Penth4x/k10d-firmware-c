/* @k10d FUN_1052d626 @ 0x1052d626
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 8 bytes)
 * unit: 288_settings_manager (address-natural: after call_single_helper_with_two_args_1052d60c 0x1052d60c)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1052d626(int param_1)

{
  return *(uint32_t *)(param_1 + 500);
}
