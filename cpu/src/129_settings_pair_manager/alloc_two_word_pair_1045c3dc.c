/* @k10d alloc_two_word_pair_1045c3dc @ 0x1045c3dc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t * alloc_two_word_pair_1045c3dc(uint32_t *pair_buf, uint32_t first_word, uint32_t second_word)
{
  /* Reuse pair_buf if non-null, otherwise allocate 8 bytes (two words).
   * On success, write first_word at offset 0 and second_word at offset 4. */
  if ((pair_buf != (uint32_t *)0x0) ||
     (pair_buf = (uint32_t *)heap_alloc((void *)8), pair_buf != (uint32_t *)0x0)) {
    *pair_buf = first_word;
    pair_buf[1] = second_word;
  }
  return pair_buf;
}
