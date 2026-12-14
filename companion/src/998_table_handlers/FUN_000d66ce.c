/* @k10d FUN_000d66ce @ 0x000d66ce
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d66ce(void)
{
  IO8(0x3c330) = IO8(0x3c330) | 2;
  IO8(0x3c06e) = IO8(0x3c06e) & 0xf8;
  return;
}
