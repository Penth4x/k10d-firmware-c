/* @k10d ramflash_80001790 @ 0x80001790
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80001790, stored in the FLASHER transfer section
 *   (stock: flash 0x1000949c, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * Written by hand from stock (the decompile dropped every glyph argument: draws a step number, 8 as a label + "8   " suffix).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80001790(undefined4 param_1,int param_2,int param_3,undefined4 param_4)
{
  if (param_3 == 8) {
    ramflash_8000156c(param_1, param_2, 0x8000425a, param_4, 0xffff);
  } else {
    ramflash_80000cae((undefined2)param_1, (undefined2)(param_2 + 7));
  }
  if (param_3 < 100) {
    ramflash_80000cbc(0x30, param_4, 0xffff);
  } else {
    ramflash_80000cbc(0x31, param_4, 0xffff);
    param_3 = param_3 - 100;
  }
  ramflash_8000158e((ushort)param_3, 1, param_4);
  if (param_3 == 8) {
    ramflash_80000cbc(0x20, param_4, 0xffff);
    ramflash_80000cbc(0x87, param_4, 0xffff);
    ramflash_80000cbc(0x87, param_4, 0xffff);
  }
}
