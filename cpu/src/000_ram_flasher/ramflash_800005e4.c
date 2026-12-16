/* @k10d ramflash_800005e4 @ 0x800005e4
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x800005e4, stored in the FLASHER transfer section
 *   (stock: flash 0x100082f0, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

undefined2 ramflash_800005e4(void)

{
  /* the full autoselect entry, as stock (0x800005e4): AA 55 90, then CFI query 98. The decompile dropped the
     first AA (two writes to the same command address, only the later kept). */
  DAT_10000aaa = 0xaa;
  DAT_10000554 = 0x55;
  DAT_10000aaa = 0x90;
  DAT_100000aa = 0x98;
  return DAT_1000009e;
}
