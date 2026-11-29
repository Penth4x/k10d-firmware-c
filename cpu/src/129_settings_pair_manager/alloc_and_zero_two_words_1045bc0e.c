/* @k10d alloc_and_zero_two_words_1045bc0e @ 0x1045bc0e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void alloc_and_zero_two_words_1045bc0e(uint32_t *pair_buf)

{
  /* If pair_buf is already non-null, use it; otherwise allocate 8 bytes.
   * Then zero both 32-bit words of the pair. */
  if ((pair_buf != (uint32_t *)0x0) ||
     (pair_buf = (uint32_t *)heap_alloc((void *)8), pair_buf != (uint32_t *)0x0)) {
    *pair_buf = 0;
    pair_buf[1] = 0;
  }
  return;
}
