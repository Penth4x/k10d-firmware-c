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
  if ((IO8(0x3c02f) & 1) == 0) {
    uVar1 = 1;
    if (((IO8(0x3c4d1) & 8) != 0) && ((IO8(0x3c4d1) & 0x40) == 0)) {
      IO16(0x3c058) = (ushort)IO8(0x3c05a) << 1;
    }
    if (((IO8(0x3c05d) & 1) != 0) && (IO16(0x3c058) < IO8(0x3c05b))) {
      IO16(0x3c058) = (ushort)IO8(0x3c05b);
    }
    if ((IO8(0x3c331) & 0x20) != 0) {
      IO8(0x3c331) = IO8(0x3c331) & 0xdf;
      IO16(0x3c058) = 0;
    }
    if ((IO8(0x3c392) == '\x01') || (IO8(0x3c392) == '\x04')) {
      IO16(0x3c058) = 0;
    }
    if (IO16(0x3c058) == 0) {
      if ((((((IO8(0x3c022) & 8) == 0) && ((IO8(0x3c395) & 1) == 0)) && ((IO8(0x3c393) & 0x10) == 0)
           ) && (((IO8(0x3c193) & 0x80) == 0 && ((IO8(0x3c123) & 0x80) == 0)))) &&
         (((IO8(0x3c123) & 0x20) == 0 && ((IO8(0x3f55e) & 0x10) == 0)))) {
        uVar1 = 0;
      }
      if ((IO8(0x3c392) == '\x02') && ((IO8(0x3c066) & 1) != 0)) {
        IO8(0x3c4d2) = IO8(0x3c4d2) & 0x7f;
        update_flag_and_notify();
      }
    }
    else {
      IO16(0x3c058) = IO16(0x3c058) - 1;
    }
  }
  return uVar1;
}
