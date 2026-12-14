/* @k10d FUN_000c9722 @ 0x000c9722
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9722(void)
{
  IO8(0x3c395) = IO8(0x3c284);
  IO8(0x3c396) = IO8(0x3c285);
  if ((IO8(0x3c285) & 0x40) != 0) {
    IO8(0x3c4dd) = IO8(0x3c4dd) | 4;
  }
  return;
}
