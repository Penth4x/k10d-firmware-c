/* @k10d FUN_000e01a4 @ 0x000e01a4
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e01a4(void)
{
  check_and_set_state_flag_000e01b0();
  check_two_state_flags_and_act();
  clear_flag_and_set_bit_on_condition();
  return;
}
