/* @k10d FUN_000f186c @ 0x000f186c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f186c(void)
{
  IO8(0x3f548) = IO8(0x3c284);
  IO8(0x3f549) = IO8(0x3c285);
  IO8(0x3f54a) = IO8(0x3c286);
  return;
}
