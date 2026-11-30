/* @k10d clear_two_bitmasks @ 0x100f19da
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 001_sram_param_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void clear_two_bitmasks(ushort mask_a, ushort mask_b)

{
  ushort word_val;

  word_val = read_word_at_dat_offset_100f1f90();
  store_word_at_dat_offset_100f1f82(word_val & (mask_a ^ 0xffff));
  word_val = read_word_at_dat_offset_100f1fc8();
  store_word_at_dat_offset_100f1fba(word_val & (mask_b ^ 0xffff));
  return;
}
