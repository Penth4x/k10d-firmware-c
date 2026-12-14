/* @k10d FUN_000c464e @ 0x000c464e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c464e(void)
{
  IO8(0x3c184) = IO8(0x3c184) & 0xdf;
  if (((IO8(0x3c588) & 2) != 0) && ((IO8(0x3c588) & 0x80) != 0)) {
    IO8(0x3c185) = IO8(0x3c185) | 0x40;
  }
  return;
}
