/* @k10d FUN_000cab28 @ 0x000cab28
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cab28(void)
{
  IO8(0x3c3ca) = IO8(0x3c284);
  return;
}
