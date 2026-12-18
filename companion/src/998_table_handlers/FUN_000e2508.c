/* @k10d FUN_000e2508 @ 0x000e2508
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e2508(void)
{
  undefined2 uVar1;
  
  poll_status_bit_sequence();
  uVar1 = IO16(0x3c21e);
  poll_status_bit_sequence();
  IO16(0x3c13c) = CONCAT11(IO8(0x3c13c),(signed char)IO16(0x3c21e));
  poll_status_bit_sequence();
  IO16(0x3c13c) = CONCAT11((signed char)IO16(0x3c21e),IO8(0x3c13d));
  poll_status_bit_sequence();
  IO8(0x3c13f) = (undefined1)IO16(0x3c21e);
  poll_status_bit_sequence();
  IO8(0x3c13e) = (undefined1)IO16(0x3c21e);
  dispatch_event_if_enabled_000e160e(uVar1,IO16(0x3c13c),(uint32_t)&DAT_0003c13e);
  send_two_bytes_if_flag_set(uVar1,IO16(0x3c13c),(volatile void *)&DAT_0003c13e);
  return;
}
