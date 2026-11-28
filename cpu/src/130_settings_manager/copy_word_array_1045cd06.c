/* @k10d copy_word_array_1045cd06 @ 0x1045cd06
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_word_array_1045cd06(void *unused_ctx, uint32_t *src, uint32_t *src_end, uint32_t *dst)

{
  /* Copy 32-bit words from [src, src_end) to dst; unused_ctx (r4) is never read. */
  while (src != src_end) {
    *dst = *src;
    src++;
    dst++;
  }
  return;
}
