/* @k10d ramflash_800004da @ 0x800004da
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x800004da, stored in the FLASHER transfer section
 *   (stock: flash 0x100081e6, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_800004da(void)

{
  DAT_10000aaa = 0xf0;
  return;
}
