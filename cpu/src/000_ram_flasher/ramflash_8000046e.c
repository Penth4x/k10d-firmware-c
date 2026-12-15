/* @k10d ramflash_8000046e @ 0x8000046e
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x8000046e, stored in the FLASHER transfer section
 *   (stock: flash 0x1000817a, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

bool ramflash_8000046e(undefined4 param_1)

{
  int iVar1;
  
  ramflash_800004e6((undefined2 *)(param_1));
  iVar1 = ramflash_80000524((ushort *)(param_1), (ushort)(0xffff));
  return iVar1 == 0;
}
