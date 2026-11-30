/* @k10d check_two_conditions_sequentially @ 0x100f1098
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t check_two_conditions_sequentially(void)

{
  int poll_result;
  uint32_t result;

  poll_result = poll_status_until_bit5_set();
  if (poll_result == -1) {
    result = 0xffffffff;
  }
  else {
    poll_result = poll_status_word_twice();
    if (poll_result == -1) {
      result = 0xffffffff;
    }
    else {
      result = 0;
    }
  }
  return result;
}
