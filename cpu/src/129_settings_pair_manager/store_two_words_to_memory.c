/* @k10d store_two_words_to_memory @ 0x1045bd40
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void store_two_words_to_memory(uint32_t *dest,uint32_t word0,uint32_t word1)

{
  dest[0] = word0;
  dest[1] = word1;
  return;
}
