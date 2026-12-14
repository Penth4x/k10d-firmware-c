/* @k10d companion_interrupt_45 @ 0x000e767a
 * Interrupt handler, vector 45.
 * Recovered from stock: Ghidra folded this entry into the preceding function and emitted no C.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

__interrupt void companion_interrupt_45(void)
{
  BITS8(0xf5).b0 = 0;
  IO8(0x3c04a) = IO8(0xfe) & 0x3f;
  IO8(0x3c049) = IO8(0xfd) & 0x3f;
  IO8(0x3c048) = IO8(0xfc) & 0x1f;
  if ((int)IO8(0x3c072) <= (int)IO8(0x3c048) &&
      (int)IO8(0x3c073) <= (int)IO8(0x3c049) &&
      (int)IO8(0x3c074) <= (int)IO8(0x3c04a)) {
    clear_status_flag_bits_000e63c2();
  }
  BITS8(0xf6).b6 = 0;
  BITS8(0xf6).b4 = 0;
  BITS8(0xf6).b2 = 0;
  BITS8(0xf6).b0 = 0;
  BITS8(0xf5).b0 = 1;
}
