/* @k10d ramflash_8000156c @ 0x8000156c
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x8000156c, stored in the FLASHER transfer section
 *   (stock: flash 0x10009278, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_8000156c(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4,
                      ushort param_5)

{
  ramflash_80000cae((undefined2)(param_1), (undefined2)(param_2));
  ramflash_80001540((const char *)param_3,param_4,(uint)param_5);
  return;
}
