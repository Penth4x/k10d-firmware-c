/* @k10d FUN_000cedc6 @ 0x000cedc6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cedc6(void)
{
  if ((IO8(0x3c334) & 0x20) != 0) {
    FUN_000ce602();
    IO8(0x3c334) = IO8(0x3c334) & 0xdf;
    FUN_000d6248();
  }
  return;
}
