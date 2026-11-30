/* @k10d wait_for_event_and_acknowledge @ 0x100f1310
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Polls for a specific event ID, acknowledges it, and checks a status word for error
 *   bits.
 * summary:
 *   The function first checks a condition via test_bit_16_of_status_word. If true, it
 *   enters a retry loop (up to 2 times) calling check_two_status_flags with ID 0x113a. If
 *   the event is found (return != -1), it calls store_value_at_dat_offset_8 with a shifted
 *   parameter, acknowledges the event via dispatch_event_with_retry, and reads a status
 *   word via call_helper_with_zero_arg_100f19a0. It returns an error if specific high bits
 *   (0xcf3f0000) are set in the status word, otherwise success. If the event is not found
 *   after retries, it returns an error.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t wait_for_event_and_acknowledge(int event_id)

{
  int result;
  uint32_t status_word;
  char retry_count;
  bool should_retry;

  result = test_bit_16_of_status_word();
  if (result != 0) {
    retry_count = 1;
    do {
      result = check_two_status_flags(0x113a);
      if (result != -1) {
        store_value_at_dat_offset_8(event_id << 9);
        dispatch_event_with_retry(0x113a, 0x10);
        status_word = call_helper_with_zero_arg_100f19a0();
        if ((status_word & 0xcf3f0000) != 0) {
          return 0xffffffff;
        }
        return 0;
      }
      should_retry = (retry_count != 0);
      retry_count--;
    } while (should_retry);
  }
  return 0xffffffff;
}
