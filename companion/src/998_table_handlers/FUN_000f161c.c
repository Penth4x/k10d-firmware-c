/* @k10d FUN_000f161c @ 0x000f161c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f161c(void)
{
  IO16(0x3f382) = IO16(0x3c284);
  IO16(0x3f380) = IO16(0x3c286);
  IO16(0x3f386) = IO16(0x3c288);
  IO16(0x3f384) = IO16(0x3c28a);
  IO16(0x3c808) = IO16(0x3c28e);
  IO16(0x3f364) = IO16(0x3c290);
  IO16(0x3f366) = IO16(0x3c292);
  return;
}
