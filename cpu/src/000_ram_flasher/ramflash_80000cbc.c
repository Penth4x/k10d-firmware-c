/* @k10d ramflash_80000cbc @ 0x80000cbc
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80000cbc, stored in the FLASHER transfer section
 *   (stock: flash 0x100089c8, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80000cbc(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  ramflash_80000ccc((int)(param_1), (uint)(param_2), (uint)(param_3), (int)(_DAT_800042c8));
  return;
}
