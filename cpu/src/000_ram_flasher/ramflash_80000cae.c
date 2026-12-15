/* @k10d ramflash_80000cae @ 0x80000cae
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80000cae, stored in the FLASHER transfer section
 *   (stock: flash 0x100089ba, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80000cae(undefined2 param_1,undefined2 param_2)

{
  _DAT_800042e2 = param_2;
  _DAT_800042e4 = param_1;
  return;
}
