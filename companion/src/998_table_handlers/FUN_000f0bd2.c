/* @k10d FUN_000f0bd2 @ 0x000f0bd2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0bd2(void)
{
  IO8(0x3c2ca) = IO8(0x3c38c);
  IO8(0x3c2cb) = IO8(0x3c38d);
  IO8(0x3c2cc) = IO8(0x3c38e);
  IO8(0x3c2cd) = (signed char)IO16(0x3c6f0);
  IO16(0x3c2ce) = IO16(0x3c56c);
  IO16(0x3c2d0) = IO16(0x3c56e);
  IO8(0x3c2d2) = IO8(0x3c189);
  IO8(0x3c2d3) = IO8(0x3c18a);
  IO8(0x3c2d4) = IO8(0x3c191);
  return;
}
