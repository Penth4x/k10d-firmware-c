/* @k10d FUN_000f1132 @ 0x000f1132
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f1132(void)
{
  if ((IO8(0x3c339) & 0x40) != 0) {
    set_bit7_and_notify();
    IO8(0x3c339) = IO8(0x3c339) & 0xbf;
    FUN_000d630a();
  }
  return;
}
