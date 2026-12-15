/* @k10d ramflash_80000bdc @ 0x80000bdc
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80000bdc, stored in the FLASHER transfer section
 *   (stock: flash 0x100088e8, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * Returns the result of the last program/erase/verify step (stock leaves it in r4; the caller tests it).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

int ramflash_80000bdc(int param_1,undefined4 param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar2 = _DAT_800042c0 + ((param_1 + -0x10000000) - (param_1 + -0x10000000 >> 0x1f) & 0xfffffffeU);
  if (param_3 == 1) {
    ramflash_80001860((undefined4)(4), (undefined4)((uint)(ushort)(_DAT_800042d0 + 0xf)), (undefined4)(6));
  }
  iVar1 = ramflash_8000044a((int)(param_1), (int)(iVar2), (uint)(param_2));
  if (iVar1 == 3) {
    if (param_3 == 1) {
      ramflash_80001828((undefined4)(4), (undefined4)((uint)(ushort)(_DAT_800042d0 + 0xf)), (undefined4)(3));
    }
    iVar1 = ramflash_8000046e((undefined4)(param_1));
    if (iVar1 == 0) {
      if (param_3 == 1) {
        ramflash_80001844((undefined4)(4), (undefined4)((uint)(ushort)(_DAT_800042d0 + 0xf)), (undefined4)(2));
      }
      iVar1 = ramflash_8000048e((int)(param_1), (int)(iVar2), (uint)(param_2));
      if (iVar1 == 0) {
        if (param_3 == 1) {
          ramflash_80001860((undefined4)(4), (undefined4)((uint)(ushort)(_DAT_800042d0 + 0xf)), (undefined4)(6));
        }
        iVar1 = ramflash_8000044a((int)(param_1), (int)(iVar2), (uint)(param_2));
      }
    }
  }
  return iVar1;   /* stock: r4 of the last call made */
}
