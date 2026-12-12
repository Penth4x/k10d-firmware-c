/* @k10d FUN_100088e8 @ 0x100088e8
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 210 bytes)
 * unit: 000_rtos_kernel (address-natural: after copy_0x28c3_bytes_to_low_memory 0x10008134)
 * purpose:
 *   Reached from the candidate only through indirect calls; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int FUN_100088e8(int param_1,uint32_t param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = _DAT_800042c0/*SDRAM*/ + ((param_1 + -0x10000000/*ROM*/) - (param_1 + -0x10000000/*ROM*/ >> 0x1f) & 0xfffffffeU);
  if (param_3 == 1) {
    (*(code *)0x80001860/*SDRAM*/)(4,_DAT_800042d0/*SDRAM*/ + 0xf,6);
  }
  iVar1 = (*(code *)0x8000044a/*SDRAM*/)(param_1,iVar2,param_2);
  if (iVar1 == 3) {
    if (param_3 == 1) {
      (*(code *)0x80001828/*SDRAM*/)(4,_DAT_800042d0/*SDRAM*/ + 0xf,3);
    }
    iVar1 = (*(code *)&SUB_8000046e)(param_1);
    if (iVar1 == 0) {
      if (param_3 == 1) {
        (*(code *)0x80001844/*SDRAM*/)(4,_DAT_800042d0/*SDRAM*/ + 0xf,2);
      }
      iVar1 = (*(code *)&SUB_8000048e)(param_1,iVar2,param_2);
      if (iVar1 == 0) {
        if (param_3 == 1) {
          (*(code *)0x80001860/*SDRAM*/)(4,_DAT_800042d0/*SDRAM*/ + 0xf,6);
        }
        iVar1 = (*(code *)0x8000044a/*SDRAM*/)(param_1,iVar2,param_2);
      }
    }
  }
  return iVar1;
}
