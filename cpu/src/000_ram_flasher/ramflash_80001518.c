/* @k10d ramflash_80001518 @ 0x80001518
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80001518, stored in the FLASHER transfer section
 *   (stock: flash 0x10009224, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * Written by hand from stock (the decompile dropped params 3..5: put the cursor, then draw one glyph).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80001518(undefined2 col, undefined2 row, undefined4 glyph, undefined4 attr, ushort colour)
{
  ramflash_80000cae(col, row);
  ramflash_80000cbc(glyph, attr, colour);
}
