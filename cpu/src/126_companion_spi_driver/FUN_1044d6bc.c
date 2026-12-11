/* @k10d FUN_1044d6bc @ 0x1044d6bc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 70 bytes)
 * unit: 126_companion_spi_driver (address-natural: after set_bit14_in_dat_40128100 0x1044d670)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044d6bc(uint32_t param_1,int param_2)

{
  ushort uVar1;
  ushort uVar2;
  
  uVar2 = 0x20;
  if (param_2 == 0) {
    uVar2 = 0;
  }
  else if (param_2 == 2) {
    uVar2 = 0x10;
  }
  else if (param_2 == 4) {
    uVar2 = 0x20;
  }
  else if (param_2 == 7) {
    uVar2 = 0x30;
  }
  uVar1 = DAT_40128100;
  DAT_40128100 = uVar1 & 0xc000 | uVar2;
  return;
}
