/* @k10d FUN_000f117e @ 0x000f117e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f117e(void)
{
  if ((BITS8(0x3c338).b0 != 0)) {
    iterate_over_counted_items();
    IO8(0x3c338) = IO8(0x3c338) & 0xfe;
    FUN_000d6326();
  }
  return;
}
