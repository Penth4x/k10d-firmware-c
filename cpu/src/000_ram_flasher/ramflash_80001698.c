/* @k10d ramflash_80001698 @ 0x80001698
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x80001698, stored in the FLASHER transfer section
 *   (stock: flash 0x100093a4, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_80001698(undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  undefined4 *puVar1;
  undefined1 auStack_14 [4];
  
  puVar1 = (undefined4 *)auStack_14;
  ramflash_80001632((undefined4)(param_1), (uint)(0));
  ramflash_8000156c((undefined4)(param_1), (undefined4)(param_2), (undefined4)(0x8000420c), (undefined4)(param_3), (ushort)((undefined2)0xffff));
  return;
}
