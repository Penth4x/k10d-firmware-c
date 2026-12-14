/* @k10d FUN_000cede6 @ 0x000cede6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cede6(void)
{
  if ((IO8(0x3c334) & 0x40) != 0) {
    FUN_000ce614();
    IO8(0x3c334) = IO8(0x3c334) & 0xbf;
    FUN_000d6252();
  }
  return;
}
