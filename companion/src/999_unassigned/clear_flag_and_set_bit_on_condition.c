/* @k10d clear_flag_and_set_bit_on_condition @ 0x000e0202
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 5 of DAT_00000403 and sets bit 4 of DAT_00000503 when two specific bits in
 *   DAT_0003c126 and DAT_0003c143 are set.
 * summary:
 *   The function checks if bit 5 of DAT_0003c126 and bit 6 of DAT_0003c143 are both set. If
 *   so, it clears bit 5 of DAT_00000403 and sets bit 4 of DAT_00000503. It then checks bit
 *   1 of DAT_00000008; if set, it sets bit 7 of DAT_0003c130 and calls
 *   update_status_byte_and_send_000e1af0. The roles of the DAT globals are unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void clear_flag_and_set_bit_on_condition(void)

{
  byte bVar1;
  
  if (((IO8(0x3c126) & 0x20) != 0) && ((IO8(0x3c143) & 0x40) != 0)) {
    bVar1 = IO8(0x403);
    IO8(0x403) = bVar1 & 0xef;
    bVar1 = IO8(0x503);
    IO8(0x503) = bVar1 | 0x10;
    bVar1 = IO8(0x8);
    if ((bVar1 & 2) != 0) {
      IO8(0x3c130) = IO8(0x3c130) | 0x80;
      update_status_byte_and_send_000e1af0();
    }
  }
  return;
}
