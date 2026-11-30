/* @k10d dispatch_event_with_retry @ 0x100f187c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Modifies a parameter based on event type and state, calls two handlers, and optionally
 *   polls a helper up to 100 times.
 * summary:
 *   The function checks if the high byte of param_1 is 0x12 or 0x19 to adjust param_2 based
 *   on the state of DAT_80048094. It calls set_two_register_bits if the low two bits of
 *   param_1 are non-zero, then invokes store_value_at_dat_offset_100f1f4a and
 *   store_value_at_dat_offset_100f1f58 with the parameters. If the low two bits were set,
 *   it enters a loop calling poll_status_and_dispatch up to 100 times until it returns
 *   zero.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_event_with_retry(uint event_code, uint reg_value)

{
  int poll_result;
  int retry_count;
  bool needs_dispatch;

  if (((int)event_code >> 8 == 0x12) || ((int)event_code >> 8 == 0x19)) {
    if (DAT_80048094/*SDRAM*/ == '\x01') {
      reg_value = reg_value & 0xffff | 6;
    }
    else {
      reg_value = reg_value & 0xfff9;
    }
  }
  needs_dispatch = (event_code & 3) != 0;
  if (needs_dispatch) {
    set_two_register_bits(1, 0xf);
  }
  store_value_at_dat_offset_100f1f4a(reg_value);
  store_value_at_dat_offset_100f1f58(event_code);
  if (needs_dispatch) {
    retry_count = 0;
    do {
      /* original passes (reg_value & 0xffff) - 2 in r4; cast satisfies the
         prototype while producing the identical register value */
      poll_result = poll_status_and_dispatch((ushort *)((reg_value & 0xffff) - 2));
      if (poll_result == 0) {
        return;
      }
      retry_count = retry_count + 1;
    } while (retry_count < 100);
  }
  return;
}
