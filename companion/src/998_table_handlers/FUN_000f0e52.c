/* @k10d FUN_000f0e52 @ 0x000f0e52
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0e52(void)
{
  update_status_byte_from_flags();
  IO8(0x3f569) = (BITS8(0x3c037).b2 == 0);
  IO8(0x3c2ca) = IO8(0x3f568);
  IO8(0x3c2cb) = IO8(0x3f569);
  IO8(0x3c2cc) = IO8(0x3f56a);
  IO8(0x3c2cd) = IO8(0x3f56b);
  return;
}
