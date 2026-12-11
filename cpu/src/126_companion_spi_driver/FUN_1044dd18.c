/* @k10d FUN_1044dd18 @ 0x1044dd18
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 64 bytes)
 * unit: 126_companion_spi_driver (address-natural: after store_masked_value_to_dat_1044da58 0x1044da58)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_1044dd18(uint32_t param_1,int param_2,int param_3,ushort param_4)

{
  ushort uVar1;
  
  uVar1 = DAT_40128334;
  uVar1 = uVar1 & 0xfc00;
  if (param_2 != 0) {
    uVar1 = uVar1 | 0x100;
  }
  if (param_3 != 0) {
    uVar1 = uVar1 | 0x80;
  }
  DAT_40128334 = param_4 & 0xf | uVar1;
  return;
}
