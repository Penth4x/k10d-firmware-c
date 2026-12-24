/* @k10d run_gated_polling_loop @ 0x000cc722
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Executes a do-while loop of subroutines gated by multiple flag bits, with periodic
 *   maintenance every 128 iterations.
 * summary:
 *   Checks DAT_0003c021 bit 0; if set, sets bit 3 of DAT_0003ce02 and enters a loop calling
 *   wait_for_bit2_of_dat_00000057 and incrementing a counter. Every 128 iterations (counter
 *   & 0x7f == 0), it calls lens_read_bytes_if_enabled and conditionally invokes three more
 *   functions based on DAT_0003c128 bit 6. The loop continues while four specific flag
 *   conditions hold. No verified callee names are available to identify the subsystem.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void run_gated_polling_loop(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c021).b0 != 0)) {
    BITS8(0x3ce02).b3 = 1;
    check_and_update_byte_flag();
    clear_status_flag_bits_000cca22();
    reset_two_word_state();
    do {
      wait_for_bit2_of_dat_00000057();
      IO16(0x3ce22) = IO16(0x3ce22) + 1;
      if ((IO16(0x3ce22) & 0x7f) == 0) {
        lens_read_bytes_if_enabled(0x60,(volatile void *)&DAT_0003c12c,1);
        if ((BITS8(0x3c128).b6 != 0)) {
          check_flag_and_call_helper_000f6f56();
          check_and_update_byte_flag();
          check_status_and_return_code();
        }
        lens_dispatch_status_branch();
        configure_timer_channels();
        update_status_flag_bit0();
        update_scroll_position_state();
      }
      update_state_flags_and_counters_000cc7fc();
      FUN_000cce54();
    } while (((((BITS8(0x3c127).b3 != 0)) && ((BITS8(0x3c021).b0 != 0))) &&
             (bVar1 = IO8(0x5f), (bVar1 & 4) == 0)) && ((BITS8(0x3ce01).b0 != 0)));
    reset_state_flags_and_call_initializers_000cd9de();
  }
  return;
}
