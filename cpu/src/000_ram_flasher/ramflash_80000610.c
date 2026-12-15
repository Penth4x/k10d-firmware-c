/* @k10d ramflash_80000610 @ 0x80000610
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80000610, stored in the FLASHER transfer section
 *   (stock: flash 0x1000831c, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80000610(void)

{
  DAT_00000600 = 0x10000164;
  DAT_00000640 = 0x41;
  DAT_00000680 = 0x5a55550;
  DAT_00000600 = 0x10000165;
  DAT_000003e7 = 0;
  return;
}
