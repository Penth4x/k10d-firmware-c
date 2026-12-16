/* @k10d FUN_100f06d6 @ 0x100f06d6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 32 bytes)
 * unit: 001_sram_param_manager (address-natural: after write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
bool FUN_100f06d6(uint32_t param_1)

{
  int iVar1;
  
  FUN_100f074e((uint16_t *)param_1);
  iVar1 = FUN_100f078c((ushort *)(param_1), (ushort)(0xffff));
  return iVar1 == 0;
}
