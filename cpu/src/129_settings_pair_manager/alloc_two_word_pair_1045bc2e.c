/* @k10d alloc_two_word_pair_1045bc2e @ 0x1045bc2e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t * alloc_two_word_pair_1045bc2e(uint32_t *pair, uint32_t word_a, uint32_t word_b)
{
  if ((pair != 0) ||
     (pair = (uint32_t *)heap_alloc((void *)8), pair != 0)) {
    *pair = word_a;
    pair[1] = word_b;
  }
  return pair;
}
