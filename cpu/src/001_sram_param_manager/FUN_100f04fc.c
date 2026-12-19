/* @k10d FUN_100f04fc @ 0x100f04fc
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 354 bytes)
 * unit: 001_sram_param_manager (address-natural: after write_three_mmio_registers_100f039a 0x100f039a)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
int FUN_100f04fc(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  code *pcVar5;
  int iStack_10;
  
  FUN_100f0742();
  iVar1 = FUN_100f07dc();
  iVar3 = 8;
  FUN_100f0742();
  pcVar5 = (code *)0x10010000/*ROM: flash past the boot block*/;
  do {
    iVar2 = FUN_100f065e((int)(pcVar5), (uint32_t)(0x8000));
    if (iVar2 != 0) break;
    pcVar5 = (code *)((int)pcVar5 + 0x10000);
    iVar3 = iVar3 + 1;
  } while (iVar3 < 0x16);
  if (iVar1 == 1) {
    if (iVar2 != 0) {
      iVar1 = (*(code *)0x80000292/*SDRAM*/)();
      return iVar1;
    }
    iVar1 = 0x10100000/*ROM*/;
    iStack_10 = 0x17;
    do {
      if (iStack_10 == 0x86) {
        iVar4 = 0;
        iVar3 = iVar1;
        do {
          iVar2 = FUN_100f065e((int)(iVar3), (uint32_t)(0x1000));
          if (iVar2 != 0) break;
          iVar3 = iVar3 + 0x2000;
          iVar4 = iVar4 + 1;
        } while (iVar4 < 8);
      }
      else if (iStack_10 == 0x85) {
        iVar2 = 0;
      }
      else {
        iVar2 = FUN_100f065e((int)(iVar1), (uint32_t)(0x8000));
      }
      if (iVar2 != 0) break;
      iVar1 = iVar1 + 0x10000;
      iStack_10 = iStack_10 + 1;
    } while (iStack_10 < 0x87);
  }
  else {
    if (iVar2 != 0) goto LAB_100f0652;
    iVar3 = 0x10100000/*ROM*/;
    iVar1 = 0x17;
    do {
      if (iVar1 == 0x85) {
        iVar2 = 0;
      }
      else {
        iVar2 = FUN_100f065e((int)(iVar3), (uint32_t)(0x8000));
      }
      if (iVar2 != 0) break;
      iVar3 = iVar3 + 0x10000;
      iVar1 = iVar1 + 1;
    } while (iVar1 < 0x87);
  }
  if ((((iVar2 == 0) && (iVar2 = FUN_100f065e((int)(0x10000000/*ROM*/), (uint32_t)(0x1000)), iVar2 == 0)) &&
      (iVar2 = FUN_100f065e((int)(0x10002000/*ROM*/), (uint32_t)(0x1000)), iVar2 == 0)) &&
     (iVar2 = FUN_100f065e((int)(0x10004000/*ROM*/), (uint32_t)(0x1000)), iVar2 == 0)) {
    pcVar5 = (code *)initialize_rtos_kernel;
    iVar1 = 4;
    do {
      iVar2 = FUN_100f065e((int)(pcVar5), (uint32_t)(0x1000));
      if (iVar2 != 0) break;
      pcVar5 = (code *)((int)pcVar5 + 0x2000);
      iVar1 = iVar1 + 1;
    } while (iVar1 < 8);
    if (iVar2 == 0) {
      iVar2 = FUN_100f065e((int)(0x100f0000/*ROM: flash sector*/), (uint32_t)(0x8000));
    }
  }
LAB_100f0652:
  FUN_100f0742();
  return iVar2;
}
