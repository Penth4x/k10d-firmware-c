/* @k10d poll_event_and_dispatch_000ceff6 @ 0x000ceff6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls for a pending event in a loop and dispatches it based on state flags.
 * summary:
 *   The function enters a do-while loop that calls poll_event_and_dispatch_000cbe84 to
 *   check for an event (likely a message or interrupt). It continues polling as long as no
 *   event is found (iVar2 == 0) and certain state conditions in DAT_0003cf0b and
 *   DAT_0003cf2c are met. Once an event is detected or the loop exits, it performs cleanup
 *   or state transitions by clearing bits in DAT_0003ce06 and calling several other
 *   functions (clear_flag_and_set_state, check_flag_and_call_helper_000f6cb2, etc.)
 *   depending on the value of DAT_0003ce10 and other flags. The return value is the result
 *   of the event check or a subsequent status code.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

int poll_event_and_dispatch_000ceff6(void)

{
  byte bVar1;
  undefined4 uVar2;
  int iVar3;
  int iVar4;
  bool bVar5;
  
  do {
    process_buffered_value_with_scaling();
    update_timer_counter_and_flags(0x80);
    if (IO8(0x3f489) <= IO16(0x3cf2c)) {
      IO8(0x3ce07) = IO8(0x3ce07) | 4;
    }
    uVar2 = 0;
    if (((IO8(0x3ce01) & 1) == 0) && (IO8(0x3f48b) <= IO16(0x3cf2c))) {
      uVar2 = 1;
    }
    iVar3 = poll_event_and_dispatch_000cbe84(0xf,uVar2);
  } while ((((iVar3 == 0) && ((IO8(0x3cf0b) & 8) == 0)) &&
           (((IO16(0x3cf2c) < IO16(0x3cf2a) && ((IO8(0x3cf0e) & 0x20) == 0)) ||
            (iVar3 = FUN_000cf824(), iVar3 != 0)))) && (bVar1 = IO8(0x5), (bVar1 & 0x80) != 0));
  iVar3 = 0;
  if (IO8(0x3ce10) == '\0') {
    IO8(0x3ce06) = IO8(0x3ce06) & 0xfe;
    clear_flag_and_set_state();
    check_flag_and_call_helper_000f6cb2();
    if ((IO8(0x3cf0b) & 8) == 0) {
      iVar4 = clear_flag_and_call_two_routines_000d1d30(0);
      if (((IO8(0x3c128) & 0x40) == 0) || ((IO8(0x3ce06) & 4) == 0)) {
        iVar3 = configure_parameter_blocks();
        set_flag_and_call_helper_000d014c();
      }
      else {
        check_and_update_byte_flag();
        bVar5 = false;
        if (((IO8(0x3c12e) & 0x10) != 0) || ((IO8(0x3c12e) & 0xc) == 0)) {
          bVar5 = true;
        }
        if (!bVar5) {
          iVar3 = configure_parameter_blocks();
        }
        set_flag_and_call_helper_000d014c();
      }
      if (iVar4 != 0) {
        iVar3 = iVar4;
      }
      IO16(0x3ce18) = IO16(0x3ce18) - IO16(0x3ce34);
    }
    else {
      IO8(0x3ce10) = '\x06';
    }
  }
  return iVar3;
}
