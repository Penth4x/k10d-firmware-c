/* @k10d dispatch_on_state_variable @ 0x000d7676
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Switches on DAT_0003c3f4 to call one of several unverified functions and toggle bits in
 *   nearby globals.
 * summary:
 *   The function reads DAT_0003c3f4 and branches on values 0,1,4,5,6,7,8,9. Each case calls
 *   an unverified callee (e.g. run_timed_polling_loop, wait_for_status_flag) and often sets
 *   then clears a bit in a nearby global (DAT_0003c214, DAT_0003c1ed, DAT_0003c1ea) or
 *   clears bit 0 of DAT_00000002. No callee names are verified, so the subsystem is
 *   unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void dispatch_on_state_variable(void)

{
  byte bVar1;
  
  switch(IO8(0x3c3f4)) {
  case 0:
    run_timed_polling_loop();
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xfe;
    break;
  case 1:
    wait_for_status_flag();
    break;
  case 4:
    IO8(0x3c214) = IO8(0x3c214) | 2;
    run_timed_polling_loop();
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xfe;
    IO8(0x3c214) = IO8(0x3c214) & 0xfd;
    break;
  case 5:
    wait_for_flag_with_timeout_000ea3d4();
    break;
  case 6:
    run_timed_wait_loop();
    break;
  case 7:
    IO8(0x3c1ed) = IO8(0x3c1ed) | 0x20;
    run_state_machine_sequence();
    IO8(0x3c1ed) = IO8(0x3c1ed) & 0xdf;
    break;
  case 8:
    IO8(0x3c1e6) = IO8(0x3c3f5);
    IO8(0x3c1ed) = IO8(0x3c1ed) | 0x40;
    run_state_machine_sequence();
    IO8(0x3c1ed) = IO8(0x3c1ed) & 0xbf;
    clear_bit_in_dat_0003c00b();
    break;
  case 9:
    IO8(0x3c1ea) = IO8(0x3c1ea) | 2;
    FUN_000ecc26();
    IO8(0x3c1ea) = IO8(0x3c1ea) & 0xfd;
  }
  return;
}
