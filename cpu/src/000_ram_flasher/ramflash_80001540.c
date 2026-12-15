/* @k10d ramflash_80001540 @ 0x80001540
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80001540, stored in the FLASHER transfer section
 *   (stock: flash 0x1000924c, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * Written by hand from stock (the decompile dropped params 2..3: draw each byte of a NUL-terminated string).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80001540(const char *s, undefined4 attr, undefined4 colour)
{
  while (*s != '\0') {
    ramflash_80000cbc((uint8_t)*s, attr, colour);
    s++;
  }
}
