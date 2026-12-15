/* @k10d ramflash_80001632 @ 0x80001632
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80001632, stored in the FLASHER transfer section
 *   (stock: flash 0x1000933e, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80001632(undefined4 param_1,uint param_2)

{
  ramflash_80000cae((undefined2)(param_1), (undefined2)(param_2));
  if ((int)param_2 < 0x18) {
    do {
      ramflash_80000cbc((undefined4)(0x20), (undefined4)(7), (undefined4)(0xffff));   /* stock: r4=0x20 r5=7 r6=0xffff (pad with spaces) */
      param_2 = param_2 + 1 & 0xffff;
    } while (param_2 < 0x18);
  }
  return;
}
