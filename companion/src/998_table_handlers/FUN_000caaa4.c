/* @k10d FUN_000caaa4 @ 0x000caaa4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000caaa4(void)
{
  IO8(0x3c41d) = IO8(0x3c41d) | 0x10;
  IO8(0x3c40a) = (signed char)IO16(0x3c284);
  IO16(0x3f1be) = IO16(0x3f1be) + IO8(0x3c40a);
  check_and_run_two_routines(0x2df,IO16(0x3f1be));
  IO8(0x3c41d) = IO8(0x3c41d) & 0xef;
  return;
}
