/* @k10d ramflash_800018aa @ 0x800018aa
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x800018aa, stored in the FLASHER transfer section
 *   (stock: flash 0x100095b6, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * Written by hand from stock (the decompile dropped the separator glyphs: label, then two version words as nn.nn.nn.nn).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_800018aa(undefined4 param_1,undefined4 param_2,undefined4 param_3)
{
  short v;
  ramflash_80001632(param_1, 0);
  ramflash_8000156c(param_1, param_2, 0x8000428d, param_3, 0xffff);
  v = (short)ramflash_80000872();
  ramflash_8000158e((ushort)(v >> 8), 0, param_3);      /* stock: asr #8 */
  ramflash_80000cbc(0x2e, param_3, 0xffff);
  ramflash_8000158e((ushort)(v & 0xff), 1, param_3);
  ramflash_80000cbc(0x2e, param_3, 0xffff);
  v = (short)ramflash_8000087c();
  ramflash_8000158e((ushort)(v >> 8), 1, param_3);
  ramflash_80000cbc(0x2e, param_3, 0xffff);
  ramflash_8000158e((ushort)(v & 0xff), 1, param_3);
}
