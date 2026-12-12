/* @k10d FUN_100f06f6 @ 0x100f06f6
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 76 bytes)
 * unit: 001_sram_param_manager (address-natural: after write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_100f06f6(int param_1,int param_2,uint param_3)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  uVar3 = 0;
  if (param_3 != 0) {
    iVar2 = 0;
    do {
      FUN_100f0770((uint16_t *)(param_1 + iVar2), (uint16_t)(*(uint16_t *)(param_2 + iVar2)));
      iVar1 = FUN_100f078c((ushort *)(param_1 + iVar2), (ushort)(*(uint16_t *)(param_2 + iVar2)));
      if (iVar1 == 0) {
        return 2;
      }
      uVar3 = uVar3 + 1;
      iVar2 = iVar2 + 2;
    } while (uVar3 < param_3);
  }
  return 0;
}
