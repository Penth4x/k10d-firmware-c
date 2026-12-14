/* @k10d FUN_000d6762 @ 0x000d6762
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6762(void)
{
  IO32(0x3c324) = (uint)IO16(0x3c284);
  IO16(0x3c328) = IO16(0x3c286);
  return;
}
