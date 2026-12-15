/* @k10d FUN_000d6642 @ 0x000d6642
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000d6642(void)
{
  BITS8(0x3c331).b0 = 1;
  clear_two_flag_bits_and_call_helpers();
  BITS8(0x3c32c).b1 = 1;
  return;
}
