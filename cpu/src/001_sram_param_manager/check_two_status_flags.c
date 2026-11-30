/* @k10d check_two_status_flags @ 0x100f196a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t check_two_status_flags(uint flag_mask)

{
  int bit_result;
  uint32_t result;

  bit_result = check_bit0_of_dat_800482f0();
  if (bit_result == 1) {
    result = 0xffffffff;
  }
  else if (((flag_mask & 3) == 3) && ((flag_mask & 0xc0) != 0xc0) &&
          (bit_result = test_bit_1_of_dat_800482d4(), bit_result == 1)) {
    result = 0xffffffff;
  }
  else {
    result = 0;
  }
  return result;
}
