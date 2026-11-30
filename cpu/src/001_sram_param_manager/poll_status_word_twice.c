/* @k10d poll_status_word_twice @ 0x100f1556
 * name: model (proposed by the local model from the decompile, confidence 0.80)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Polls a status word up to two times, processing the result if a valid response is
 *   received.
 * summary:
 *   Checks a condition via test_bit_16_of_status_word. If active, it loops up to twice
 *   calling check_two_status_flags with argument 0x333a. If a response is received, it
 *   calls helper functions store_value_at_dat_offset_100f1f2e, store_value_at_dat_offset_8,
 *   and dispatch_event_with_retry, then checks a status word from
 *   call_helper_with_zero_arg_100f19a0 for specific bits. It breaks on error or if
 *   DAT_800480cc equals 2. Finally, it calls store_value_at_dat_offset_100f1f2e with a
 *   value from DAT_800480c0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t poll_status_word_twice(void)

{
  int status_check_result;
  uint32_t return_value;
  uint helper_status_word;
  short loop_count;
  bool loop_active;

  status_check_result = test_bit_16_of_status_word();
  if (status_check_result == 0) {
    return_value = 0xffffffff;
  }
  else {
    return_value = 0xffffffff;
    loop_count = 1;
    do {
      status_check_result = check_two_status_flags(0x333a);
      if (status_check_result != -1) {
        store_value_at_dat_offset_100f1f2e(8);
        store_value_at_dat_offset_8(0);
        dispatch_event_with_retry(0x333a, 0x10);
        helper_status_word = call_helper_with_zero_arg_100f19a0();
        if (((helper_status_word & 0xf3f0000) != 0) ||
            (status_check_result = store_two_values_from_helper(), status_check_result == -1))
          break;
        set_flag_from_state_bit();
        if (DAT_800480cc/*SDRAM*/ == '\x02') {
          return_value = 0;
          break;
        }
      }
      loop_active = loop_count != 0;
      loop_count = loop_count + -1;
    } while (loop_active);
    store_value_at_dat_offset_100f1f2e(_DAT_800480c0/*SDRAM*/);
  }
  return return_value;
}
