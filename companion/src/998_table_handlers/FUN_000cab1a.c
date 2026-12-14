/* @k10d FUN_000cab1a @ 0x000cab1a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cab1a(void)
{
  IO8(0x3c40f) = IO8(0x3c284);
  return;
}
