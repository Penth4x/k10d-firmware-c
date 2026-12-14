/* @k10d FUN_000caa46 @ 0x000caa46
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000caa46(void)
{
  IO8(0x3c406) = IO8(0x3c284);
  IO8(0x3c407) = IO8(0x3c285);
  return;
}
