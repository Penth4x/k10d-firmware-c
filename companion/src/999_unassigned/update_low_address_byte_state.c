/* @k10d update_low_address_byte_state @ 0x000e58ea
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Conditionally writes a set of byte values to low-address globals based on state flags.
 * summary:
 *   The function checks bit 3 of DAT_0003c395 and, if clear, updates several bytes at
 *   addresses 0x401, 0x403, 0x501, and 0x503. It calls call_d5678_with_0x14 three times and
 *   manipulates bit fields from DAT_0003c126 and DAT_0003c143 to determine the final value
 *   written to DAT_00000503. It also sets bits 2 and 3 of DAT_0003c066.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_low_address_byte_state(void)

{
  byte bVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  undefined1 uVar5;
  
  if ((IO8(0x3c395) & 8) == 0) {
    bVar3 = IO8(0x403);
    bVar1 = IO8(0x503);
    IO8(0x401) = 0;
    IO8(0x501) = 0xaf;
    IO8(0x403) = 3;
    IO8(0x503) = 0xfc;
    call_d5678_with_0x14();
    call_d5678_with_0x14();
    call_d5678_with_0x14();
    IO8(0x3c080) = IO8(0x7);
    IO16(0x3c032) = IO16(0x3c030);
    uVar5 = IO8(0x1);
    uVar2 = IO8(0x3);
    IO16(0x3c030) = CONCAT11(uVar5,uVar2) & 0xfffc;
    if (((IO8(0x3c126) & 0x20) == 0) || ((IO8(0x3c143) & 0x40) == 0)) {
      bVar4 = 0x6c;
    }
    else {
      bVar4 = 0xfc;
    }
    IO8(0x503) = bVar1 & bVar4;
    bVar1 = IO8(0x1);
    IO8(0x1) = bVar1 & 0x40;
    bVar1 = IO8(0x3);
    IO8(0x3) = bVar1 & 3;
    if ((IO8(0x3c022) & 1) == 0) {
      uVar5 = 0x8f;
      IO8(0x501) = 0;
    }
    else {
      uVar5 = 0x80;
      IO8(0x501) = 0xf;
    }
    IO8(0x401) = uVar5;
    IO8(0x403) = bVar3 | 3;
    IO8(0x3c066) = IO8(0x3c066) | 0xc;
  }
  return;
}
