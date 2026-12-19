/* @k10d ptr_vec_zero_range @ 0x1045ccf6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ptr_vec_zero_range(int *ctx,uint32_t *word_start,uint32_t *word_end)

{
  /* Zero 32-bit words from word_start up to (but not including) word_end. */
  for (; word_start != word_end; word_start = word_start + 1) {
    *word_start = 0;
  }
  return;
}
