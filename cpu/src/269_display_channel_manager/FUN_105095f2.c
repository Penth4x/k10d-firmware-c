/* @k10d FUN_105095f2 @ 0x105095f2
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 96 bytes)
 * unit: 269_display_channel_manager (address-natural: after return_true_stub_105095ec 0x105095ec)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x10509650) overlaps instruction at (ram,0x1050964e)
    */

void FUN_105095f2(uint32_t param_1,int param_2,int param_3)

{
  bool bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  int *piVar5;
  int *piVar6;
  uint *puVar7;
  uint *puVar8;
  uint *puVar9;
  uint *puVar10;
  uint16_t *puVar11;
  uint16_t *puVar12;
  int iVar13;
  uint uVar14;
  uint16_t uVar15;
  uint16_t *puStack_ac;
  uint16_t *puStack_a8;
  uint16_t *puStack_a4;
  int *piStack_a0;
  int *piStack_9c;
  uint uStack_98;
  uint uStack_94;
  uint uStack_90;
  uint uStack_8c;
  int iStack_78;
  uint uStack_5c;
  int iStack_1c;
  int iStack_18;
  
  piVar6 = *(int **)(param_2 + 0x10);
  piVar5 = *(int **)(param_2 + 0x14);
  piStack_9c = *(int **)(param_2 + 0x18);
  piStack_a0 = *(int **)(param_2 + 0x1c);
  puStack_a4 = *(uint16_t **)(param_3 + 4);
  puStack_a8 = *(uint16_t **)(param_3 + 8);
  puStack_ac = *(uint16_t **)(param_3 + 0xc);
  puVar12 = *(uint16_t **)(param_3 + 0x10);
  puVar11 = *(uint16_t **)(param_3 + 0x14);
  puVar7 = *(uint **)(param_3 + 0x18);
  puVar9 = *(uint **)(param_3 + 0x1c);
  uVar2 = (uint)*(ushort *)(param_2 + 6);
  uVar3 = (uint)*(ushort *)(param_2 + 4);
  if (*(char *)(param_2 + 2) == '\0') {
    iStack_18 = 0;
    if (uVar2 != 0) {
      do {
        if (uVar3 != 0) {
          iVar13 = uVar3 - 2;
          if (1 < iVar13) {
            while( true ) {
              *puStack_a4 = (short)((uint)(*piVar6 + *piVar5) >> 0xb);
              *puVar7 = piVar6[3];
              *puVar9 = piVar5[3];
              if (*puVar7 == 0) {
                uVar15 = 0;
                *puStack_a8 = 0;
              }
              else {
                *puStack_a8 = (short)((uint)piVar6[1] / *puVar7);
                uVar15 = (uint16_t)((uint)piVar6[2] / *puVar7);
              }
              *puStack_ac = uVar15;
              if (*puVar9 == 0) {
                uVar15 = 0;
                *puVar11 = 0;
              }
              else {
                *puVar11 = (short)((uint)piVar5[1] / *puVar9);
                uVar15 = (uint16_t)((uint)piVar5[2] / *puVar9);
              }
              *puVar12 = uVar15;
              puStack_a4[1] = (short)((uint)(piVar6[4] + piVar5[4]) >> 0xb);
              puVar8 = puVar7 + 1;
              *puVar8 = piVar6[7];
              puVar10 = puVar9 + 1;
              *puVar10 = piVar5[7];
              if (*puVar8 == 0) {
                uVar15 = 0;
                puStack_a8[1] = 0;
              }
              else {
                puStack_a8[1] = (short)((uint)piVar6[5] / *puVar8);
                uVar15 = (uint16_t)((uint)piVar6[6] / *puVar8);
              }
              puStack_ac[1] = uVar15;
              if (*puVar10 == 0) {
                uVar15 = 0;
                puVar11[1] = 0;
              }
              else {
                puVar11[1] = (short)((uint)piVar5[5] / *puVar10);
                uVar15 = (uint16_t)((uint)piVar5[6] / *puVar10);
              }
              puVar12[1] = uVar15;
              piVar5 = piVar5 + 8;
              puStack_a4 = puStack_a4 + 2;
              piVar6 = piVar6 + 8;
              puStack_a8 = puStack_a8 + 2;
              puVar12 = puVar12 + 2;
              puStack_ac = puStack_ac + 2;
              puVar11 = puVar11 + 2;
              puVar7 = puVar7 + 2;
              iVar13 = iVar13 + -2;
              if (iVar13 < 0) break;
              puVar9 = puVar9 + 2;
            }
            puVar9 = puVar9 + 2;
          }
          iVar13 = iVar13 + 1;
          if (-1 < iVar13) {
            while( true ) {
              *puStack_a4 = (short)((uint)(*piVar6 + *piVar5) >> 0xb);
              *puVar7 = piVar6[3];
              *puVar9 = piVar5[3];
              if (*puVar7 == 0) {
                uVar15 = 0;
                *puStack_a8 = 0;
              }
              else {
                *puStack_a8 = (short)((uint)piVar6[1] / *puVar7);
                uVar15 = (uint16_t)((uint)piVar6[2] / *puVar7);
              }
              *puStack_ac = uVar15;
              if (*puVar9 == 0) {
                uVar15 = 0;
                *puVar11 = 0;
              }
              else {
                *puVar11 = (short)((uint)piVar5[1] / *puVar9);
                uVar15 = (uint16_t)((uint)piVar5[2] / *puVar9);
              }
              *puVar12 = uVar15;
              puStack_a4 = puStack_a4 + 1;
              puVar12 = puVar12 + 1;
              puStack_a8 = puStack_a8 + 1;
              piVar6 = piVar6 + 4;
              puStack_ac = puStack_ac + 1;
              puVar11 = puVar11 + 1;
              piVar5 = piVar5 + 4;
              puVar7 = puVar7 + 1;
              iVar13 = iVar13 + -1;
              if (iVar13 < 0) break;
              puVar9 = puVar9 + 1;
            }
            puVar9 = puVar9 + 1;
          }
        }
        iStack_18 = iStack_18 + 1;
      } while (iStack_18 < (int)uVar2);
    }
  }
  else {
    iStack_1c = 0;
    if (uVar2 != 0) {
      do {
        uStack_5c = uVar3;
        if (uVar3 != 0) {
          do {
            iStack_78 = ((uint)(*piVar6 + *piVar5) >> 0xb) -
                        ((uint)(*piStack_9c + *piStack_a0) >> 0xb);
            if (iStack_78 < 0) {
              iStack_78 = 0;
            }
            *puVar7 = piVar6[3];
            uStack_94 = piVar5[3];
            *puVar9 = uStack_94;
            uVar14 = piStack_9c[3];
            uVar4 = piStack_a0[3];
            uStack_90 = *puVar7;
            if (uStack_90 == 0) {
              uStack_8c = 0;
              uStack_90 = 0;
            }
            else if (uVar14 == 0) {
              uStack_8c = (uint)piVar6[1] / uStack_90;
              uStack_90 = (uint)piVar6[2] / uStack_90;
            }
            else {
              uStack_8c = (uint)piVar6[1] / uStack_90 - (uint)piStack_9c[1] / uVar14;
              uStack_90 = (uint)piVar6[2] / uStack_90 - (uint)piStack_9c[2] / uVar14;
            }
            if (uStack_94 == 0) {
              uStack_98 = 0;
              uStack_94 = 0;
            }
            else if (uVar4 == 0) {
              uStack_98 = (uint)piVar5[1] / uStack_94;
              uStack_94 = (uint)piVar5[2] / uStack_94;
            }
            else {
              uStack_98 = (uint)piVar5[1] / uStack_94 - (uint)piStack_a0[1] / uVar4;
              uStack_94 = (uint)piVar5[2] / uStack_94 - (uint)piStack_a0[2] / uVar4;
            }
            if ((int)uStack_8c < 0) {
              uStack_8c = 0;
            }
            if ((int)uStack_90 < 0) {
              uStack_90 = 0;
            }
            if ((int)uStack_98 < 0) {
              uStack_98 = 0;
            }
            if ((int)uStack_94 < 0) {
              uStack_94 = 0;
            }
            *puStack_a4 = (short)iStack_78;
            piVar6 = piVar6 + 4;
            *puStack_a8 = (short)uStack_8c;
            piVar5 = piVar5 + 4;
            *puStack_ac = (short)uStack_90;
            puVar7 = puVar7 + 1;
            *puVar11 = (short)uStack_98;
            puVar11 = puVar11 + 1;
            *puVar12 = (short)uStack_94;
            puVar12 = puVar12 + 1;
            piStack_9c = piStack_9c + 4;
            puVar9 = puVar9 + 1;
            piStack_a0 = piStack_a0 + 4;
            puStack_a4 = puStack_a4 + 1;
            puStack_a8 = puStack_a8 + 1;
            puStack_ac = puStack_ac + 1;
            uVar4 = uStack_5c - 1;
            bVar1 = 0 < (int)uStack_5c;
            uStack_5c = uVar4;
          } while (bVar1 && uVar4 != 0);
        }
        iStack_1c = iStack_1c + 1;
      } while (iStack_1c < (int)uVar2);
    }
  }
  return;
}
