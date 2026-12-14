/* @k10d process_pending_event_flags_000d6bf2 @ 0x000d6bf2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks a global flag and dispatches to various handler functions based on a set of
 *   pending event bits.
 * summary:
 *   The function first checks bit 0 of DAT_0003c332. If set, it calls initialization
 *   routines and then enters a loop that processes specific event flags stored in
 *   DAT_0003c334 through DAT_0003c33c. Each non-zero flag triggers a corresponding handler
 *   function (e.g., dispatch_first_pending_callback,
 *   dispatch_pending_event_flags_000d6e60). The loop continues until a specific bit in
 *   DAT_00000001 is set or a termination condition in DAT_0003c332 is met. It also
 *   manipulates bits in DAT_00000401 and DAT_00000501 during the process.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void process_pending_event_flags_000d6bf2(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  
  if ((IO16(0x3c332) & 1) != 0) {
    call_subroutine_with_arg_9();
    check_state_and_dispatch();
    IO8(0x3c054) = 0xff;
    IO8(0x96) = 0xff;
    if ((((IO8(0x3c066) & 2) == 0) && ((IO8(0x3c066) & 1) != 0)) && ((IO8(0x3c395) & 0x20) == 0)) {
      IO8(0x3c05d) = IO8(0x3c05d) | 0x10;
      IO16(0x3c332) = IO16(0x3c332) & 0xfffc;
      FUN_000d6126();
      uVar2 = IO8(0x401);
      uVar3 = IO8(0x501);
      bVar1 = IO8(0x501);
      IO8(0x501) = bVar1 | 4;
      bVar1 = IO8(0x401);
      IO8(0x401) = bVar1 & 0xfb;
      call_subroutine_with_0x40();
      bVar1 = IO8(0x1);
      while (((bVar1 & 4) == 0 && ((IO16(0x3c332) & 2) == 0))) {
        if ((IO16(0x3c332) & 0xfffd) != 0) {
          dispatch_pending_flag_handlers();
        }
        if (IO16(0x3c334) != 0) {
          dispatch_first_pending_callback();
        }
        if (IO16(0x3c336) != 0) {
          dispatch_pending_event_flags_000d6e60();
        }
        if (IO16(0x3c338) != 0) {
          dispatch_two_bitmask_handler_arrays();
        }
        if (IO16(0x3c33a) != 0) {
          dispatch_pending_event_flags_000d71a6();
        }
        if (IO16(0x3c33c) != 0) {
          dispatch_two_bitmask_handler_arrays();
        }
        bVar1 = IO8(0x1);
      }
      IO8(0x501) = uVar3;
      IO8(0x401) = uVar2;
      bVar1 = IO8(0x1);
      if ((bVar1 & 7) >> 2 == 0) {
        IO8(0x3c030) = IO8(0x3c030) & 0xfb;
      }
      else {
        IO8(0x3c030) = IO8(0x3c030) | 4;
      }
    }
    clear_state_flags_and_notify();
    if ((IO16(0x3c332) & 2) != 0) {
      IO16(0x3c332) = IO16(0x3c332) & 0xfffd;
      call_subroutine_with_0x81();
    }
    IO8(0x3c05d) = IO8(0x3c05d) & 0xef;
  }
  return;
}
