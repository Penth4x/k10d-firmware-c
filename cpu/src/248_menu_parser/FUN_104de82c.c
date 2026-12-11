/* @k10d FUN_104de82c @ 0x104de82c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 12 bytes)
 * unit: 248_menu_parser (address-natural: after process_two_stage_operation_104de78e 0x104de78e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104de82c(int *param_1)

{
  *(uint8_t *)(*param_1 + param_1[1]) = 0;
  return;
}
