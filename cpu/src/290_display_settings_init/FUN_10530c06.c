/* @k10d FUN_10530c06 @ 0x10530c06
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 580 bytes)
 * unit: 290_display_settings_init (address-natural: after return_constant_0x5468 0x10530c00)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
void FUN_10530c06(uint32_t param_1,ushort *param_2,ushort *param_3)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  int iVar11;
  int iVar12;
  
  *param_2 = *param_3;
  uVar9 = 0;
  param_2[1] = param_3[1];
  iVar3 = *(int *)(param_3 + 2);
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar1 = uVar9 * 2 * uVar10;
          *(uint16_t *)((int)param_2 + uVar8 * 2 + iVar1 + 4) =
               *(uint16_t *)(uVar8 * 2 + iVar1 + iVar3);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  iVar3 = (uint)param_3[1] * (uint)*param_3;
  iVar4 = *(int *)(param_3 + 4);
  iVar1 = iVar3 * 2 + 4;
  uVar9 = 0;
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar5 = uVar9 * 2 * uVar10;
          *(uint16_t *)((int)param_2 + uVar8 * 2 + iVar5 + iVar1) =
               *(uint16_t *)(uVar8 * 2 + iVar5 + iVar4);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  iVar4 = (uint)param_3[1] * (uint)*param_3;
  iVar5 = *(int *)(param_3 + 6);
  iVar1 = iVar4 * 2 + iVar1;
  uVar9 = 0;
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar6 = uVar9 * 2 * uVar10;
          *(uint16_t *)((int)param_2 + uVar8 * 2 + iVar6 + iVar1) =
               *(uint16_t *)(uVar8 * 2 + iVar6 + iVar5);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  iVar5 = (uint)param_3[1] * (uint)*param_3;
  iVar6 = *(int *)(param_3 + 8);
  iVar1 = iVar5 * 2 + iVar1;
  uVar9 = 0;
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar7 = uVar9 * 2 * uVar10;
          *(uint16_t *)((int)param_2 + uVar8 * 2 + iVar7 + iVar1) =
               *(uint16_t *)(uVar8 * 2 + iVar7 + iVar6);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  iVar6 = (uint)param_3[1] * (uint)*param_3;
  iVar7 = *(int *)(param_3 + 10);
  iVar1 = iVar6 * 2 + iVar1;
  uVar9 = 0;
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar11 = uVar9 * 2 * uVar10;
          *(uint16_t *)((int)param_2 + uVar8 * 2 + iVar11 + iVar1) =
               *(uint16_t *)(uVar8 * 2 + iVar11 + iVar7);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  iVar7 = (uint)param_3[1] * (uint)*param_3;
  iVar1 = iVar7 * 2 + iVar1;
  iVar11 = *(int *)(param_3 + 0xc);
  uVar9 = 0;
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar12 = uVar9 * 4 * uVar10;
          *(uint32_t *)((int)param_2 + uVar8 * 4 + iVar12 + iVar1) =
               *(uint32_t *)(uVar8 * 4 + iVar12 + iVar11);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  iVar11 = (uint)param_3[1] * (uint)*param_3;
  iVar12 = *(int *)(param_3 + 0xe);
  uVar9 = 0;
  if (param_3[1] != 0) {
    do {
      uVar10 = (uint)*param_3;
      uVar8 = 0;
      if (uVar10 != 0) {
        do {
          iVar2 = uVar9 * 4 * uVar10;
          *(uint32_t *)((int)param_2 + uVar8 * 4 + iVar2 + iVar11 * 4 + iVar1) =
               *(uint32_t *)(uVar8 * 4 + iVar2 + iVar12);
          uVar10 = (uint)*param_3;
          uVar8 = uVar8 + 1 & 0xffff;
        } while (uVar8 < uVar10);
      }
      uVar9 = uVar9 + 1 & 0xffff;
    } while (uVar9 < param_3[1]);
  }
  *(uint32_t *)
   (param_2 +
   iVar3 + iVar4 + iVar5 + iVar6 + iVar7 + iVar11 * 2 + (uint)param_3[1] * (uint)*param_3 * 2 + 2) =
       *(uint32_t *)(param_3 + 0x10);
  return;
}
