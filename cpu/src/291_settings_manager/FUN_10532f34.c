/* @k10d FUN_10532f34 @ 0x10532f34
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 94 bytes)
 * unit: 291_settings_manager (address-natural: after map_index_to_offset_10532eae 0x10532eae)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10532f34(uint32_t param_1,uint param_2)

{
  uint uVar1;
  uint32_t uVar2;
  
  uVar1 = (int)param_2 >> 8 & 0xff;
  param_2 = param_2 & 0xff;
  uVar2 = 0;
  if (uVar1 == 1) {
    if (param_2 == 1) {
      uVar2 = 5;
    }
    else if (param_2 == 2) {
      uVar2 = 4;
    }
    else if (param_2 == 3) {
      uVar2 = 3;
    }
  }
  else if (uVar1 == 2) {
    if (param_2 == 1) {
      uVar2 = 2;
    }
    else if (param_2 == 2) {
      uVar2 = 1;
    }
    else if (param_2 == 3) {
      uVar2 = 0;
    }
  }
  else if (param_2 == 1) {
    uVar2 = 0;
  }
  else if (param_2 == 2) {
    uVar2 = 1;
  }
  else if (param_2 == 3) {
    uVar2 = 2;
  }
  return uVar2;
}
