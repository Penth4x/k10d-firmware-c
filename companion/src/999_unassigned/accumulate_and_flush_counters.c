/* @k10d accumulate_and_flush_counters @ 0x000cdec0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Accumulates a 16-bit input into several byte/short counters, conditionally flushes one
 *   via a callee, and returns the high byte.
 * summary:
 *   Adds the low byte of param_1 to _DAT_0003ce7a; if two flag bits are clear, calls
 *   update_state_flags_and_status_byte with the accumulated value shifted left by 2 and
 *   resets it. Adds the high byte (param_1 >> 8) to _DAT_0003ce7c (gated by DAT_0003f55e
 *   bit 5) and unconditionally to _DAT_0003ce18. Depending on bits in DAT_0003ce01, either
 *   decrements DAT_0003ce21 (clamped to 0, possibly calling FUN_000cc6d6) or increments
 *   _DAT_0003ce22. Also decrements DAT_0003ce17 if DAT_0003ce08 bit 1 is set. Returns the
 *   high byte of param_1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint accumulate_and_flush_counters(uint param_1)

{
  short sVar1;
  int iVar2;
  
  IO16(0x3ce7a) = IO16(0x3ce7a) + (short)param_1;
  if (((BITS8(0x3ce7e).b0 == 0)) && ((BITS8(0x3ce09).b6 == 0))) {
    update_state_flags_and_status_byte((uint)IO16(0x3ce7a) << 2);
    IO16(0x3ce7a) = 0;
  }
  sVar1 = (short)(param_1 >> 8);
  if ((BITS8(0x3f55e).b5 == 0)) {
    IO16(0x3ce7c) = 0;
  }
  else {
    IO16(0x3ce7c) = IO16(0x3ce7c) + sVar1;
  }
  param_1 = param_1 >> 8;
  IO16(0x3ce18) = IO16(0x3ce18) + sVar1;
  if ((IO8(0x3ce01) & 1) == 0) {
    if ((IO8(0x3ce01) & 2) != 0) {
      iVar2 = IO8(0x3ce21) - param_1;
      if ((((iVar2 < 1) && (iVar2 = 0, (BITS8(0x3ce06).b0 == 0))) && ((BITS8(0x3ce05).b0 == 0))) &&
         ((BITS8(0x3ce07).b3 == 0))) {
        sm_update_state_counters();
      }
      IO8(0x3ce21) = (byte)iVar2;
    }
  }
  else {
    IO16(0x3ce22) = IO16(0x3ce22) + sVar1;
  }
  if ((BITS8(0x3ce08).b1 != 0)) {
    iVar2 = IO8(0x3ce17) - param_1;
    if (iVar2 < 0) {
      iVar2 = 0;
    }
    IO8(0x3ce17) = (byte)iVar2;
  }
  return param_1;
}
