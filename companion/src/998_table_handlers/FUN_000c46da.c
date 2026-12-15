/* @k10d FUN_000c46da @ 0x000c46da
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c46da(void)
{
  BITS8(0x3c184).b6 = 1;
  if (((BITS8(0x3c588).b1 == 0)) || ((BITS8(0x3c588).b7 == 0))) {
    if ((BITS8(0x3c588).b2 == 0)) {
      IO8(0x3c185) = IO8(0x3c185) | 0x20;
      IO8(0x3c187) = map_global_value_to_char();
    }
    else {
      IO8(0x3c185) = IO8(0x3c185) | 0x60;
      clamp_and_store_byte_000c4898();
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x40;
  }
  return;
}
