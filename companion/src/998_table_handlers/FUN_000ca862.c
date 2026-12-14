/* @k10d FUN_000ca862 @ 0x000ca862
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca862(void)
{
  IO8(0x3c41d) = IO8(0x3c41d) | 2;
  IO8(0x3c3ef) = IO8(0x3c284);
  process_state_flags_and_dispatch_000cb0c6();
  if (3 < IO8(0x3c3ef)) {
    IO8(0x3c41d) = IO8(0x3c41d) & 0xfd;
  }
  return;
}
