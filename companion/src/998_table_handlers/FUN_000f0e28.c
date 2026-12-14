/* @k10d FUN_000f0e28 @ 0x000f0e28
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0e28(void)
{
  IO8(0x3c2ca) = IO8(0x3c075);
  IO8(0x3c2cb) = IO8(0x3c081);
  IO8(0x3c2cc) = 0;
  IO8(0x3c2cd) = 0;
  IO8(0x3c2ce) = 0;
  return;
}
