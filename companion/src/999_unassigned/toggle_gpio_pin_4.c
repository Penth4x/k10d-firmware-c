/* @k10d toggle_gpio_pin_4 @ 0x000df4e8
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Sets a control byte and bit, waits for a status bit to toggle, then clears the bit and
 *   resets a counter.
 * summary:
 *   The function writes 4 to DAT_0003f362 and 0xe0 to DAT_0003f363, then sets three values
 *   to 0x180. It calls set_bit_1_and_5_in_three_flags and dispatch_three_subcalls with
 *   negative values, then FUN_000d5642(5). It polls DAT_00000005 until bit 2 (value 4) is
 *   set, then waits until it is cleared. Finally, it clears bit 7 of DAT_0000000a and calls
 *   dispatch_three_subcalls(0,0,0). The pattern suggests a hardware handshake or pin toggle
 *   operation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void toggle_gpio_pin_4(void)

{
  byte bVar1;
  
  IO8(0x3f362) = 4;
  IO8(0x3f363) = 0xe0;
  IO16(0x3c81a) = 0x180;
  IO16(0x3c81c) = 0x180;
  IO16(0x3c81e) = 0x180;
  set_bit_1_and_5_in_three_flags();
  dispatch_three_subcalls((int)-IO16(0x3c81a),(int)-IO16(0x3c81c),(int)-IO16(0x3c81e));
  FUN_000d5642(5);
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 0x80;
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) == 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0x5);
  while ((bVar1 & 4) != 0) {
    bVar1 = IO8(0x5);
  }
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 & 0x7f;
  dispatch_three_subcalls(0,0,0);
  return;
}
