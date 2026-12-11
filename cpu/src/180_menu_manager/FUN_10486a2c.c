/* @k10d FUN_10486a2c @ 0x10486a2c
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 106 bytes)
 * unit: 180_menu_manager (address-natural: after set_two_fields_to_four 0x10486a20)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10486a2c(uint32_t param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar1 = 0;
  if (0 < param_4) {
    param_4 = param_4 + -3;
    if (2 < param_4) {
      do {
        *(byte *)(iVar1 + param_3) = *(byte *)(iVar1 + param_2) ^ 0xff;
        iVar2 = iVar1 + 1;
        *(byte *)(iVar1 + param_3) = *(byte *)(iVar1 + param_3) ^ 0xd6;
        iVar3 = iVar1 + 2;
        *(byte *)(iVar2 + param_3) = *(byte *)(iVar2 + param_2) ^ 0xff;
        *(byte *)(iVar2 + param_3) = *(byte *)(iVar2 + param_3) ^ 0xd6;
        iVar1 = iVar1 + 3;
        *(byte *)(iVar3 + param_3) = *(byte *)(iVar3 + param_2) ^ 0xff;
        param_4 = param_4 + -3;
        *(byte *)(iVar3 + param_3) = *(byte *)(iVar3 + param_3) ^ 0xd6;
      } while (-1 < param_4);
    }
    for (param_4 = param_4 + 2; -1 < param_4; param_4 = param_4 + -1) {
      *(byte *)(iVar1 + param_3) = *(byte *)(iVar1 + param_2) ^ 0xff;
      *(byte *)(iVar1 + param_3) = *(byte *)(iVar1 + param_3) ^ 0xd6;
      iVar1 = iVar1 + 1;
    }
  }
  return;
}
