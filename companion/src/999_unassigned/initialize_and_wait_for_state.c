/* @k10d initialize_and_wait_for_state @ 0x000edef8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Initializes a 1024-entry buffer, counts valid entries, and waits for a specific bit in
 *   a status register.
 * summary:
 *   The function first clears a counter and a flag bit in a global variable. It then
 *   iterates 1024 times, calling check_and_run_two_routines with an incrementing index and
 *   a constant value 0xa55a. It performs a second 1024-iteration loop, calling FUN_000e9fd2
 *   and incrementing a counter if the result is not -0x5aa6. Finally, it calls
 *   toggle_bit7_with_delay five times, sets bit 7 of DAT_0000000a, and enters two busy-wait
 *   loops polling bit 2 of DAT_00000005 while calling toggle_bit7_with_delay, finally
 *   clearing bit 7 of DAT_0000000a.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void initialize_and_wait_for_state(void)

{
  byte bVar1;
  
  IO16(0x3c1e8) = 0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0x7f;
  IO16(0x3c21a) = 0;
  do {
    check_and_run_two_routines(IO16(0x3c21a),0xa55a);
    IO16(0x3c21a) = IO16(0x3c21a) + 1;
  } while (IO16(0x3c21a) < 0x400);
  IO16(0x3c21a) = 0;
  do {
    IO16(0x3c21e) = FUN_000e9fd2(IO16(0x3c21a));
    if (IO16(0x3c21e) != 0xa55a) {
      IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
    }
    IO16(0x3c21a) = IO16(0x3c21a) + 1;
  } while (IO16(0x3c21a) < 0x400);
  bVar1 = 0;
  do {
    toggle_bit7_with_delay();
    bVar1 = bVar1 + 1;
  } while (bVar1 < 5);
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 0x80;
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) == 0) {
    toggle_bit7_with_delay();
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) != 0) {
    toggle_bit7_with_delay();
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0x7f;
  return;
}
