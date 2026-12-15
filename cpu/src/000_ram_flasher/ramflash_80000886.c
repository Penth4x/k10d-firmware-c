/* @k10d ramflash_80000886 @ 0x80000886
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80000886, stored in the FLASHER transfer section
 *   (stock: flash 0x10008592, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

/* WARNING: Instruction at (ram,0x80000b8c) overlaps instruction at (ram,0x80000b8a)
    */

int ramflash_80000886(int param_1)

{
  ushort uVar1;
  int iVar2;
  int extraout_r4;
  int extraout_r4_00;
  int extraout_r4_01;
  int extraout_r4_02;
  int extraout_r4_03;
  int extraout_r4_04;
  int extraout_r4_05;
  int extraout_r4_06;
  int extraout_r4_07;
  int iVar3;
  char *pcVar4;
  char *pcStack_24;
  uint uStack_20;
  uint uStack_1c;
  int iStack_18;
  
  uStack_1c = 0;
  if (param_1 == 1) {
    uVar1 = _DAT_800042d0 + 1;
  }
  else {
    uVar1 = _DAT_800042d0 + 5;
  }
  uStack_20 = (uint)uVar1;
  ramflash_80001760((undefined4)(5), (undefined4)(uStack_20), (undefined4)(0), (undefined2)(7));
  ramflash_800004da();
  iVar2 = ramflash_800005e4();
  iVar3 = 8;
  ramflash_800004da();
  pcStack_24 = (char *)0x10010000 /* flash sector base */;
  do {
    if (param_1 == 1) {
      ramflash_80001790((undefined4)(4), (int)((uint)(ushort)(_DAT_800042d0 + 1)), (int)(iVar3), (undefined4)(2));
    }
    extraout_r4 = ramflash_80000bdc((int)(pcStack_24), (undefined4)(0x8000), (int)(param_1));
    if (extraout_r4 != 0) break;
    pcStack_24 = pcStack_24 + 0x10000;
    if ((uStack_1c & 7) == 7) {
      ramflash_8000177a((undefined4)(5), (undefined4)(uStack_20), (undefined4)(0), (undefined2)(3));
      uStack_20 = uStack_20 + 1 & 0xffff;
    }
    iVar3 = iVar3 + 1;
    uStack_1c = uStack_1c + 1;
  } while (iVar3 < 0x16);
  iVar3 = extraout_r4;
  if (iVar2 == 1) {
    if (extraout_r4 != 0) goto ramflash_80000bba;
    pcStack_24 = (char *)0x10100000 /* flash sector base */;
    iStack_18 = 0x17;
    do {
      if ((param_1 == 1) && (iStack_18 != 0x85)) {
        ramflash_80001790((undefined4)(4), (int)((uint)(ushort)(_DAT_800042d0 + 1)), (int)(iStack_18), (undefined4)(2));
      }
      if (iStack_18 == 0x86) {
        iVar2 = 0;
        pcVar4 = pcStack_24;
        do {
          extraout_r4_00 = ramflash_80000bdc((int)(pcVar4), (undefined4)(0x1000), (int)(param_1));
          iVar3 = extraout_r4_00;
          if (extraout_r4_00 != 0) break;
          pcVar4 = pcVar4 + 0x2000;
          iVar2 = iVar2 + 1;
        } while (iVar2 < 8);
      }
      else if (iStack_18 == 0x85) {
        iVar3 = 0;
      }
      else {
        extraout_r4_01 = ramflash_80000bdc((int)(pcStack_24), (undefined4)(0x8000), (int)(param_1));
        iVar3 = extraout_r4_01;
      }
      if (iVar3 != 0) break;
      pcStack_24 = pcStack_24 + 0x10000;
      if ((uStack_1c & 7) == 7) {
        ramflash_8000177a((undefined4)(5), (undefined4)(uStack_20), (undefined4)(0), (undefined2)(3));
        uStack_20 = uStack_20 + 1 & 0xffff;
      }
      uStack_1c = uStack_1c + 1;
      iStack_18 = iStack_18 + 1;
    } while (iStack_18 < 0x87);
  }
  else {
    if (extraout_r4 != 0) goto ramflash_80000bba;
    pcStack_24 = (char *)0x10100000 /* flash sector base */;
    iVar2 = 0x17;
    do {
      if ((param_1 == 1) && (iVar2 != 0x85)) {
        ramflash_80001790((undefined4)(4), (int)((uint)(ushort)(_DAT_800042d0 + 1)), (int)(iVar2), (undefined4)(2));
      }
      if (iVar2 == 0x85) {
        iVar3 = 0;
      }
      else {
        extraout_r4_02 = ramflash_80000bdc((int)(pcStack_24), (undefined4)(0x8000), (int)(param_1));
        iVar3 = extraout_r4_02;
      }
      if (iVar3 != 0) break;
      pcStack_24 = pcStack_24 + 0x10000;
      if ((uStack_1c & 7) == 7) {
        ramflash_8000177a((undefined4)(5), (undefined4)(uStack_20), (undefined4)(0), (undefined2)(3));
        uStack_20 = uStack_20 + 1 & 0xffff;
      }
      iVar2 = iVar2 + 1;
      uStack_1c = uStack_1c + 1;
    } while (iVar2 < 0x87);
  }
  if (iVar3 == 0) {
    if (param_1 == 1) {
      ramflash_80001790((undefined4)(4), (int)((uint)(ushort)(_DAT_800042d0 + 1)), (int)(0), (undefined4)(2));
    }
    extraout_r4_03 = ramflash_80000bdc((int)(0x10000000), (undefined4)(0x1000), (int)(param_1));
    iVar3 = extraout_r4_03;
    if (extraout_r4_03 == 0) {
      if (param_1 == 1) {
        ramflash_80001790((undefined4)(4), (int)((uint)(ushort)(_DAT_800042d0 + 1)), (int)(1), (undefined4)(2));
      }
      extraout_r4_04 = ramflash_80000bdc((int)((char *)0x10002000 /* flash sector base */), (undefined4)(0x1000), (int)(param_1));
      iVar3 = extraout_r4_04;
      if (extraout_r4_04 == 0) {
        if (param_1 == 1) {
          ramflash_80001790((undefined4)(4), (int)((uint)(ushort)(_DAT_800042d0 + 1)), (int)(2), (undefined4)(2));
          extraout_r4_05 = ramflash_80000bdc((int)((char *)0x10004000 /* flash sector base */), (undefined4)(0x1000), (int)(1));
          iVar3 = extraout_r4_05;
        }
        if (iVar3 == 0) {
          pcStack_24 = (char *)0x10008000 /* flash sector base */;
          iVar2 = 4;
          do {
            if (param_1 == 1) {
              ramflash_80001790((undefined4)(4), (int)((uint)(ushort)(_DAT_800042d0 + 1)), (int)(iVar2), (undefined4)(2));
            }
            extraout_r4_06 = ramflash_80000bdc((int)(pcStack_24), (undefined4)(0x1000), (int)(param_1));
            if (extraout_r4_06 != 0) break;
            pcStack_24 = pcStack_24 + 0x2000;
            iVar2 = iVar2 + 1;
          } while (iVar2 < 8);
          iVar3 = extraout_r4_06;
          if ((extraout_r4_06 == 0) && (param_1 == 1)) {
            ramflash_80001790((undefined4)(4), (int)((uint)(ushort)(_DAT_800042d0 + 1)), (int)(0x16), (undefined4)(2));
            extraout_r4_07 = ramflash_80000bdc((int)((char *)0x100f0000 /* flash sector base */), (undefined4)(0x8000), (int)(1));
            iVar3 = extraout_r4_07;
          }
        }
      }
    }
  }
ramflash_80000bba:
  ramflash_800004da();
  ramflash_8000177a((undefined4)(5), (undefined4)(uStack_20), (undefined4)(0), (undefined2)(3));
  return iVar3;
}
