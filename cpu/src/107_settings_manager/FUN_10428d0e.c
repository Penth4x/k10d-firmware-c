/* @k10d FUN_10428d0e @ 0x10428d0e
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 70 bytes)
 * unit: 107_settings_manager (address-natural: after read_byte_from_offset 0x10428d04)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10428d0e(int param_1,int param_2,int param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  if (0 < param_3) {
    param_3 = param_3 + -3;
    if (2 < param_3) {
      do {
        iVar3 = param_1 + 0x98;
        *(uint8_t *)(iVar1 + param_2) = *(uint8_t *)(iVar1 + iVar3);
        iVar2 = iVar1 + 2;
        *(uint8_t *)(iVar1 + 1 + param_2) = *(uint8_t *)(iVar1 + 1 + iVar3);
        iVar1 = iVar1 + 3;
        param_3 = param_3 + -3;
        *(uint8_t *)(iVar2 + param_2) = *(uint8_t *)(iVar2 + iVar3);
      } while (-1 < param_3);
    }
    for (param_3 = param_3 + 2; -1 < param_3; param_3 = param_3 + -1) {
      *(uint8_t *)(iVar1 + param_2) = *(uint8_t *)(iVar1 + param_1 + 0x98);
      iVar1 = iVar1 + 1;
    }
  }
  return;
}
