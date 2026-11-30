/* @k10d update_16bit_counter_field @ 0x100f0f50
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * purpose:
 *   Updates a 16-bit counter field in DAT_800480bc by incrementing a value derived from
 *   DAT_800480a0 and DAT_800480a4.
 * summary:
 *   The function reads two 32-bit globals (DAT_800480a0 and DAT_800480a4), extracts
 *   specific bit fields, combines them into a 16-bit value, increments it, and stores the
 *   result in DAT_800480bc. The bit manipulation involves shifting the lower 2 bits of
 *   DAT_800480a0 left by 10, ORing with the upper 10 bits of DAT_800480a4 (bits 22-31), and
 *   adding 1. The shift amount for the final addition is derived from bits 13-15 of
 *   DAT_800480a4. No callees are present, and the specific camera subsystem role is not
 *   determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_16bit_counter_field(void)

{
  uint32_t counter_base = _DAT_800480a0/*SDRAM*/;
  uint32_t counter_ctrl = _DAT_800480a4/*SDRAM*/;
  uint32_t counter_out;

  // bits 0-1 of counter_base shifted to positions 10-11
  uint32_t low_field = (counter_base & 3) << 10;

  // bits 22-31 of counter_ctrl (upper 10 bits)
  uint32_t high_field = counter_ctrl >> 0x16;

  // combine, increment, then shift left by (bits 7-9 of counter_ctrl + 2)
  uint32_t combined = (low_field | high_field) + 1;
  uint32_t shift_amt = (uint32_t)(byte)((counter_ctrl << 0x16) >> 0x1d) + 2;

  counter_out = combined << shift_amt;
  _DAT_800480bc/*SDRAM*/ = counter_out;
  return;
}
