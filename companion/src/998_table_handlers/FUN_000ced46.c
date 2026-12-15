/* @k10d FUN_000ced46 @ 0x000ced46
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ced46(void)
{
  if ((BITS8(0x3c334).b1 != 0)) {
    reset_state_and_dispatch();
    IO8(0x3c334) = IO8(0x3c334) & 0xfd;
    FUN_000d6220();
  }
  return;
}
