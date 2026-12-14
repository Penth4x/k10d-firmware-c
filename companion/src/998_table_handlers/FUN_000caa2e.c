/* @k10d FUN_000caa2e @ 0x000caa2e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000caa2e(void)
{
  IO8(0x3c404) = IO8(0x3c284);
  IO8(0x3c405) = IO8(0x3c285);
  return;
}
