/* @k10d FUN_000c46a2 @ 0x000c46a2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c46a2(void)
{
  IO8(0x3c184) = IO8(0x3c184) & 0xdf;
  if (((IO8(0x3c588) & 2) == 0) || ((IO8(0x3c588) & 0x80) == 0)) {
    if ((IO8(0x3c588) & 4) != 0) {
      set_flag_and_store_clamped_value();
      IO8(0x3c185) = IO8(0x3c185) | 0xc;
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x4c;
  }
  return;
}
