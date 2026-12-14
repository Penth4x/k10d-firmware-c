/* @k10d FUN_000f6a6e @ 0x000f6a6e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint FUN_000f6a6e(void)
{
  return (IO8(0x3c4dd) & 7) >> 2;
}
