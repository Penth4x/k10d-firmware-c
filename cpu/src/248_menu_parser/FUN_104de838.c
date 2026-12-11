/* @k10d FUN_104de838 @ 0x104de838
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 36 bytes)
 * unit: 248_menu_parser (address-natural: after process_two_stage_operation_104de78e 0x104de78e)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_104de838(int *param_1,uint param_2,uint8_t param_3)

{
  uint uVar1;
  
  uVar1 = 0;
  if (param_1[3] != 0) {
    do {
      if (*(byte *)(*param_1 + uVar1) == param_2) {
        *(uint8_t *)(*param_1 + uVar1) = param_3;
      }
      uVar1 = uVar1 + 1;
    } while (uVar1 < (uint)param_1[3]);
  }
  return;
}
