/* @k10d FUN_000e23b0 @ 0x000e23b0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e23b0(void)
{
  poll_status_bit_sequence();
  dispatch_event_if_enabled_000e1470(IO16(0x3c21e));
  check_key_enabled_and_dispatch(IO16(0x3c21e));
  return;
}
