/* @k10d update_status_flags_and_dispatch_000ceeac @ 0x000ceeac
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates several global flag bytes based on input conditions and calls helper functions
 *   to handle specific states.
 * summary:
 *   The function manipulates bits in global variables DAT_0003ce09, DAT_0003ce01,
 *   DAT_0003ce07, and DAT_0003ce05. It calls FUN_000d0cb6 unconditionally. Depending on the
 *   state of DAT_0003cf03 and DAT_0003c4dd, it calls clear_flag_and_call_handler_000ce7bc
 *   and potentially FUN_000cd21e, check_and_set_state_flag_000d0cfe, or FUN_000d04ba. It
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
  if ((IO8(0x3c036) & 1) == 0) {
    IO8(0x3ce09) = IO8(0x3ce09) | 4;
  }
  else if ((IO8(0x3ce09) & 4) != 0) {
    IO8(0x3ce09) = IO8(0x3ce09) & 0xfb;
  }
  if ((IO8(0x3f287) & 0x80) != 0) {
    IO8(0x3ce09) = IO8(0x3ce09) | 0x80;
  }
  IO8(0x3ce01) = IO8(0x3ce01) & 0xdf;
  IO8(0x3ce07) = IO8(0x3ce07) & 0xfb;
  IO8(0x3ce05) = IO8(0x3ce05) & 0xbf;
  FUN_000d0cb6();
  IO16(0x3cfc8) = 0;
  if (((IO8(0x3cf03) & 1) == 0) && ((IO8(0x3c4dd) & 2) == 0)) {
    clear_flag_and_call_handler_000ce7bc();
    uVar1 = 0x10;
    IO16(0x3cf2a) = IO16(0x3f2a8);
    if ((IO8(0x3ce08) & 0x20) != 0) {
      IO16(0x3cf2a) = IO16(0x3f2a8) >> 1;
    }
    if ((IO8(0x3ce01) & 1) == 0) {
      if ((((IO8(0x3ce01) & 0x80) == 0) || ((IO8(0x3ce01) & 0x40) == 0)) &&
         ((IO8(0x3f2d8) & 0x80) == 0)) {
        if ((IO8(0x3f284) & 4) != 0) {
          uVar1 = FUN_000cd21e();
        }
      }
      else {
        IO8(0x3ce05) = IO8(0x3ce05) | 0x40;
        if ((IO8(0x3ce09) & 1) == 0) {
          uVar1 = check_and_set_state_flag_000d0cfe();
        }
        else {
          FUN_000d04ba(0);
          FUN_000d04ba(1);
          IO8(0x3ce17) = IO8(0x3f48d);
          IO8(0x3ce08) = IO8(0x3ce08) | 2;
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
