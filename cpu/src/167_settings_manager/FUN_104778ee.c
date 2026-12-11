/* @k10d FUN_104778ee @ 0x104778ee
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 98 bytes)
 * unit: 167_settings_manager (address-natural: after format_integer_as_four_digits_10477702 0x10477702)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
uint32_t FUN_104778ee(int param_1,int param_2,int param_3)

{
  uint32_t uVar1;
  int iVar2;
  int iVar3;
  
  uVar1 = 0;
  if (param_3 < 4) {
    iVar2 = 0;
    if (0 < param_3) {
      param_3 = param_3 + -3;
      iVar3 = 0x1a;
      if (2 < param_3) {
        do {
          *(uint8_t *)(param_1 + iVar3) = *(uint8_t *)(param_2 + iVar2);
          *(uint8_t *)(param_1 + iVar3 + 1) = *(uint8_t *)(param_2 + iVar2 + 1);
          *(uint8_t *)(param_1 + iVar3 + 2) = *(uint8_t *)(param_2 + iVar2 + 2);
          iVar2 = iVar2 + 3;
          param_3 = param_3 + -3;
          iVar3 = iVar3 + 3;
        } while (-1 < param_3);
      }
      for (param_3 = param_3 + 2; -1 < param_3; param_3 = param_3 + -1) {
        *(uint8_t *)(param_1 + iVar3) = *(uint8_t *)(param_2 + iVar2);
        iVar2 = iVar2 + 1;
        iVar3 = iVar3 + 1;
      }
    }
    *(uint8_t *)(param_1 + iVar2 + 0x1a) = 0;
    uVar1 = 1;
  }
  return uVar1;
}
