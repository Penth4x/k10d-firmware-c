/* @k10d ramflash_80001722 @ 0x80001722
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80001722, stored in the FLASHER transfer section
 *   (stock: flash 0x1000942e, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80001722(undefined4 param_1,undefined4 param_2,int param_3,undefined4 param_4)

{
  undefined4 *puVar1;
  undefined1 auStack_18 [4];
  
  puVar1 = (undefined4 *)auStack_18;
  if (0 < param_3) {
    ramflash_80001632((undefined4)(param_1), (uint)(0));
    ramflash_8000156c((undefined4)(param_1), (undefined4)(param_2), (undefined4)(0x80004242), (undefined4)(param_4), (ushort)((undefined2)0xffff));
    ramflash_8000158e((ushort)(param_3), (int)(0), (undefined4)(param_4));
  }
  return;
}
