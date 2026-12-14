/* @k10d FUN_000c46da @ 0x000c46da
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c46da(void)
{
  IO8(0x3c184) = IO8(0x3c184) | 0x40;
  if (((IO8(0x3c588) & 2) == 0) || ((IO8(0x3c588) & 0x80) == 0)) {
    if ((IO8(0x3c588) & 4) == 0) {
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
