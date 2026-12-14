/* @k10d FUN_000c466e @ 0x000c466e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000c466e(void)
{
  IO8(0x3c184) = IO8(0x3c184) | 0x20;
  if (((IO8(0x3c588) & 2) == 0) || ((IO8(0x3c588) & 0x80) == 0)) {
    if ((IO8(0x3c588) & 4) != 0) {
      IO8(0x3c185) = IO8(0x3c185) | 100;
      clamp_and_store_byte_000c4898();
    }
  }
  else {
    IO8(0x3c185) = IO8(0x3c185) | 0x44;
  }
  return;
}
