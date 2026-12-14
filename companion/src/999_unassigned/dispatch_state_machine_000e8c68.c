/* @k10d dispatch_state_machine_000e8c68 @ 0x000e8c68
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Executes a state machine by switching on a global state variable and calling specific
 *   handlers for each state.
 * summary:
 *   The function reads the value of _DAT_0003c21e and branches to one of ten cases. Each
 *   case performs a sequence of operations including calling helper functions (e.g.,
 *   poll_status_bit_sequence, run_timed_polling_loop) and modifying various global flags
 *   and data structures (e.g., DAT_00000002, DAT_0003c1ed). The specific behavior depends
 *   entirely on the current state value.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_state_machine_000e8c68(void)

{
  byte bVar1;
  
  poll_status_bit_sequence();
  call_subroutine_with_arg_9();
  switch(IO16(0x3c21e)) {
  case 0:
    run_timed_polling_loop();
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xfe;
    break;
  case 1:
    wait_for_status_flag();
    break;
  case 2:
    IO8(0x3c214) = IO8(0x3c214) | 2;
    run_timed_polling_loop();
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xfe;
    IO8(0x3c214) = IO8(0x3c214) & 0xfd;
    break;
  case 3:
    wait_for_flag_with_timeout_000ea3d4();
    break;
  case 4:
    run_timed_wait_loop();
    break;
  case 5:
    IO8(0x3c1ed) = IO8(0x3c1ed) | 0x20;
    run_state_machine_sequence();
    IO8(0x3c1ed) = IO8(0x3c1ed) & 0xdf;
    break;
  case 6:
    FUN_000d5642(10);
    poll_status_bit_sequence();
    IO8(0x3c1e6) = IO8(0x3c21f);
    IO8(0x3c1ed) = IO8(0x3c1ed) | 0x40;
    run_state_machine_sequence();
    IO8(0x3c1ed) = IO8(0x3c1ed) & 0xbf;
    clear_bit_in_dat_0003c00b();
    break;
  case 7:
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 3;
    poll_status_bit_sequence();
    IO16(0x3f3e6) = IO16(0x3c21e);
    FUN_000ecd00();
    process_camera_state_update();
    break;
  case 8:
    FUN_000d5642(10);
    poll_status_bit_sequence();
    IO8(0x3c1ea) = IO8(0x3c1ea) | 2;
    FUN_000ecc26();
    IO8(0x3c1ea) = IO8(0x3c1ea) & 0xfd;
    break;
  case 9:
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 | 3;
    poll_status_bit_sequence();
    IO8(0x3c564) = IO8(0x3c21f);
    FUN_000ecd00();
    process_camera_state_update();
  }
  return;
}
