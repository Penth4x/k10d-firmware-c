/* @k10d FUN_000ca9ae @ 0x000ca9ae
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca9ae(void)
{
  IO8(0x3c3f9) = IO8(0x3c284);
  IO8(0x3c3fa) = IO8(0x3c285);
  return;
}
