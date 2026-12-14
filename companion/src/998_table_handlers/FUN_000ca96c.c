/* @k10d FUN_000ca96c @ 0x000ca96c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca96c(void)
{
  IO8(0x3c3f4) = IO8(0x3c284);
  IO8(0x3c3f5) = IO8(0x3c285);
  return;
}
