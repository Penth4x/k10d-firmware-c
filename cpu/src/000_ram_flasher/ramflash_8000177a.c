/* @k10d ramflash_8000177a @ 0x8000177a
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x8000177a, stored in the FLASHER transfer section
 *   (stock: flash 0x10009486, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * Written by hand from stock (one blank (0x20) at a position).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_8000177a(undefined2 col, undefined2 row, undefined4 attr, ushort colour)
{
  ramflash_80001518(col, row, 0x20, attr, colour);
}
