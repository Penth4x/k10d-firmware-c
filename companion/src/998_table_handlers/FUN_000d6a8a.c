/* @k10d FUN_000d6a8a @ 0x000d6a8a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6a8a(void)
{
  BITS8(0x3c337).b7 = 1;
  IO8(0x3c083) = IO8(0x3c284);
  return;
}
