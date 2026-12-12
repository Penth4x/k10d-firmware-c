/* @k10d FUN_100f065e @ 0x100f065e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 84 bytes)
 * unit: 001_sram_param_manager (address-natural: after write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_100f065e(int param_1,uint32_t param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = _DAT_800042c0/*SDRAM*/ + ((param_1 + -0x10000000/*ROM*/) - (param_1 + -0x10000000/*ROM*/ >> 0x1f) & 0xfffffffeU);
  iVar1 = FUN_100f06b2((int)(param_1), (int)(iVar2), (uint)(param_2));
  if (((iVar1 == 3) && (iVar1 = FUN_100f06d6((uint32_t)(param_1)), iVar1 == 0)) &&
     (iVar1 = FUN_100f06f6((int)(param_1), (int)(iVar2), (uint)(param_2)), iVar1 == 0)) {
    iVar1 = FUN_100f06b2((int)(param_1), (int)(iVar2), (uint)(param_2));
  }
  return iVar1;
}
