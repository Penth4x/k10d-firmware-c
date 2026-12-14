/* @k10d update_two_offset_values @ 0x000dc5ac
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes two deltas via divide_two_integers based on a threshold and adds them to two
 *   stored offsets.
 * summary:
 *   Selects one of three DAT_0003f3xx parameters based on whether DAT_0003c564 is below
 *   0x54, below 100, or above. Calls divide_two_integers twice with that parameter to
 *   produce values stored at DAT_0003c850 and DAT_0003c858. Computes differences against
 *   DAT_0003c828 and DAT_0003c82c, stores them at DAT_0003c830/834/880, and increments
 *   DAT_0003c854 and DAT_0003c85c by those differences.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_two_offset_values(void)

{
  if (IO8(0x3c564) < 100) {
    if (IO8(0x3c564) < 0x54) {
      IO32(0x3c850) = divide_two_integers(IO32(0x3c854),(int)IO16(0x3f3b4));
      IO32(0x3c858) = divide_two_integers(IO32(0x3c85c),(int)IO16(0x3f3b4));
    }
    else {
      IO32(0x3c850) = divide_two_integers(IO32(0x3c854),(int)IO16(0x3f3b2));
      IO32(0x3c858) = divide_two_integers(IO32(0x3c85c),(int)IO16(0x3f3b2));
    }
  }
  else {
    IO32(0x3c850) = divide_two_integers(IO32(0x3c854),(int)IO16(0x3f39e));
    IO32(0x3c858) = divide_two_integers(IO32(0x3c85c),(int)IO16(0x3f39e));
  }
  IO32(0x3c830) = IO32(0x3c828) - IO32(0x3c850);
  IO32(0x3c834) = IO32(0x3c82c) - IO32(0x3c858);
  IO32(0x3c880) = IO32(0x3c834);
  IO32(0x3c854) = IO32(0x3c854) + (IO32(0x3c828) - IO32(0x3c850));
  IO32(0x3c85c) = IO32(0x3c85c) + IO32(0x3c834);
  return;
}
