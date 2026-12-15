/* @k10d ramflash_8000158e @ 0x8000158e
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x8000158e, stored in the FLASHER transfer section
 *   (stock: flash 0x1000929a, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * Written by hand from stock (the decompile dropped param_3 and both calls' arguments): prints param_1 as
 *   two decimal digits, the tens only when param_2 != 0 or they are non-zero, each as
 *   ramflash_80000cbc((undefined4)('0' + digit), (undefined4)(param_3), (undefined4)(0xffff)).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

/* WARNING: Instruction at (ram,0x800015b6) overlaps instruction at (ram,0x800015b4)
    */

void ramflash_8000158e(ushort param_1,int param_2,undefined4 param_3)
{
  ushort tens = 0;
  while (param_1 >= 10) {          /* stock: cmp #10 / addn2 #-10 / addn #1, all unsigned halfwords */
    param_1 = (ushort)(param_1 - 10);
    tens = (ushort)(tens + 1);
  }
  if (param_2 != 0 || tens != 0) {
    ramflash_80000cbc((undefined4)((ushort)(0x30 + tens)), (undefined4)(param_3), (undefined4)(0xffff));
  }
  ramflash_80000cbc((undefined4)((ushort)(0x30 + param_1)), (undefined4)(param_3), (undefined4)(0xffff));
}
