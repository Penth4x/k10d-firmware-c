/* @k10d process_buffer_state_flag @ 0x000d5c96
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a status byte and conditionally updates buffer pointers and control flags.
 * summary:
 *   The function calls compute_index_from_code and sets bit 6 of DAT_0000000a. It branches
 *   on DAT_0003c319; if zero, it manipulates DAT_0003c310 and DAT_0003c314, potentially
 *   calling dispatch_pending_event_000d5ec0. It clears bit 0 of DAT_000000d0 and bit 6 of
 *   DAT_0000000a in both branches. Returns the value of DAT_0003c319.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

signed char process_buffer_state_flag(void)

{
  byte bVar1;
  
  compute_index_from_code(IO8(0x3c320));
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 0x40;
  dispatch_pending_event_000d5e64();
  if (IO8(0x3c319) == '\0') {
    IO8(0xc1) = (signed char)IO32(0x3c314);
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0xbf;
    wait_flag_and_call_helper();
    bVar1 = IO8(0xd0);
    IO8(0xd0) = bVar1 & 0xfe;
    bVar1 = IO8(0xc1);
    IO32(0x3c310) = (uint)bVar1;
    if (0xfe < IO32(0x3c310)) {
      IO32(0x3c310) = 0;
    }
    if (IO8(0x3c319) == '\0') {
      IO32(0x3c280) = IO32(0x3c314);
      if (IO32(0x3c314) < IO32(0x3c310)) {
        IO32(0x3c280) = IO32(0x3c310);
      }
      if (IO32(0x3c280) != 0) {
        dispatch_pending_event_000d5ec0();
      }
    }
  }
  else {
    bVar1 = IO8(0xd0);
    IO8(0xd0) = bVar1 & 0xfe;
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0xbf;
  }
  return IO8(0x3c319);
}
