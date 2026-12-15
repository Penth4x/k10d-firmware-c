/* @k10d decrement_and_check_counter @ 0x000e74c2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Decments a 16-bit counter based on flag conditions and returns a status byte.
 * summary:
 *   The function first calls map_mode_byte_to_value. It then checks a series of flags in
 *   DAT_0003c02f, DAT_0003c4d1, and others to determine if a counter (_DAT_0003c058) should
 *   be incremented, clamped, reset, or decremented. If the counter is zero and specific
 *   conditions are met, it may clear a bit in DAT_0003c4d2 and call update_flag_and_notify.
 *   The return value is 1 if the initial flag check passed, otherwise 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t decrement_and_check_counter(void)

{
  undefined4 uVar1;
  
  map_mode_byte_to_value();
  uVar1 = 0;
  if ((BITS8(0x3c02f).b0 == 0)) {
    uVar1 = 1;
    if (((BITS8(0x3c4d1).b3 != 0)) && ((BITS8(0x3c4d1).b6 == 0))) {
      IO16(0x3c058) = (ushort)IO8(0x3c05a) << 1;
    }
    if (((BITS8(0x3c05d).b0 != 0)) && (IO16(0x3c058) < IO8(0x3c05b))) {
      IO16(0x3c058) = (ushort)IO8(0x3c05b);
    }
    if ((BITS8(0x3c331).b5 != 0)) {
      BITS8(0x3c331).b5 = 0;
      IO16(0x3c058) = 0;
    }
    if ((IO8(0x3c392) == '\x01') || (IO8(0x3c392) == '\x04')) {
      IO16(0x3c058) = 0;
    }
    if (IO16(0x3c058) == 0) {
      if ((((((BITS8(0x3c022).b3 == 0)) && ((BITS8(0x3c395).b0 == 0))) && ((BITS8(0x3c393).b4 == 0))
           ) && (((BITS8(0x3c193).b7 == 0) && ((BITS8(0x3c123).b7 == 0))))) &&
         (((BITS8(0x3c123).b5 == 0) && ((BITS8(0x3f55e).b4 == 0))))) {
        uVar1 = 0;
      }
      if ((IO8(0x3c392) == '\x02') && ((BITS8(0x3c066).b0 != 0))) {
        BITS8(0x3c4d2).b7 = 0;
        update_flag_and_notify();
      }
    }
    else {
      IO16(0x3c058) = IO16(0x3c058) - 1;
    }
  }
  return uVar1;
}
