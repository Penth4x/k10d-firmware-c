/* @k10d reset_state_flags_and_call_initializers_000cd9de @ 0x000cd9de
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears multiple state flags and calls a series of initialization functions based on
 *   current flag conditions.
 * summary:
 *   The function checks DAT_0003c022 and if clear, calls four functions and resets
 *   _DAT_0003ce7a. It then zeros several DAT_0003ce6x/7x variables, clears bit 3 of
 *   DAT_0003ce09, and conditionally calls set_dat_0003cd5c_to_0x7f based on DAT_0003ce01.
 *   It calls three more functions, clears bits in DAT_0003c180 and DAT_0003ce01, shifts
 *   DAT_0003f4a4 into DAT_0003ce15, masks DAT_0003ce00 and DAT_0003ce02, calls
 *   FUN_000cdaa4, and conditionally calls set_dat_0003cd5c_to_0x7f again. Finally it clears
 *   _DAT_0003ce76 if DAT_0003c4dd bit 1 is clear, zeros DAT_0003cfc7 and DAT_0003cef3, and
 *   returns 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t reset_state_flags_and_call_initializers_000cd9de(void)

{
  if ((IO8(0x3c022) & 1) == 0) {
    clear_four_word_block();
    clear_four_word_globals();
    poll_four_word_sequence();
    clear_flag_and_call_handler_000ce7bc();
    IO16(0x3ce7a) = 0;
  }
  IO16(0x3ce6a) = 0;
  IO16(0x3ce6e) = 0;
  IO16(0x3ce74) = 0;
  IO8(0x3ce09) = IO8(0x3ce09) & 0xf7;
  if ((IO8(0x3ce01) & 1) != 0) {
    set_dat_0003cd5c_to_0x7f();
  }
  compute_and_dispatch_adjusted_value();
  FUN_000cc6d6();
  clear_bit_and_dispatch_state();
  IO8(0x3c180) = IO8(0x3c180) & 0xf7;
  IO8(0x3ce01) = IO8(0x3ce01) & 0x7f;
  IO8(0x3ce15) = (IO8(0x3f4a4) & 0xf) << 2;
  IO8(0x3ce00) = IO8(0x3ce00) & 7;
  IO8(0x3ce02) = IO8(0x3ce02) & 0xfc;
  FUN_000cdaa4();
  if ((IO8(0x3ce00) & 1) == 0) {
    set_dat_0003cd5c_to_0x7f();
  }
  if ((IO8(0x3c4dd) & 2) == 0) {
    IO16(0x3ce76) = 0;
  }
  IO8(0x3cfc7) = 0;
  IO8(0x3cef3) = 0;
  return 1;
}
