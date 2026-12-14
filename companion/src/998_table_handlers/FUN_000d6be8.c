/* @k10d FUN_000d6be8 @ 0x000d6be8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6be8(void)
{
  IO8(0x3c33d) = IO8(0x3c33d) | 0x80;
  return;
}
