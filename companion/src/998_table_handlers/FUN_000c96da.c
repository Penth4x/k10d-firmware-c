/* @k10d FUN_000c96da @ 0x000c96da
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c96da(void)
{
  IO8(0x3c390) = IO8(0x3c284);
  IO8(0x3c391) = IO8(0x3c285);
  IO8(0x3c392) = IO8(0x3c286);
  IO8(0x3c393) = IO8(0x3c287);
  IO8(0x3c394) = IO8(0x3c288);
  if ((IO8(0x3c287) & 0x20) == 0) {
    BITS8(0x3c4dd).b7 = 0;
  }
  else {
    BITS8(0x3c4dd).b7 = 1;
  }
  return;
}
