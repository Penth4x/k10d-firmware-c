/* @k10d FUN_000c9748 @ 0x000c9748
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c9748(void)
{
  IO8(0x3c410) = IO8(0x3c410) | 1;
  IO8(0x3c398) = IO8(0x3c287);
  IO8(0x3c399) = IO8(0x3c288);
  IO8(0x3c39b) = IO8(0x3c28a);
  return;
}
