/* @k10d poll_status_with_retry_100f142a @ 0x100f142a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Polls a status source with a two-iteration retry loop, clearing flags and checking a
 *   condition before returning success or failure.
 * summary:
 *   The function first calls test_bit_16_of_status_word to check a precondition. If non-
 *   zero, it enters a loop (max 2 iterations) calling check_two_status_flags(0xd3a). On
 *   success, it calls store_value_at_dat_offset_100f1f2e(0x40) and
 *   store_value_at_dat_offset_8(0), then dispatch_event_with_retry(0xd3a, 0x10). It reads a
 *   value via call_helper_with_zero_arg_100f19a0, checks bits 12-15 and 20-23 are clear,
 *   and calls call_subroutine_twelve_times. If all checks pass, it returns 0 (success);
 *   otherwise it returns 0xffffffff (failure). Finally, it calls
 *   store_value_at_dat_offset_100f1f2e with a global pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t poll_status_with_retry_100f142a(void)

{
  int status;
  uint helper_result;
  uint32_t return_value;
  char retry_count;
  bool has_more_retries;

  status = test_bit_16_of_status_word();
  return_value = 0xffffffff;
  if (status != 0) {
    retry_count = '\x01';
    do {
      status = check_two_status_flags(0xd3a);
      if (status != -1) {
        store_value_at_dat_offset_100f1f2e(0x40);
        store_value_at_dat_offset_8(0);
        dispatch_event_with_retry(0xd3a, 0x10);
        helper_result = call_helper_with_zero_arg_100f19a0();
        if (((helper_result & 0xf3f0000) == 0) &&
            (status = call_subroutine_twelve_times(), status != -1)) {
          return_value = 0;
        }
        break;
      }
      has_more_retries = retry_count != '\0';
      retry_count = retry_count + -1;
    } while (has_more_retries);
    store_value_at_dat_offset_100f1f2e(_DAT_800480c0/*SDRAM*/);
  }
  return return_value;
}
