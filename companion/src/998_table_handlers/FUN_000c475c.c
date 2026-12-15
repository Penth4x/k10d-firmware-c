/* @k10d FUN_000c475c @ 0x000c475c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c475c(void)
{
  IO8(0x3c184) = IO8(0x3c184) | 0xc0;
  if (((BITS8(0x3c588).b1 == 0)) || ((BITS8(0x3c588).b7 == 0))) {
    if ((BITS8(0x3c588).b2 == 0)) {
      IO8(0x3c185) = IO8(0x3c185) | 0x20;
      IO8(0x3c187) = map_global_value_to_char();
    }
    else {
      set_flag_and_store_clamped_value();
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x40;
  }
  return;
}
