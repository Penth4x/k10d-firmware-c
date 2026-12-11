/* @k10d FUN_1036ff30 @ 0x1036ff30
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 42 bytes)
 * unit: 027_sr_calibration_control (address-natural: after dispatch_state_change_event_1036fda4 0x1036fda4)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_1036ff30(int param_1)

{
  uint32_t uVar1;
  int iVar2;
  
  iVar2 = *(int *)(param_1 + 0xb0);
  uVar1 = 0;
  if (iVar2 == 0) {
    uVar1 = 0;
  }
  else if (iVar2 == 1) {
    uVar1 = 1;
  }
  else if (iVar2 == 2) {
    uVar1 = 2;
  }
  else if (iVar2 == 3) {
    uVar1 = 3;
  }
  return uVar1;
}
