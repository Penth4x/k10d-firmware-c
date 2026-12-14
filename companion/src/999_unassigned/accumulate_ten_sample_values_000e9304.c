/* @k10d accumulate_ten_sample_values_000e9304 @ 0x000e9304
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads ten values from a sequence of MMIO registers and passes their sum to a post-
 *   processing function.
 * summary:
 *   The function loops 10 times, selecting one of five register groups based on the value
 *   in _DAT_0003c21e. For each iteration, it waits for a specific status bit (0x40) to be
 *   set in a control register, clears a data register, and adds the value from a
 *   corresponding data register to an accumulator (_DAT_0003c210). After the loop, it calls
 *   divide_two_integers with the accumulated sum and the count 10, storing the result back
 *   into _DAT_0003c210. It also initializes several local variables and clears DAT_0000042c
 *   at the end.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void accumulate_ten_sample_values_000e9304(void)

{
  byte bVar1;
  short sVar2;
  byte bVar3;
  
  IO16(0x3c210) = 0;
  IO16(0x7a) = 0x8223;
  IO16(0x86) = 0x8223;
  bVar3 = 0;
  do {
    if (IO16(0x3c21e) == 0) {
      IO16(0x78) = 0x200;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 0x80;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 2;
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      IO16(0x78) = 0x200;
      sVar2 = IO16(0x7c);
      IO16(0x3c210) = sVar2 + IO16(0x3c210);
    }
    else if (IO16(0x3c21e) == 1) {
      IO16(0x78) = 0x1200;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 0x80;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 2;
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      IO16(0x78) = 0x1200;
      sVar2 = IO16(0x7e);
      IO16(0x3c210) = sVar2 + IO16(0x3c210);
    }
    else if (IO16(0x3c21e) == 2) {
      IO16(0x78) = 0x2200;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 0x80;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 2;
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      IO16(0x78) = 0x2200;
      sVar2 = IO16(0x80);
      IO16(0x3c210) = sVar2 + IO16(0x3c210);
    }
    else if (IO16(0x3c21e) == 3) {
      IO16(0x78) = 0x3200;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 0x80;
      bVar1 = IO8(0x79);
      IO8(0x79) = bVar1 | 2;
      bVar1 = IO8(0x79);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x79);
      }
      IO16(0x78) = 0x3200;
      sVar2 = IO16(0x82);
      IO16(0x3c210) = sVar2 + IO16(0x3c210);
    }
    else if (IO16(0x3c21e) == 4) {
      IO16(0x84) = 0x200;
      bVar1 = IO8(0x85);
      IO8(0x85) = bVar1 | 0x80;
      bVar1 = IO8(0x85);
      IO8(0x85) = bVar1 | 2;
      bVar1 = IO8(0x85);
      while ((bVar1 & 0x40) == 0) {
        bVar1 = IO8(0x85);
      }
      IO16(0x84) = 0x200;
      bVar1 = IO8(0x89);
      IO16(0x3c210) = (ushort)bVar1 + IO16(0x3c210);
    }
    bVar3 = bVar3 + 1;
  } while (bVar3 < 10);
  IO16(0x3c210) = divide_two_integers(IO16(0x3c210),10);
  IO8(0x42c) = 0;
  return;
}
