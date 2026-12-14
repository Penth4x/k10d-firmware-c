/* @k10d FUN_000e249c @ 0x000e249c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000e249c(void)
{
  undefined2 uVar1;
  
  poll_status_bit_sequence();
  uVar1 = IO16(0x3c21e);
  poll_status_bit_sequence();
  IO16(0x3c13c) = CONCAT11(IO8(0x3c13c),(signed char)IO16(0x3c21e));
  poll_status_bit_sequence();
  IO16(0x3c13c) = CONCAT11((signed char)IO16(0x3c21e),IO8(0x3c13d));
  dispatch_event_if_enabled_000e15b0(uVar1,IO16(0x3c13c),(uint32_t)&DAT_0003c13e);
  send_two_byte_and_word_sequence(uVar1,IO16(0x3c13c),(int)&DAT_0003c13e);
  IO16(0x3c21e) = (ushort)IO8(0x3c13f);
  FUN_000e9d46();
  IO16(0x3c21e) = (ushort)IO8(0x3c13e);
  FUN_000e9d46();
  return;
}
