/* @k10d FUN_000c9772 @ 0x000c9772
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9772(void)
{
  IO8(0x3c39c) = IO8(0x3c284);
  IO8(0x3c39d) = IO8(0x3c285);
  IO8(0x3c39e) = IO8(0x3c286);
  IO8(0x3c39f) = IO8(0x3c287);
  IO8(0x3c3a0) = IO8(0x3c288);
  return;
}
