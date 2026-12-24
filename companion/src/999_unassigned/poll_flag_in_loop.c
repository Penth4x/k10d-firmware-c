/* @k10d poll_flag_in_loop @ 0x000d739e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets and clears bits in DAT_0003ce62 while looping until bit 5 of DAT_0003cf0e is set.
 * summary:
 *   The function calls FUN_000cdaa4, sets bit 0 of DAT_0003ce62, clears DAT_0003ce63, and
 *   clears bit 3 of DAT_0003cf0e. It then enters a do-while loop that sets bit 1 of
 *   DAT_0003ce62, calls process_buffered_value_with_scaling and FUN_000d5642 with
 *   DAT_0003ce17, clears DAT_0003ce17 and bit 1 of DAT_0003ce08, and repeats until bit 5 of
 *   DAT_0003cf0e is set. Finally it calls clear_flag_and_set_state and FUN_000cdaa4, and
 *   clears bit 1 of DAT_0003ce62.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

void poll_flag_in_loop(void)

{
  sm_dispatch_transition_and_clear_fields();
  IO8(0x3ce62) = IO8(0x3ce62) | 1;
  IO8(0x3ce63) = 0;
  IO8(0x3cf0e) = IO8(0x3cf0e) & 0xdf;
  do {
    IO8(0x3ce62) = IO8(0x3ce62) | 2;
    process_buffered_value_with_scaling();
    cc_wait_for_mode_flag_and_toggle(IO8(0x3ce17));
    IO8(0x3ce17) = 0;
    BITS8(0x3ce08).b1 = 0;
  } while ((IO8(0x3cf0e) & 0x20) == 0);
  clear_flag_and_set_state();
  sm_dispatch_transition_and_clear_fields();
  IO8(0x3ce62) = IO8(0x3ce62) & 0xfd;
  return;
}
