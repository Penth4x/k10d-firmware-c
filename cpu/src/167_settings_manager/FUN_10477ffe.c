/* @k10d FUN_10477ffe @ 0x10477ffe
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 30 bytes)
 * unit: 167_settings_manager (address-natural: after accumulate_until_pointer_matches 0x10477fb8)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10477ffe(uint32_t param_1,short *param_2)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if ((*param_2 == 999) && (param_2[1] == 9999)) {
    uVar1 = 1;
  }
  return uVar1;
}
