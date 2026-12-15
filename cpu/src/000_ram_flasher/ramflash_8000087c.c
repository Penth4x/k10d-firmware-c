/* @k10d ramflash_8000087c @ 0x8000087c
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x8000087c, stored in the FLASHER transfer section
 *   (stock: flash 0x10008588, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

undefined2 ramflash_8000087c(void)

{
  return _DAT_800042ce;
}
