/* @k10d FUN_000f11be @ 0x000f11be
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f11be(void)
{
  if ((BITS8(0x3c338).b2 != 0)) {
    FUN_000f1a96();
    IO8(0x3c338) = IO8(0x3c338) & 0xfb;
    FUN_000d6342();
  }
  return;
}
