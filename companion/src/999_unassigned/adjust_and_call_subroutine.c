/* @k10d adjust_and_call_subroutine @ 0x000cdf92
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calculates a signed difference between two globals, adjusts it if negative, and passes
 *   it to a callee.
 * summary:
 *   The function reads two 32-bit globals, _DAT_000000d8 and _DAT_000000e8. It computes a
 *   value based on the upper 16 bits of the first and the second, checking if it is a non-
 *   zero negative value. If so, it adds 32000 to the value, clears the upper byte of the
 *   second global, and calls accumulate_and_flush_counters with the adjusted value. The
 *   specific meaning of the globals and the callee is unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void adjust_and_call_subroutine(void)

{
  ushort uVar1;
  uint uVar2;
  uint uVar3;
  
  uVar1 = IO16(0xd8);
  uVar3 = uVar1 & 0xff00;
  uVar1 = IO16(0xe8);
  uVar2 = uVar3 - uVar1;
  if ((uVar2 < 0xffffff00) && (uVar2 != 0)) {
    if ((int)uVar2 < 0) {
      uVar2 = uVar2 + 32000;
    }
    if (32000 < uVar3) {
      uVar3 = uVar3 - 32000;
    }
    IO16(0xe8) = (short)uVar3;
    accumulate_and_flush_counters(uVar2);
  }
  return;
}
