/* @k10d FUN_000f0df6 @ 0x000f0df6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0df6(void)
{
  IO16(0x3c2ca) = IO16(0x3f24c);
  IO16(0x3c2cc) = compute_signed_offset_value_000ce9ce();
  return;
}
