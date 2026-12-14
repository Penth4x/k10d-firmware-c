/* @k10d set_state_flags_and_call_handler @ 0x000e171e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally sets multiple global state flags and calls busy_wait_on_mode_flag with
 *   argument 0x32.
 * summary:
 *   Checks three global conditions (DAT_0003c122, DAT_00000060, DAT_0003c127). If all pass,
 *   it sets bit 6 of bRam00000000, writes specific values to DAT_00000063, DAT_00000062,
 *   DAT_00000060, and DAT_00000420, and sets bit 0 and 1 of DAT_00000400. It conditionally
 *   sets _DAT_00000064 based on DAT_00000484, sets DAT_00000067 to 2, and finally calls
 *   busy_wait_on_mode_flag(0x32).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void set_state_flags_and_call_handler(void)

{
  byte bVar1;
  
  if (((IO8(0x3c122) != '\0') && (bVar1 = IO8(0x60), (bVar1 & 8) == 0)) &&
     ((IO8(0x3c127) & 0x20) != 0)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x40;
    IO8(0x67) = 0;
    IO8(0x63) = 0xb2;
    IO8(0x62) = 0x11;
    IO8(0x60) = 4;
    bVar1 = IO8(0x400);
    IO8(0x400) = bVar1 | 1;
    bVar1 = IO8(0x400);
    IO8(0x400) = bVar1 | 2;
    bVar1 = IO8(0x400);
    IO8(0x400) = bVar1 | 4;
    bVar1 = IO8(0x484);
    if ((bVar1 & 3) == 2) {
      IO16(0x64) = 0x1f;
    }
    else {
      IO16(0x64) = 3;
    }
    IO8(0x420) = 6;
    IO8(0x67) = 2;
    busy_wait_on_mode_flag(0x32);
  }
  return;
}
