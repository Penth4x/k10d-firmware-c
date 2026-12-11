/* @k10d FUN_10454246 @ 0x10454246
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 66 bytes)
 * unit: 127_rtos_kernel_services (address-natural: after FUN_104541e2 0x104541e2)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10454246(uint32_t param_1,int param_2)

{
  int iVar1;
  int iVar2;
  
  iVar2 = 0x3ff;
  iVar1 = 0;
  do {
    *(uint16_t *)(&DAT_4000e000 + iVar1) = *(uint16_t *)(iVar1 + param_2);
    *(uint16_t *)(&DAT_4000e002 + iVar1) = *(uint16_t *)(iVar1 + 2 + param_2);
    *(uint16_t *)(&DAT_4000e004 + iVar1) = *(uint16_t *)(iVar1 + 4 + param_2);
    *(uint16_t *)(&DAT_4000e006 + iVar1) = *(uint16_t *)(iVar1 + 6 + param_2);
    iVar2 = iVar2 + -1;
    iVar1 = iVar1 + 8;
  } while (-1 < iVar2);
  return;
}
