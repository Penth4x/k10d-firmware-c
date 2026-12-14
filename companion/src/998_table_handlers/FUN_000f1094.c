/* @k10d FUN_000f1094 @ 0x000f1094
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1094(void)
{
  if ((IO8(0x3c339) & 4) != 0) {
    dispatch_three_subcalls(0,0,0);
    IO8(0x3c339) = IO8(0x3c339) & 0xfb;
    FUN_000d62de();
  }
  return;
}
