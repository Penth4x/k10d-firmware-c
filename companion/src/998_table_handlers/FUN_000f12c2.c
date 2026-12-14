/* @k10d FUN_000f12c2 @ 0x000f12c2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000f12c2(void)
{
  if ((IO8(0x3c33d) & 2) != 0) {
    FUN_000dbc14();
    IO8(0x3c33d) = IO8(0x3c33d) & 0xfd;
    FUN_000d6468();
  }
  return;
}
