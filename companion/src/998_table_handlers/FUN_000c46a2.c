/* @k10d FUN_000c46a2 @ 0x000c46a2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c46a2(void)
{
  BITS8(0x3c184).b5 = 0;
  if (((BITS8(0x3c588).b1 == 0)) || ((BITS8(0x3c588).b7 == 0))) {
    if ((BITS8(0x3c588).b2 != 0)) {
      set_flag_and_store_clamped_value();
      IO8(0x3c185) = IO8(0x3c185) | 0xc;
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x4c;
  }
  return;
}
