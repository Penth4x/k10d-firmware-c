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
    BITS8(0x3c330).b4 = 0;
  }
  else {
    if ((BITS8(0x3c330).b4 == 0)) {
      BITS8(0x3c038).b2 = 1;
    }
    BITS8(0x3c330).b4 = 1;
  }
  return;
}
