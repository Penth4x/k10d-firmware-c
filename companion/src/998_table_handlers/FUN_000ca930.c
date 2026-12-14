/* @k10d FUN_000ca930 @ 0x000ca930
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca930(void)
{
  IO8(0x3c3f2) = IO8(0x3c284);
  IO8(0x3c3f0) = IO8(0x3c285);
  IO8(0x3c3f1) = IO8(0x3c286);
  return;
}
