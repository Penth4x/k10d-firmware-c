/* @k10d wait_for_event_with_retry @ 0x100f14a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t wait_for_event_with_retry(uint32_t event_value)

{
  int bit16_result;
  int flag_check;
  int helper_result;
  char retry_count;
  bool retry_pending;

  bit16_result = test_bit_16_of_status_word();
  if (bit16_result != 0) {
    retry_count = 1;
    do {
      flag_check = check_two_status_flags(0x2902);
      if (flag_check != -1) {
        store_value_at_dat_offset_8(event_value);
        dispatch_event_with_retry(0x2902, 0);
        helper_result = call_helper_with_zero_arg_100f19a0();
        if (helper_result != -1) {
          return 0;
        }
      }
      retry_pending = (retry_count != 0);
      retry_count = retry_count - 1;
    } while (retry_pending);
  }
  return 0xffffffff;
}
