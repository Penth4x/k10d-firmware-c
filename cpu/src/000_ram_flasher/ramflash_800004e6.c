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
  /* the full six-cycle AMD sector erase, as stock (0x800004e6): AA 55 80 AA 55, then 30 to the sector. The
     decompile kept only the last write to each command address, so the 80 setup and the first AA/55 pair were
     lost: no erase was ever issued, and every update FROM this firmware programmed over unerased flash. */
  DAT_10000aaa = 0xaa;
  DAT_10000554 = 0x55;
  DAT_10000aaa = 0x80;
  DAT_10000aaa = 0xaa;
  DAT_10000554 = 0x55;
  *(volatile undefined2 *)param_1 = 0x30;
  return;
}
