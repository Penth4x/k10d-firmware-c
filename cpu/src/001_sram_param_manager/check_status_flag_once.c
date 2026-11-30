/* @k10d check_status_flag_once @ 0x100f11ea
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Checks a status value from call_helper_with_zero_arg_100f19a0 for specific bits after a
 *   conditional initialization sequence.
 * summary:
 *   Calls test_bit_16_of_status_word to check a precondition. If non-zero, it executes a
 *   single iteration of a loop (sVar3=1) where it calls check_two_status_flags(0x71b), and
 *   if that returns non-negative, it calls store_value_at_dat_offset_8 and
 *   dispatch_event_with_retry before reading a value from
 *   call_helper_with_zero_arg_100f19a0. It returns 0 if the read value has none of the bits
 *   0xf3f0000 set, otherwise it returns -1. The specific subsystem is not identifiable from
 *   the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t check_status_flag_once(void)

{
  int flag_result;
  uint status_word;
  short retry_count;
  bool keep_polling;

  flag_result = test_bit_16_of_status_word();
  if (flag_result != 0) {
    retry_count = 1;
    do {
      flag_result = check_two_status_flags(0x71b);
      if (flag_result != -1) {
        store_value_at_dat_offset_8(_DAT_80048098/*SDRAM*/);
        dispatch_event_with_retry(0x71b, 0);
        status_word = call_helper_with_zero_arg_100f19a0();
        if ((status_word & 0xf3f0000) == 0) {
          return 0;
        }
      }
      keep_polling = retry_count != 0;
      retry_count = retry_count + -1;
    } while (keep_polling);
  }
  return 0xffffffff;
}
