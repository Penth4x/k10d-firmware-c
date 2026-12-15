/* @k10d ramflash_80000646 @ 0x80000646
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80000646, stored in the FLASHER transfer section
 *   (stock: flash 0x10008352, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80000646(void)

{
  DAT_00000600 = 0x10000164;
  DAT_00000640 = 0x40;
  DAT_00000680 = 0x5504500;
  DAT_00000600 = 0x10000165;
  DAT_000003e7 = 3;
  return;
}
