/* @k10d FUN_000caa5e @ 0x000caa5e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000caa5e(void)
{
  IO8(0x3c408) = IO8(0x3c284);
  IO8(0x3c409) = IO8(0x3c285);
  return;
}
