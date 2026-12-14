/* @k10d FUN_000cab0c @ 0x000cab0c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000cab0c(void)
{
  IO8(0x3c40e) = IO8(0x3c284);
  return;
}
