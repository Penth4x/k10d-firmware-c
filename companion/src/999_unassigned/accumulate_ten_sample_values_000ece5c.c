/* @k10d accumulate_ten_sample_values_000ece5c @ 0x000ece5c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads ten 16-bit values from a memory-mapped register, sums them, and passes the total
 *   to a helper function.
 * summary:
 *   The function sets a flag in DAT_0000042c and initializes a counter. It loops ten times,
 *   waiting for bit 6 of DAT_00000079 to be set, then reads the 16-bit value from
 *   DAT_00000081 and adds it to a running sum. Finally, it calls divide_two_integers with
 *   the sum and the count (10).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void accumulate_ten_sample_values_000ece5c(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x42c);
  IO8(0x42c) = bVar1 | 4;
  IO16(0x7a) = 0x8223;
  IO16(0x3c210) = 0;
  IO8(0x3c20f) = 0;
  do {
    IO16(0x78) = 0x2200;
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 | 0x80;
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 | 2;
    bVar1 = IO8(0x79);
    while ((bVar1 & 0x40) == 0) {
      bVar1 = IO8(0x79);
    }
    bVar1 = IO8(0x79);
    IO8(0x79) = bVar1 & 0xfd;
    bVar1 = IO8(0x81);
    IO16(0x3c212) = (ushort)bVar1;
    IO16(0x3c210) = IO16(0x3c210) + IO16(0x3c212);
    IO8(0x3c20f) = IO8(0x3c20f) + 1;
  } while (IO8(0x3c20f) < 10);
  IO16(0x3c210) = divide_two_integers(IO16(0x3c210),10);
  return;
}
