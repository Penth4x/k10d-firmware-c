/* @k10d FUN_000f6a62 @ 0x000f6a62
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint FUN_000f6a62(void)
{
  return (IO8(0x3c4dd) & 3) >> 1;
}
