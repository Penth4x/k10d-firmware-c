/* @k10d FUN_000c472e @ 0x000c472e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c472e(void)
{
  IO8(0x3c184) = IO8(0x3c184) & 0xdf | 0x80;
  if (((BITS8(0x3c588).b1 == 0)) || ((BITS8(0x3c588).b7 == 0))) {
    if ((BITS8(0x3c588).b2 != 0)) {
      set_flag_and_store_clamped_value();
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x44;
  }
  return;
}
