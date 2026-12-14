/* @k10d update_state_flags_and_value_000c6f10 @ 0x000c6f10
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies a 12-byte block from DAT_000fa164 to the stack and updates flags in DAT_0003c4d5
 *   and DAT_0003c4de based on DAT_0003c035 and DAT_0003c3b8.
 * summary:
 *   The function first copies 12 bytes (0x2c down to 0) from DAT_000fa164 into a local
 *   stack array. It then checks bit 2 of DAT_0003c035. If clear, it sets bits 2, 3, and 6
 *   of DAT_0003c4d5 (and bit 7 of DAT_0003c4de if DAT_0003c3b8 is zero), and selects a
 *   value from the stack array or a default of 6. If bit 2 of DAT_0003c035 is set, it
 *   clears bit 2 of DAT_0003c4d5. Finally, it stores the selected value into DAT_0003c468
 *   if it is not 0xff. No MMIO or known peripheral registers are accessed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_state_flags_and_value_000c6f10(void)

{
  bool bVar1;
  uint uVar2;
  int iVar3;
  uint auStack_34 [12];
  int iVar4;
  
  iVar4 = 0x2c;
  do {
    iVar3 = iVar4 + -4;
    bVar1 = 3 < iVar4;
    *(undefined4 *)((int)auStack_34 + iVar4) = *(undefined4 *)((int)&DAT_000fa164 + iVar4);
    iVar4 = iVar3;
  } while (bVar1 && iVar3 != 0);
  uVar2 = (uint)IO8(0x3c468);
  if ((IO8(0x3c035) & 4) == 0) {
    if ((IO8(0x3c4d5) & 2) == 0) {
      IO8(0x3c4d5) = IO8(0x3c4d5) | 2;
      if (IO8(0x3c3b8) == '\0') {
        IO8(0x3c4de) = IO8(0x3c4de) | 0x80;
      }
      if (uVar2 == 0) {
        uVar2 = 6;
      }
      else {
        uVar2 = auStack_34[uVar2];
      }
    }
    IO8(0x3c4d5) = IO8(0x3c4d5) | 0x4c;
  }
  else {
    IO8(0x3c4d5) = IO8(0x3c4d5) & 0xfd;
  }
  if (uVar2 != 0xff) {
    IO8(0x3c468) = (byte)uVar2;
  }
  return;
}
