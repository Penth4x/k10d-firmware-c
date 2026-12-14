/* @k10d FUN_000f0b06 @ 0x000f0b06
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0b06(void)
{
  IO8(0x3c2ca) = (byte)(((IO8(0x3c1ec) & 0x1f) >> 4) << 7) | IO8(0x3c060) & 0xf;
  IO8(0x3c2cb) = IO8(0x3c065) & 0xf | IO8(0x3c064) << 4;
  IO8(0x3c2cc) = IO8(0x3c076);
  IO8(0x3c2cd) = IO8(0x3c062);
  IO8(0x3c2ce) = IO8(0x3c077);
  IO8(0x3c2cf) = IO8(0x3c063);
  return;
}
