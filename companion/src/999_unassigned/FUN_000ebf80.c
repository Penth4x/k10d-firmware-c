/* @k10d FUN_000ebf80 @ 0x000ebf80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void FUN_000ebf80(void)

{
  update_timer_counter_state();
  if (((IO8(0x3c579) == '\0') && ((IO8(0x3c1eb) & 0x10) == 0)) && (IO8(0x3c1f6) == '\x01')) {
    set_bit5_in_global_flag();
    IO8(0x3c1eb) = IO8(0x3c1eb) | 0x10;
  }
  return;
}
