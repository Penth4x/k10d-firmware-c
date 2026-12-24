/* @k10d dispatch_pending_event_000d5ec0 @ 0x000d5ec0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks a global event code and calls one of three handlers, or a fallback handler if a
 *   flag is set.
 * summary:
 *   The function loops while a global flag (DAT_00000005) is set and another flag
 *   (DAT_0000014f) is not. It reads a byte from DAT_0003c085 and dispatches to
 *   FUN_000cdeb8, FUN_000f02d2, or dispatch_delayed_action based on values 1, 2, or 3. If
 *   the loop exits due to the flag, it calls check_low_nibble_flag; if that returns 0, it
 *   sets DAT_0003c319 to 3.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void dispatch_pending_event_000d5ec0(void)

{
  byte bVar1;
  int iVar2;
  
  bVar1 = IO8(0x5);
  while( true ) {
    if ((bVar1 & 1) == 0) {
      return;
    }
    bVar1 = IO8(0x14f);
    if ((bVar1 & 0x10) != 0) break;
    if (IO8(0x3c085) == '\x01') {
      sm_adjust_and_call_subroutine_wrapper();
    }
    else if (IO8(0x3c085) == '\x02') {
      FUN_000f02d2();
    }
    else if (IO8(0x3c085) == '\x03') {
      dispatch_delayed_action(0);
    }
    bVar1 = IO8(0x5);
  }
  iVar2 = check_low_nibble_flag();
  if (iVar2 != 0) {
    return;
  }
  IO8(0x3c319) = 3;
  return;
}
