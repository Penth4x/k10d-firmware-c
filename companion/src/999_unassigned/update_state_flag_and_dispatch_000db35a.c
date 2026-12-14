/* @k10d update_state_flag_and_dispatch_000db35a @ 0x000db35a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a state byte based on multiple flag conditions and calls one of three handler
 *   functions.
 * summary:
 *   The function reads several global flag bytes (DAT_0003c036, DAT_0003c02f, DAT_0003c123,
 *   DAT_0003c395) and a state byte (DAT_0003c198). It modifies DAT_0003c193 by setting bit
 *   5 (0x20) under certain conditions. Depending on the combination of flags, it calls
 *   FUN_000db3cc, check_flag_and_call_helper_000db7e6, or FUN_000db802. It returns the
 *   value of bit 7 of DAT_0003c193.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

byte update_state_flag_and_dispatch_000db35a(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar2 = IO8(0x3c198);
  if ((IO8(0x3c036) & 1) == 0) {
    bVar1 = IO8(0x3c193) | 0x20;
    if ((((IO8(0x3c02f) & 1) == 0) && ((IO8(0x3c123) & 0x80) == 0)) && ((IO8(0x3c395) & 0x10) == 0))
    {
      if ((IO8(0x3c198) & 0x40) == 0) {
        IO8(0x3c198) = 0x40;
        IO8(0x3c193) = bVar1;
        FUN_000db3cc();
        bVar2 = IO8(0x3c198);
      }
      else if ((IO8(0x3c193) & 0x80) == 0) {
        IO8(0x3c193) = bVar1;
        if (((IO8(0x3c198) & 0x20) != 0) &&
           (bVar2 = IO8(0x3c198) & 0xdf, (IO8(0x3c198) & 0x10) == 0)) {
          IO8(0x3c198) = IO8(0x3c198) & 0xd0;
          FUN_000db3cc();
          bVar2 = IO8(0x3c198);
        }
      }
      else {
        IO8(0x3c193) = bVar1;
        FUN_000db3cc();
        bVar2 = IO8(0x3c198);
      }
    }
    else {
      IO8(0x3c193) = bVar1;
      check_flag_and_call_helper_000db7e6();
      bVar2 = IO8(0x3c198);
    }
  }
  else if ((IO8(0x3c193) & 0x20) != 0) {
    FUN_000db802();
    bVar2 = IO8(0x3c198);
  }
  IO8(0x3c198) = bVar2;
  return IO8(0x3c193) >> 7;
}
