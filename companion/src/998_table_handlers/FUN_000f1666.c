/* @k10d FUN_000f1666 @ 0x000f1666
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1666(void)
{
  IO8(0x3c8c8) = IO8(0x3c284);
  return;
}
