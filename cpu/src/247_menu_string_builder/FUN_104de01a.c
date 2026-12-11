/* @k10d FUN_104de01a @ 0x104de01a
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 18 bytes)
 * unit: 247_menu_string_builder (address-natural: after reset_vtable_and_free_if_flagged_104ddfe6 0x104ddfe6)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104de01a(uint32_t *param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4)

{
  *param_1 = param_2;
  param_1[1] = param_3;
  param_1[2] = 0;
  param_1[3] = param_4;
  return;
}
