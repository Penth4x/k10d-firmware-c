/* @k10d FUN_000e2574 @ 0x000e2574
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e2574(void)
{
  poll_status_bit_sequence();
  lens_handler_0e016a((int)IO16(0x3c21e));
  return;
}
