/* @k10d memmove_downward @ 0x1045cd18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void memmove_downward(void *buf_base, int src_end, uint32_t *src_ptr, int dst_base)
{
  uint32_t *dst_ptr;
  int diff;
  int sign;

  diff = (int)src_ptr - src_end;
  /* sign extraction: 0 if diff >= 0, 3 if diff < 0 (asr #1; lsr #30) */
  sign = (uint)((diff >> 1) >> 0x1e);
  /* round (diff + sign) down to 4-byte boundary, then offset by dst_base */
  dst_ptr = (uint32_t *)(((sign + diff) & 0xfffffffc) + dst_base);

  while (src_ptr = src_ptr - 1, src_ptr != (uint32_t *)(src_end - 4)) {
    dst_ptr = dst_ptr - 1;
    *dst_ptr = *src_ptr;
  }
  return;
}
