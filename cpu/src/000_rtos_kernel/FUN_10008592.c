/* @k10d FUN_10008592 @ 0x10008592
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 854 bytes)
 * unit: 000_rtos_kernel (address-natural: after copy_0x28c3_bytes_to_low_memory 0x10008134)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Instruction at (ram,0x10008898) overlaps instruction at (ram,0x10008896)
    */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_10008592(int param_1)

{
  short sVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  code *pcVar5;
  code *pcStack_24;
  uint uStack_1c;
  int iStack_18;
  
  uStack_1c = 0;
  if (param_1 == 1) {
    sVar1 = _DAT_800042d0/*SDRAM*/ + 1;
  }
  else {
    sVar1 = _DAT_800042d0/*SDRAM*/ + 5;
  }
  (*(code *)0x80001760/*SDRAM*/)(5,sVar1,0,7);
  (*(code *)0x800004da/*SDRAM*/)();
  iVar2 = (*(code *)0x800005e4/*SDRAM*/)();
  iVar4 = 8;
  (*(code *)0x800004da/*SDRAM*/)();
  pcStack_24 = (code *)0x10010000/*ROM: flash past the boot block*/;
  do {
    if (param_1 == 1) {
      (*(code *)0x80001790/*SDRAM*/)(4,_DAT_800042d0/*SDRAM*/ + 1,iVar4,2);
    }
    iVar3 = FUN_100088e8((int)(pcStack_24), (uint32_t)(0x8000), (int)(param_1));
    if (iVar3 != 0) break;
    pcStack_24 = (code *)((int)pcStack_24 + 0x10000);
    if ((uStack_1c & 7) == 7) {
      (*(code *)0x8000177a/*SDRAM*/)(5,sVar1,0,3);
      sVar1 = sVar1 + 1;
    }
    iVar4 = iVar4 + 1;
    uStack_1c = uStack_1c + 1;
  } while (iVar4 < 0x16);
  if (iVar2 == 1) {
    if (iVar3 != 0) {
      iVar2 = (*(code *)0x80000bba/*SDRAM*/)();
      return iVar2;
    }
    pcStack_24 = (code *)0x10100000/*ROM*/;
    iStack_18 = 0x17;
    do {
      if ((param_1 == 1) && (iStack_18 != 0x85)) {
        (*(code *)0x80001790/*SDRAM*/)(4,_DAT_800042d0/*SDRAM*/ + 1,iStack_18,2);
      }
      if (iStack_18 == 0x86) {
        iVar2 = 0;
        pcVar5 = pcStack_24;
        do {
          iVar4 = FUN_100088e8((int)(pcVar5), (uint32_t)(0x1000), (int)(param_1));
          if (iVar4 != 0) break;
          pcVar5 = (code *)((int)pcVar5 + 0x2000);
          iVar2 = iVar2 + 1;
        } while (iVar2 < 8);
      }
      else if (iStack_18 == 0x85) {
        iVar4 = 0;
      }
      else {
        iVar4 = FUN_100088e8((int)(pcStack_24), (uint32_t)(0x8000), (int)(param_1));
      }
      if (iVar4 != 0) break;
      pcStack_24 = (code *)((int)pcStack_24 + 0x10000);
      if ((uStack_1c & 7) == 7) {
        (*(code *)0x8000177a/*SDRAM*/)(5,sVar1,0,3);
        sVar1 = sVar1 + 1;
      }
      uStack_1c = uStack_1c + 1;
      iStack_18 = iStack_18 + 1;
    } while (iStack_18 < 0x87);
  }
  else {
    if (iVar3 != 0) {
      iVar2 = (*(code *)0x80000bba/*SDRAM*/)();
      return iVar2;
    }
    pcStack_24 = (code *)0x10100000/*ROM*/;
    iVar2 = 0x17;
    do {
      if ((param_1 == 1) && (iVar2 != 0x85)) {
        (*(code *)0x80001790/*SDRAM*/)(4,_DAT_800042d0/*SDRAM*/ + 1,iVar2,2);
      }
      if (iVar2 == 0x85) {
        iVar4 = 0;
      }
      else {
        iVar4 = FUN_100088e8((int)(pcStack_24), (uint32_t)(0x8000), (int)(param_1));
      }
      if (iVar4 != 0) break;
      pcStack_24 = (code *)((int)pcStack_24 + 0x10000);
      if ((uStack_1c & 7) == 7) {
        (*(code *)0x8000177a/*SDRAM*/)(5,sVar1,0,3);
        sVar1 = sVar1 + 1;
      }
      iVar2 = iVar2 + 1;
      uStack_1c = uStack_1c + 1;
    } while (iVar2 < 0x87);
  }
  if (iVar4 != 0) {
    iVar2 = (*(code *)0x80000bba/*SDRAM*/)();
    return iVar2;
  }
  if (param_1 == 1) {
    (*(code *)0x80001790/*SDRAM*/)(4,_DAT_800042d0/*SDRAM*/ + 1,0,2);
  }
  iVar2 = FUN_100088e8((int)(0x10000000/*ROM*/), (uint32_t)(0x1000), (int)(param_1));
  if (iVar2 == 0) {
    if (param_1 == 1) {
      (*(code *)0x80001790/*SDRAM*/)(4,_DAT_800042d0/*SDRAM*/ + 1,1,2);
    }
    iVar2 = FUN_100088e8((int)(0x10002000/*ROM*/), (uint32_t)(0x1000), (int)(param_1));
    if (iVar2 == 0) {
      if (param_1 == 1) {
        (*(code *)0x80001790/*SDRAM*/)(4,_DAT_800042d0/*SDRAM*/ + 1,2,2);
        iVar2 = FUN_100088e8((int)(0x10004000/*ROM*/), (uint32_t)(0x1000), (int)(1));
      }
      if (iVar2 == 0) {
        pcStack_24 = initialize_rtos_kernel;
        iVar4 = 4;
        do {
          if (param_1 == 1) {
            (*(code *)0x80001790/*SDRAM*/)(4,_DAT_800042d0/*SDRAM*/ + 1,iVar4,2);
          }
          iVar2 = FUN_100088e8((int)(pcStack_24), (uint32_t)(0x1000), (int)(param_1));
          if (iVar2 != 0) break;
          pcStack_24 = (code *)((int)pcStack_24 + 0x2000);
          iVar4 = iVar4 + 1;
        } while (iVar4 < 8);
        if ((iVar2 == 0) && (param_1 == 1)) {
          (*(code *)0x80001790/*SDRAM*/)(4,_DAT_800042d0/*SDRAM*/ + 1,0x16,2);
          iVar2 = FUN_100088e8((int)(0x100f0000/*ROM: flash sector*/), (uint32_t)(0x8000), (int)(1));
        }
      }
    }
  }
  (*(code *)0x800004da/*SDRAM*/)();
  (*(code *)0x8000177a/*SDRAM*/)(5,sVar1,0,3);
  return iVar2;
}
