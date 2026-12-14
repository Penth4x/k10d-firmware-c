/* @k10d FUN_000ea316 @ 0x000ea316
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ea316(void)

{
  undefined1 uVar1;
  
  uVar1 = IO8(0x403);
  configure_timer_channels();
  if ((IO8(0x3c003) & 0x80) != 0) {
    IO8(0x403) = uVar1;
    IO8(0x3c1eb) = IO8(0x3c1eb) | 4;
    wait_for_status_flag();
    IO8(0x3c1eb) = IO8(0x3c1eb) & 0xfb;
  }
  IO8(0x3c1eb) = IO8(0x3c1eb) | 0x20;
  check_two_flag_conditions_000f04d2();
  wait_for_flag_with_timeout_000ea3d4();
  FUN_000e6b00();
  IO8(0x3c1eb) = IO8(0x3c1eb) & 0xdd;
  run_timed_wait_loop();
  return;
}
