/* @k10d FUN_000f10e6 @ 0x000f10e6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f10e6(void)
{
  if ((IO8(0x3c339) & 0x10) != 0) {
    run_two_phase_loop();
    IO8(0x3c339) = IO8(0x3c339) & 0xef;
    FUN_000d62f2();
  }
  return;
}
