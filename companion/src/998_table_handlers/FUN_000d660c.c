/* @k10d FUN_000d660c @ 0x000d660c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d660c(void)
{
  if (IO8(0x3c284) == '\0') {
    IO8(0x3c330) = IO8(0x3c330) & 0xef;
  }
  else {
    if ((IO8(0x3c330) & 0x10) == 0) {
      IO8(0x3c038) = IO8(0x3c038) | 4;
    }
    IO8(0x3c330) = IO8(0x3c330) | 0x10;
  }
  return;
}
