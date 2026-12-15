/* @k10d ramflash_80001828 @ 0x80001828
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80001828, stored in the FLASHER transfer section
 *   (stock: flash 0x10009534, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80001828(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 in_stack_fffffff8;
  
  ramflash_8000156c((undefined4)(param_1), (undefined4)(param_2), (undefined4)(0x80004262), (undefined4)(param_3), (ushort)(CONCAT22((short)((uint)in_stack_fffffff8 >> 0x10),0xffff)));
  return;
}
