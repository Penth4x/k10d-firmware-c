/* @k10d ramflash_800004e6 @ 0x800004e6
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x800004e6, stored in the FLASHER transfer section
 *   (stock: flash 0x100081f2, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_800004e6(undefined2 *param_1)

{
  DAT_10000aaa = 0xaa;
  DAT_10000554 = 0x55;
  *param_1 = 0x30;
  return;
}
