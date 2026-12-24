/* @k10d update_status_flags_and_dispatch_000ceeac @ 0x000ceeac
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates several global flag bytes based on input conditions and calls helper functions
 *   to handle specific states.
 * summary:
 *   The function manipulates bits in global variables DAT_0003ce09, DAT_0003ce01,
 *   DAT_0003ce07, and DAT_0003ce05. It calls af_safox_write_3ce62 unconditionally. Depending on the
 *   state of DAT_0003cf03 and DAT_0003c4dd, it calls clear_flag_and_call_handler_000ce7bc
 *   and potentially FUN_000cd21e, af_safox_set_3ce62_b0, or af_safox_set_3c180_b3. It
 *   returns a small integer code (0xe, 0x10, 0x11, or the result of FUN_000cd21e).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t update_status_flags_and_dispatch_000ceeac(void)

{
  undefined4 uVar1;
  
  uVar1 = 0xe;
  if ((BITS8(0x3c036).b0 == 0)) {
    BITS8(0x3ce09).b2 = 1;
  }
  else if ((BITS8(0x3ce09).b2 != 0)) {
    BITS8(0x3ce09).b2 = 0;
  }
  if ((BITS8(0x3f287).b7 != 0)) {
    BITS8(0x3ce09).b7 = 1;
  }
  BITS8(0x3ce01).b5 = 0;
  BITS8(0x3ce07).b2 = 0;
  BITS8(0x3ce05).b6 = 0;
  af_safox_write_3ce62();
  IO16(0x3cfc8) = 0;
  if (((BITS8(0x3cf03).b0 == 0)) && ((BITS8(0x3c4dd).b1 == 0))) {
    clear_flag_and_call_handler_000ce7bc();
    uVar1 = 0x10;
    IO16(0x3cf2a) = IO16(0x3f2a8);
    if ((BITS8(0x3ce08).b5 != 0)) {
      IO16(0x3cf2a) = IO16(0x3f2a8) >> 1;
    }
    if ((IO8(0x3ce01) & 1) == 0) {
      if ((((IO8(0x3ce01) & 0x80) == 0) || ((IO8(0x3ce01) & 0x40) == 0)) &&
         ((BITS8(0x3f2d8).b7 == 0))) {
        if ((BITS8(0x3f284).b2 != 0)) {
          uVar1 = sm_compute_adjusted_offset();
        }
      }
      else {
        BITS8(0x3ce05).b6 = 1;
        if ((IO8(0x3ce09) & 1) == 0) {
          uVar1 = af_safox_set_3ce62_b0();
        }
        else {
          af_safox_set_3c180_b3(0);
          af_safox_set_3c180_b3(1);
          IO8(0x3ce17) = IO8(0x3f48d);
          BITS8(0x3ce08).b1 = 1;
          uVar1 = 0x11;
        }
      }
    }
    else {
      IO16(0x3cf2a) = (ushort)IO8(0x3f488);
    }
  }
  return uVar1;
}
