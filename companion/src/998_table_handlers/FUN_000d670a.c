/* @k10d FUN_000d670a @ 0x000d670a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d670a(void)
{
  IO8(0x3c330) = IO8(0x3c330) | 0x40;
  return;
}
