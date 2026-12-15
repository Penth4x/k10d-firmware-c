/* @k10d FUN_000f119e @ 0x000f119e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f119e(void)
{
  if ((BITS8(0x3c338).b1 != 0)) {
    FUN_000f19be();
    IO8(0x3c338) = IO8(0x3c338) & 0xfd;
    FUN_000d6334();
  }
  return;
}
