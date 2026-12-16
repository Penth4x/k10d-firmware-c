/* @k10d ramflash_80000ccc @ 0x80000ccc
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80000ccc, stored in the FLASHER transfer section
 *   (stock: flash 0x100089d8, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

/* WARNING: Instruction at (ram,0x800010da) overlaps instruction at (ram,0x800010d8)
    */

void ramflash_80000ccc(int param_1,uint param_2,uint param_3,int param_4)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  uint uVar8;
  int iVar9;
  byte *pbVar10;
  undefined1 *puVar11;
  undefined1 *puVar12;
  byte *pbVar13;
  ushort uVar15;
  int iVar14;
  byte bVar16;
  byte *pbVar17;
  uint uVar18;
  undefined1 *puStack_94c;
  int iStack_948;
  uint uStack_940;
  byte *pbStack_938;
  undefined1 *puStack_934;
  undefined1 *puStack_930;
  byte abStack_910 [2304];
  undefined1 auStack_10 [4];
  undefined1 auStack_c [4];
  undefined1 auStack_8 [4];
  
  uVar8 = (uint)_DAT_800042e4;
  iVar9 = (uint)_DAT_800042e2 * 0x18;
  puStack_94c = (undefined1 *)(uVar8 * 0x7800 + param_4 + iVar9);
  iVar9 = iVar9 >> 1;
  iVar14 = ((int)(uVar8 * 0x30) >> 1) * 0x140;
  puStack_930 = (undefined1 *)(param_4 + 0x4b000 + iVar14 + iVar9);
  puStack_934 = (undefined1 *)(param_4 + 0x5dc00 + iVar14 + iVar9);
  pbStack_938 = (byte *)(param_4 + 0x70800 + uVar8 * 0x3c00 + iVar9);
  if ((param_1 < 0x20) || (0xb0 < param_1)) {
    return;
  }
  iVar9 = (param_2 & 0xffff) * 3;
  uVar2 = *(undefined1 *)(iVar9 + -0x7fffbe0c);
  uVar3 = *(undefined1 *)(iVar9 + -0x7fffbe0a);
  uVar4 = *(undefined1 *)(iVar9 + -0x7fffbe0b);
  if (param_3 == 0xffff) {
    uVar5 = 0;
    uVar7 = 0x80;
    uVar6 = 0x80;
  }
  else {
    iVar9 = (param_3 & 0xffff) * 3;
    uVar5 = *(undefined1 *)(iVar9 + -0x7fffbe0c);
    uVar6 = *(undefined1 *)(iVar9 + -0x7fffbe0a);
    uVar7 = *(undefined1 *)(iVar9 + -0x7fffbe0b);
  }
  pbVar17 = (byte *)(*(int *)((param_1 + -0x20) * 4 + -0x7fffbfac) + -0x7fffe604);
  for (iVar9 = 0; iVar9 < (int)sizeof(abStack_910); iVar9++) {
    abStack_910[iVar9] = 0;
  }
  pbVar10 = abStack_910;
  iStack_948 = 0;
  do {
    uVar15 = 0;
    do {
      bVar16 = *pbVar17;
      pbVar17 = pbVar17 + 1;
      if (bVar16 == 0xf) {
        iVar9 = 2;
        do {
          *pbVar10 = 0;
          pbVar10[1] = 0;
          pbVar10[2] = 0;
          pbVar10[3] = 0;
          iVar9 = iVar9 + -1;
          pbVar10 = pbVar10 + 4;
        } while (-1 < iVar9);
        uVar15 = uVar15 + 0xc;
      }
      else if (bVar16 == 0xc) {
        iVar9 = 1;
        do {
          *pbVar10 = 0;
          pbVar10[1] = 0;
          pbVar10[2] = 0;
          iVar9 = iVar9 + -1;
          pbVar10 = pbVar10 + 3;
        } while (-1 < iVar9);
        uVar15 = uVar15 + 6;
      }
      else if (bVar16 == 3) {
        *pbVar10 = 0;
        pbVar10[1] = 0;
        pbVar10[2] = 0;
        pbVar10 = pbVar10 + 3;
        uVar15 = uVar15 + 3;
      }
      else if (bVar16 == 0xcc) {
        *pbVar10 = 0xaa;
        pbVar10[1] = 0xaa;
        pbVar10[2] = 0xaa;
        pbVar10 = pbVar10 + 3;
        uVar15 = uVar15 + 3;
      }
      else if (bVar16 == 0xc0) {
        *pbVar10 = 0x55;
        pbVar10[1] = 0x55;
        pbVar10[2] = 0x55;
        pbVar10 = pbVar10 + 3;
        uVar15 = uVar15 + 3;
      }
      else if (bVar16 == 0xfc) {
        *pbVar10 = 0xaa;
        pbVar10[1] = 0xaa;
        pbVar10 = pbVar10 + 2;
        uVar15 = uVar15 + 2;
      }
      else if (bVar16 == 0xf3) {
        *pbVar10 = 0x55;
        pbVar10[1] = 0x55;
        pbVar10 = pbVar10 + 2;
        uVar15 = uVar15 + 2;
      }
      else if (bVar16 == 0xf0) {
        *pbVar10 = 0;
        pbVar10[1] = 0;
        pbVar10 = pbVar10 + 2;
        uVar15 = uVar15 + 2;
      }
      else if (bVar16 == 0xff) {
        if (pbVar10 >= abStack_910 + 6) {
          pbVar13 = pbVar10 + -6;
          iVar9 = 2;
          do {
            *pbVar10 = *pbVar13;
            pbVar10[1] = pbVar13[1];
            pbVar10[2] = pbVar13[2];
            pbVar10[3] = pbVar13[3];
            pbVar10 = pbVar10 + 4;
            iVar9 = iVar9 + -1;
            pbVar13 = pbVar13 + 4;
          } while (-1 < iVar9);
        } else {
          pbVar10 = pbVar10 + 12;
        }
        uVar15 = uVar15 + 0xc;
      }
      else if (bVar16 == 0xcf) {
        if (pbVar10 >= abStack_910 + 6) {
          pbVar13 = pbVar10 + -6;
          iVar9 = 1;
          do {
            *pbVar10 = *pbVar13;
            pbVar10[1] = pbVar13[1];
            pbVar10[2] = pbVar13[2];
            pbVar10 = pbVar10 + 3;
            iVar9 = iVar9 + -1;
            pbVar13 = pbVar13 + 3;
          } while (-1 < iVar9);
        } else {
          pbVar10 = pbVar10 + 6;
        }
        uVar15 = uVar15 + 6;
      }
      else if (bVar16 == 0x3f) {
        if (pbVar10 >= abStack_910 + 6) {
          *pbVar10 = pbVar10[-6];
          pbVar10[1] = pbVar10[-5];
          pbVar10[2] = pbVar10[-4];
        }
        pbVar10 = pbVar10 + 3;
        uVar15 = uVar15 + 3;
      }
      else if (bVar16 == 0x3c) {
        if (pbVar10 >= abStack_910 + 6) {
          *pbVar10 = pbVar10[-6];
          pbVar10[1] = pbVar10[-5];
        }
        pbVar10 = pbVar10 + 2;
        uVar15 = uVar15 + 2;
      }
      else if (bVar16 == 0xc3) {
        if (pbVar10 >= abStack_910 + 6) {
          pbVar13 = pbVar10 + -6;
          iVar9 = 1;
          do {
            *pbVar10 = *pbVar13;
            pbVar10[1] = pbVar13[1];
            pbVar10[2] = pbVar13[2];
            pbVar10 = pbVar10 + 3;
            iVar9 = iVar9 + -1;
            pbVar13 = pbVar13 + 3;
          } while (-1 < iVar9);
        } else {
          pbVar10 = pbVar10 + 6;
        }
        uVar15 = uVar15 + 6;
      }
      else if (bVar16 == 0x33) {
        if (pbVar10 >= abStack_910 + 3) {
          *pbVar10 = pbVar10[-3];
          pbVar10[1] = pbVar10[-2];
          pbVar10[2] = pbVar10[-1];
        }
        pbVar10 = pbVar10 + 3;
        uVar15 = uVar15 + 3;
      }
      else {
        *pbVar10 = bVar16;
        pbVar10 = pbVar10 + 1;
        uVar15 = uVar15 + 1;
      }
    } while (uVar15 < 6);
    iStack_948 = iStack_948 + 1;
  } while (iStack_948 < 0x30);
  iVar9 = 0;
  pbVar10 = abStack_910;
  auStack_10[0] = uVar5;
  auStack_10[1] = 0;
  auStack_10[2] = uVar2;
  auStack_10[3] = uVar2;
  do {
    iVar14 = 1;
    puVar11 = puStack_94c;
    do {
      uVar8 = (uint)*pbVar10;
      *puVar11 = auStack_10[(int)uVar8 >> 6];
      puVar11[1] = auStack_10[(int)uVar8 >> 4 & 3];
      puVar11[2] = auStack_10[(int)uVar8 >> 2 & 3];
      puVar11[3] = auStack_10[uVar8 & 3];
      uVar8 = (uint)pbVar10[1];
      puVar11[4] = auStack_10[(int)uVar8 >> 6];
      puVar11[5] = auStack_10[(int)uVar8 >> 4 & 3];
      puVar11[6] = auStack_10[(int)uVar8 >> 2 & 3];
      puVar11[7] = auStack_10[uVar8 & 3];
      uVar8 = (uint)pbVar10[2];
      pbVar10 = pbVar10 + 3;
      puVar11[8] = auStack_10[(int)uVar8 >> 6];
      puVar11[9] = auStack_10[(int)uVar8 >> 4 & 3];
      puVar11[10] = auStack_10[(int)uVar8 >> 2 & 3];
      puVar11[0xb] = auStack_10[uVar8 & 3];
      iVar14 = iVar14 + -1;
      puVar11 = puVar11 + 0xc;
    } while (-1 < iVar14);
    puStack_94c = puStack_94c + 0x280;
    iVar9 = iVar9 + 1;
  } while (iVar9 < 0x30);
  pbVar10 = abStack_910;
  auStack_c[0] = uVar6;
  auStack_c[1] = 0x80;
  auStack_c[2] = uVar3;
  auStack_c[3] = uVar3;
  auStack_8[1] = 0x80;
  auStack_8[0] = uVar7;
  auStack_8[2] = uVar4;
  auStack_8[3] = uVar4;
  uStack_940 = 0;
  do {
    if ((uStack_940 & 1) == 0) {
      pbVar10 = pbVar10 + 6;
    }
    else {
      iVar9 = 1;
      puVar11 = puStack_934;
      puVar12 = puStack_930;
      do {
        bVar16 = *pbVar10;
        uVar18 = (int)(uint)bVar16 >> 4 & 3;
        *puVar12 = auStack_c[uVar18];
        uVar8 = bVar16 & 3;
        *puVar11 = auStack_8[uVar18];
        puVar12[1] = auStack_c[uVar8];
        puVar11[1] = auStack_8[uVar8];
        bVar16 = pbVar10[1];
        uVar8 = (int)(uint)bVar16 >> 4 & 3;
        puVar12[2] = auStack_c[uVar8];
        puVar11[2] = auStack_8[uVar8];
        uVar8 = bVar16 & 3;
        puVar12[3] = auStack_c[uVar8];
        puVar11[3] = auStack_8[uVar8];
        bVar16 = pbVar10[2];
        pbVar10 = pbVar10 + 3;
        uVar8 = (int)(uint)bVar16 >> 4 & 3;
        puVar12[4] = auStack_c[uVar8];
        puVar11[4] = auStack_8[uVar8];
        uVar8 = bVar16 & 3;
        puVar12[5] = auStack_c[uVar8];
        puVar12 = puVar12 + 6;
        puVar11[5] = auStack_8[uVar8];
        iVar9 = iVar9 + -1;
        puVar11 = puVar11 + 6;
      } while (-1 < iVar9);
      puStack_930 = puStack_930 + 0x140;
      puStack_934 = puStack_934 + 0x140;
    }
    uStack_940 = uStack_940 + 1;
  } while ((int)uStack_940 < 0x30);
  iVar9 = 0;
  pbVar10 = abStack_910;
ramflash_800012f2:
  iVar14 = 1;
  pbVar17 = pbStack_938;
  do {
    bVar1 = *pbVar10;
    uVar8 = (uint)bVar1;
    bVar16 = 0;
    if (((int)uVar8 >> 6 != 0) || (param_3 != 0xffff)) {
      bVar16 = 0xe0;
    }
    if ((((int)uVar8 >> 4 & 3U) != 0) || (param_3 != 0xffff)) {
      bVar16 = bVar16 | 0xe;
    }
    if ((bVar16 == 0xe0) || (bVar16 == 0xf0)) {
      bVar16 = 0xc0;
ramflash_80001342:
      if (bVar16 == 0xf) goto ramflash_80001346;
    }
    else {
      if (bVar16 != 0xe) goto ramflash_80001342;
ramflash_80001346:
      bVar16 = 0xc;
    }
    *pbVar17 = bVar16;
    bVar16 = 0;
    if ((((int)uVar8 >> 2 & 3U) != 0) || (param_3 != 0xffff)) {
      bVar16 = 0xe0;
    }
    if (((bVar1 & 3) != 0) || (param_3 != 0xffff)) {
      bVar16 = bVar16 | 0xe;
    }
    if ((bVar16 == 0xe0) || (bVar16 == 0xf0)) {
      bVar16 = 0xc0;
ramflash_80001386:
      if (bVar16 == 0xf) goto ramflash_8000138a;
    }
    else {
      if (bVar16 != 0xe) goto ramflash_80001386;
ramflash_8000138a:
      bVar16 = 0xc;
    }
    pbVar17[1] = bVar16;
    bVar1 = pbVar10[1];
    uVar8 = (uint)bVar1;
    bVar16 = 0;
    if (((int)uVar8 >> 6 != 0) || (param_3 != 0xffff)) {
      bVar16 = 0xe0;
    }
    if ((((int)uVar8 >> 4 & 3U) != 0) || (param_3 != 0xffff)) {
      bVar16 = bVar16 | 0xe;
    }
    if ((bVar16 == 0xe0) || (bVar16 == 0xf0)) {
      bVar16 = 0xc0;
ramflash_800013d6:
      if (bVar16 == 0xf) goto ramflash_800013da;
    }
    else {
      if (bVar16 != 0xe) goto ramflash_800013d6;
ramflash_800013da:
      bVar16 = 0xc;
    }
    pbVar17[2] = bVar16;
    bVar16 = 0;
    if ((((int)uVar8 >> 2 & 3U) != 0) || (param_3 != 0xffff)) {
      bVar16 = 0xe0;
    }
    if (((bVar1 & 3) != 0) || (param_3 != 0xffff)) {
      bVar16 = bVar16 | 0xe;
    }
    if ((bVar16 == 0xe0) || (bVar16 == 0xf0)) {
      bVar16 = 0xc0;
ramflash_8000141a:
      if (bVar16 == 0xf) goto ramflash_8000141e;
    }
    else {
      if (bVar16 != 0xe) goto ramflash_8000141a;
ramflash_8000141e:
      bVar16 = 0xc;
    }
    pbVar17[3] = bVar16;
    bVar1 = pbVar10[2];
    uVar8 = (uint)bVar1;
    pbVar10 = pbVar10 + 3;
    bVar16 = 0;
    if (((int)uVar8 >> 6 != 0) || (param_3 != 0xffff)) {
      bVar16 = 0xe0;
    }
    if ((((int)uVar8 >> 4 & 3U) != 0) || (param_3 != 0xffff)) {
      bVar16 = bVar16 | 0xe;
    }
    if ((bVar16 == 0xe0) || (bVar16 == 0xf0)) {
      bVar16 = 0xc0;
ramflash_8000146a:
      if (bVar16 == 0xf) goto ramflash_8000146e;
    }
    else {
      if (bVar16 != 0xe) goto ramflash_8000146a;
ramflash_8000146e:
      bVar16 = 0xc;
    }
    pbVar17[4] = bVar16;
    bVar16 = 0;
    if ((((int)uVar8 >> 2 & 3U) != 0) || (param_3 != 0xffff)) {
      bVar16 = 0xe0;
    }
    if (((bVar1 & 3) != 0) || (param_3 != 0xffff)) {
      bVar16 = bVar16 | 0xe;
    }
    if ((bVar16 == 0xe0) || (bVar16 == 0xf0)) {
      bVar16 = 0xc0;
ramflash_800014ae:
      if (bVar16 == 0xf) goto ramflash_800014b2;
    }
    else {
      if (bVar16 != 0xe) goto ramflash_800014ae;
ramflash_800014b2:
      bVar16 = 0xc;
    }
    pbVar17[5] = bVar16;
    iVar14 = iVar14 + -1;
    if (iVar14 < 0) break;
    pbVar17 = pbVar17 + 6;
  } while( true );
  pbStack_938 = pbStack_938 + 0x140;
  iVar9 = iVar9 + 1;
  if (0x2f < iVar9) {
    if (_DAT_800042e2 < 0x1a) {
      _DAT_800042e2 = _DAT_800042e2 + 1;
      return;
    }
    _DAT_800042e2 = 1;
    return;
  }
  goto ramflash_800012f2;
}
