/* @k10d ramflash_800015e4 @ 0x800015e4
 * name: ghidra (RAM-run update flasher, d349): runs at RAM 0x800015e4, stored in the FLASHER transfer section
 *   (stock: flash 0x100092f0, copied to RAM by copy_564_bytes_to_sram / copy_rodata_to_sram_10008114).
 *   Decompiled alone with its full tail-merged body (k10d-re/harness2/ram_flasher_c.py).
 * @end */
#pragma section CODE=FLASHER
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ram_flasher.h"

void ramflash_800015e4(void)

{
  undefined4 *puVar1;
  int iVar2;
  
  iVar2 = 0x3bff;
  puVar1 = (undefined4 *)_DAT_800042c8;   /* frame buffer base */
  do {
    *puVar1 = 0;
    puVar1[1] = 0;
    puVar1[2] = 0;
    puVar1[3] = 0;
    puVar1[4] = 0;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + 5;
  } while (-1 < iVar2);
  iVar2 = 0x1dff;
  do {
    *puVar1 = 0x80808080;
    puVar1[1] = 0x80808080;
    puVar1[2] = 0x80808080;
    puVar1[3] = 0x80808080;
    puVar1[4] = 0x80808080;
    iVar2 = iVar2 + -1;
    puVar1 = puVar1 + 5;
  } while (-1 < iVar2);
  return;
}
