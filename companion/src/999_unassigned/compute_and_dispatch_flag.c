/* @k10d compute_and_dispatch_flag @ 0x000cd6de
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes a flag value based on several global state bits and passes it to a callee if
 *   non-zero.
 * summary:
 *   The function retrieves an initial value from check_and_update_flag_bits and modifies it
 *   based on the state of DAT_0003c330, DAT_0003c3c2, and DAT_0003c3b3. If specific bits in
 *   DAT_0003f283 and DAT_0003c12d are set, the value is forced to zero. If the final value
 *   is non-zero, it calls check_two_flag_bits_000ce7a6 (setting bit 7 of DAT_0003ce06 if
 *   that returns 0) and then calls update_status_flags_000ce11e with the computed value,
 *   returning the result of that call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t compute_and_dispatch_flag(void)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  
  uVar2 = check_and_update_flag_bits();
  if (((IO8(0x3c330) & 1) == 0) && ((IO8(0x3c330) & 4) == 0)) {
    if (IO8(0x3c3c2) == '\0') {
      bVar1 = IO8(0x1);
      uVar2 = uVar2 & ((bVar1 & 0xf) >> 3 | (uint)(IO8(0x3c3b3) != '\0'));
    }
    else {
      bVar1 = IO8(0x1);
      uVar2 = (bVar1 & 0xf) >> 3 | (uint)(IO8(0x3c3b3) != '\0');
    }
  }
  if (((IO8(0x3f283) & 8) != 0) && ((IO8(0x3c12d) & 8) != 0)) {
    uVar2 = 0;
  }
  uVar4 = 0;
  if (uVar2 != 0) {
    iVar3 = check_two_flag_bits_000ce7a6();
    if (iVar3 == 0) {
      IO8(0x3ce06) = IO8(0x3ce06) | 0x80;
    }
    uVar4 = update_status_flags_000ce11e(uVar2);
  }
  return uVar4;
}
