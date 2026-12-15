/* @k10d FUN_000f11de @ 0x000f11de
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f11de(void)
{
  if ((BITS8(0x3c338).b3 != 0)) {
    clear_state_block();
    IO8(0x3c338) = IO8(0x3c338) & 0xf7;
    FUN_000d6350();
  }
  return;
}
