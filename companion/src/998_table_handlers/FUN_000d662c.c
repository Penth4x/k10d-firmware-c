/* @k10d FUN_000d662c @ 0x000d662c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d662c(void)
{
  if (IO8(0x3c284) == '\0') {
    BITS8(0x3c330).b5 = 0;
  }
  else {
    BITS8(0x3c330).b5 = 1;
  }
  return;
}
