/* @k10d FUN_10534358 @ 0x10534358
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 44 bytes)
 * unit: 292_sr_actuator_control (address-natural: after write_field_by_id 0x10534330)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_10534358(uint32_t *param_1,int param_2)

{
  uint32_t uVar1;
  int iVar2;
  
  if (param_2 == 0x2c) {
    uVar1 = *param_1;
  }
  else {
    if (param_2 == 0x1a) {
      iVar2 = 4;
    }
    else if (param_2 == 0x29) {
      iVar2 = 8;
    }
    else {
      if (param_2 != 0xb) {
        return 0;
      }
      iVar2 = 0xc;
    }
    uVar1 = *(uint32_t *)(iVar2 + (int)param_1);
  }
  return uVar1;
}
