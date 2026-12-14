/* @k10d FUN_000c4720 @ 0x000c4720
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c4720(void)
{
  IO8(0x3c185) = IO8(0x3c185) | 0x80;
  return;
}
