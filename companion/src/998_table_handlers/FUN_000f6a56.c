/* @k10d FUN_000f6a56 @ 0x000f6a56
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

byte FUN_000f6a56(void)
{
  return IO8(0x3c4dd) & 1;
}
