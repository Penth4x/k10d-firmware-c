/* @k10d FUN_000f0802 @ 0x000f0802
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f0802(void)
{
  if ((IO8(0x3c022) & 0x40) != 0) {
    IO8(0x3c066) = IO8(0x3c066) & 0xfb;
  }
  if ((IO8(0x3c330) & 2) != 0) {
    IO8(0x3c066) = IO8(0x3c066) & 0xf7;
  }
  IO8(0x3c2ca) = IO8(0x3c030);
  IO8(0x3c2cb) = IO8(0x3c080) & 0xf | IO8(0x3c4a3) << 4;
  IO8(0x3c2cc) = IO8(0x3c000);
  IO8(0x3c2cd) = IO8(0x3c035);
  IO8(0x3c2ce) = IO8(0x3c036);
  IO8(0x3c2cf) = IO8(0x3c037);
  IO8(0x3c2d0) = IO8(0x3c003) & 0xf0 | (byte)(((IO8(0x3c066) & 0xf) >> 3) << 2) |
                 (byte)(((IO8(0x3c066) & 7) >> 2) << 1) | IO8(0x3c129) & 1;
  IO8(0x3c2d1) = IO8(0x3c070);
  IO8(0x3c2d2) = IO8(0x3c071);
  return;
}
