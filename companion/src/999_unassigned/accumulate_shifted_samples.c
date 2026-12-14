/* @k10d accumulate_shifted_samples @ 0x000d40d2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Accumulates a variable number of 16-bit samples from a rotating buffer and right-shifts
 *   the sum.
 * summary:
 *   The function checks several flag bits in DAT_0003cbef and DAT_0003c021. If a specific
 *   condition is met, it calls clear_six_word_globals_000d41b0. It then extracts a shift
 *   amount from DAT_0003f258, rotates a 4-slot buffer of 16-bit values (DAT_0003cc80-0x86),
 *   and sums a number of slots determined by the shift amount. The sum is right-shifted by
 *   the shift amount and stored in DAT_0003cbf0. This pattern is characteristic of a moving
 *   average or low-pass filter implementation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void accumulate_shifted_samples(void)

{
  byte bVar1;
  int iVar2;
  int iVar3;
  
  iVar3 = 0;
  if ((((IO8(0x3cbef) & 0x40) != 0) || ((IO8(0x3c021) & 1) != 0)) && (IO8(0x3cc90) != 0)) {
    clear_six_word_globals_000d41b0();
  }
  if ((((IO8(0x3c021) & 1) == 0) &&
      (bVar1 = (byte)(((uint)IO8(0x3f258) << 0x1a) >> 0x1e), IO8(0x3cc91) = bVar1, bVar1 != 0)) &&
     (bVar1 != 3)) {
    IO8(0x3cc91) = bVar1 << 1;
    if (IO8(0x3cc90) == 0) {
      IO16(0x3cc80) = IO16(0x3cbf0);
      IO16(0x3cc82) = IO16(0x3cbf0);
      IO16(0x3cc84) = IO16(0x3cbf0);
    }
    IO16(0x3cc86) = IO16(0x3cc84);
    IO16(0x3cc84) = IO16(0x3cc82);
    IO16(0x3cc82) = IO16(0x3cc80);
    IO16(0x3cc80) = IO16(0x3cbf0);
    if (IO8(0x3cc90) < 4) {
      IO8(0x3cc90) = IO8(0x3cc90) + 1;
    }
    if (bVar1 != 0) {
      iVar2 = 0;
      do {
        iVar3 = iVar3 + *(short *)(((uint8_t *)&DAT_0003cc80) + iVar2);
        iVar2 = iVar2 + 2;
      } while (iVar2 < (int)((uint)IO8(0x3cc91) * 2));
    }
    IO16(0x3cbf0) = (undefined2)(iVar3 >> bVar1);
  }
  return;
}
