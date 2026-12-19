/* @k10d ptr_vec_clear @ 0x1045cc8e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 130_settings_manager (unit names are model-proposed)
 * purpose:
 *   Calls a helper with the object and its first two fields, then copies the first field
 *   into the second.
 * summary:
 *   Takes a pointer param_1, invokes ptr_vec_zero_range passing param_1, *param_1, and
 *   param_1[1]. After the call, it overwrites param_1[1] with the value of *param_1. The
 *   function appears to be a small state-update or initialization routine for a two-word
 *   structure, but the specific role of ptr_vec_zero_range is unknown.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ptr_vec_clear(uint32_t *word_pair)

{
  ptr_vec_zero_range(word_pair, (uint32_t *)*word_pair, (uint32_t *)word_pair[1]);
  word_pair[1] = *word_pair;
  return;
}
