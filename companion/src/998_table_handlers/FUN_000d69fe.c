/* @k10d FUN_000d69fe @ 0x000d69fe
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d69fe(void)
{
  IO8(0x3c335) = IO8(0x3c335) | 0x80;
  return;
}
