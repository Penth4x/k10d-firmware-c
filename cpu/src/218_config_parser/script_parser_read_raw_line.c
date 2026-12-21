/* @k10d FUN_104b69b4 @ 0x104b69b4
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 122 bytes)
 * unit: 218_config_parser (address-natural: after store_value_at_offset_0x74 0x104b69aa)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void script_parser_read_raw_line(int param_1,uint param_2,uint8_t *param_3)

{
  uint uVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar3 = 0;
  if (param_2 < *(uint *)(param_1 + 0xc)) {
    iVar4 = 0;
    iVar5 = *(int *)(param_1 + 8);
    uVar1 = param_2;
    uVar2 = param_2;
    do {
      uVar2 = uVar2 + 1;
      param_3[iVar4] = *(uint8_t *)(iVar5 + uVar1);
      iVar5 = *(int *)(param_1 + 8);
      if ((*(char *)(iVar5 + uVar1) == '\r') && (*(char *)(iVar5 + uVar2) == '\n')) {
        param_3[iVar4] = 0;
        *(uint *)(param_1 + 0x10) = param_2;
        iVar3 = param_2 + 2 + iVar4;
        break;
      }
      if (*(char *)(iVar5 + uVar1) == '\0') {
        *(uint *)(param_1 + 0x10) = param_2;
        iVar3 = *(int *)(param_1 + 0xc);
        break;
      }
      iVar4 = iVar4 + 1;
      uVar1 = uVar1 + 1;
    } while (iVar4 < 0x50);
    if (iVar3 == 0) {
      iVar3 = *(int *)(param_1 + 0xc);
    }
  }
  else {
    *param_3 = 0;
    iVar3 = *(int *)(param_1 + 0xc);
  }
  *(int *)(param_1 + 0x14) = iVar3;
  return;
}
