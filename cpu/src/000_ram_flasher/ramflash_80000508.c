/* @k10d ramflash_80000508 @ 0x80000508
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80000508, stored in the FLASHER transfer section
 *   (stock: flash 0x10008214, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80000508(undefined2 *param_1,undefined2 param_2)

{
  /* the full AMD word program, as stock (0x80000508): AA 55 A0, then the data. The decompile dropped the first
     AA (two writes to the same command address, only the later kept). */
  DAT_10000aaa = 0xaa;
  DAT_10000554 = 0x55;
  DAT_10000aaa = 0xa0;
  *(volatile undefined2 *)param_1 = param_2;
  return;
}
