/* @k10d ramflash_80001760 @ 0x80001760
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80001760, stored in the FLASHER transfer section
 *   (stock: flash 0x1000946c, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80001760(undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined2 param_4)

{
  undefined4 in_stack_fffffff8;
  
  ramflash_8000156c((undefined4)(param_1), (undefined4)(param_2), (undefined4)(0x80004249), (undefined4)(param_3), (ushort)(CONCAT22((short)((uint)in_stack_fffffff8 >> 0x10),param_4)));
  return;
}
