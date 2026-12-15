/* @k10d update_state_flags_and_value_000c6ea2 @ 0x000c6ea2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Copies a 12-byte table to the stack, updates bit flags in DAT_0003c4d5, and stores a
 *   computed value to DAT_0003c468.
 * summary:
 *   The function initializes a local array by copying 12 bytes from PTR_LAB_000fa138. It
 *   then manipulates bit flags in DAT_0003c4d5 based on the state of DAT_0003c035 and
 *   DAT_0003c3b8. Finally, it selects a value from the local array (or a default) and
 *   writes it to DAT_0003c468 if the value is not 0xff. No external functions are called.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void update_state_flags_and_value_000c6ea2(void)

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
    *(undefined4 *)((int)auStack_34 + iVar4) = *(undefined4 *)((int)&PTR_LAB_000fa138 + iVar4);
    iVar4 = iVar3;
  } while (bVar1 && iVar3 != 0);
  uVar2 = (uint)IO8(0x3c468);
  if ((BITS8(0x3c035).b3 == 0)) {
    if ((BITS8(0x3c4d5).b0 == 0)) {
      BITS8(0x3c4d5).b0 = 1;
      if (IO8(0x3c3b8) == '\0') {
        BITS8(0x3c4de).b7 = 1;
      }
      if (uVar2 == 0) {
        uVar2 = 6;
      }
      else {
        uVar2 = auStack_34[uVar2];
      }
    }
    IO8(0x3c4d5) = IO8(0x3c4d5) | 0x4e;
  }
  else {
    BITS8(0x3c4d5).b0 = 0;
  }
  if (uVar2 != 0xff) {
    IO8(0x3c468) = (byte)uVar2;
  }
  return;
}
