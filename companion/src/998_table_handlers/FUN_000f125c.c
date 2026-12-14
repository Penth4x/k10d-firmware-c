/* @k10d FUN_000f125c @ 0x000f125c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f125c(void)
{
  if ((IO8(0x3c338) & 0x40) != 0) {
    FUN_000f1d0c();
    IO8(0x3c338) = IO8(0x3c338) & 0xbf;
    FUN_000d637a();
  }
  return;
}
