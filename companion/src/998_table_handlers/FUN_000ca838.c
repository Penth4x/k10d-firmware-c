/* @k10d FUN_000ca838 @ 0x000ca838
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ca838(void)
{
  byte bVar1;
  
  IO8(0x3c3ee) = IO8(0x3c284);
  if ((0x15 < IO8(0x3c284)) || ((bVar1 = IO8(0x3c41d) | 1, 3 < IO8(0x3c284) && (IO8(0x3c284) < 10)))
     ) {
    bVar1 = IO8(0x3c41d) & 0xfe;
  }
  IO8(0x3c41d) = bVar1;
  return;
}
