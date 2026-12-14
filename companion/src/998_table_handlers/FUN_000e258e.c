/* @k10d FUN_000e258e @ 0x000e258e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e258e(void)
{
  poll_status_bit_sequence();
  if (IO16(0x3c21e) == 0) {
    clear_bit2_and_bit7_flags();
  }
  else {
    wait_for_flag_with_timeout_000e22da();
  }
  return;
}
