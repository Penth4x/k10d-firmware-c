/* @k10d FUN_000f1404 @ 0x000f1404
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1404(void)
{
  IO16(0x3c2ca) = IO16(0x3c814);
  IO16(0x3c2cc) = IO16(0x3c816);
  IO16(0x3c2ce) = IO16(0x3c818);
  IO16(0x3c2d0) = IO16(0x3c810);
  IO16(0x3c2d2) = IO16(0x3c812);
  return;
}
