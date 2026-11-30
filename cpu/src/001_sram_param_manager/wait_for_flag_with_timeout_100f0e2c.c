/* @k10d wait_for_flag_with_timeout_100f0e2c @ 0x100f0e2c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t wait_for_flag_with_timeout_100f0e2c(void)

{
  int status;
  uint helper_result;
  short retry_count;
  bool timed_out;

  set_flag_and_halt(100);
  retry_count = 100;
  while (true) {
    status = poll_status_until_bit5_set();
    if (status != 0) {
      return 0xffffffff;
    }
    status = wait_for_event_with_retry(0xff8000);
    if ((status == 0) &&
        (helper_result = call_helper_with_zero_arg_100f19a0(),
         (helper_result & 0x80000000) != 0)) {
      break;
    }
    set_flag_and_halt(1);
    timed_out = (retry_count == 0);
    retry_count = retry_count + -1;
    if (timed_out) {
      return 0xffffffff;
    }
  }
  return 0;
}
