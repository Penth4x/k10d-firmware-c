/* @k10d FUN_000f0dba @ 0x000f0dba
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0dba(void)
{
  IO8(0x3c2ca) = compute_clamped_offset_value_000ce91c();
  return;
}
