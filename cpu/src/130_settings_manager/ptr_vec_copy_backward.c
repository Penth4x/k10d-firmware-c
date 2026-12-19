/* @k10d ptr_vec_copy_backward @ 0x1045cd18
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 130_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void ptr_vec_copy_backward(void *buf_base, int src_end, uint32_t *src_ptr, int dst_base)
{
  uint32_t *dst_ptr;
  
  dst_ptr = (uint32_t *)
           ((((uint)((int)src_ptr - src_end >> 1) >> 0x1e) + ((int)src_ptr - src_end) & 0xfffffffc)
           + dst_base);
  while (src_ptr = src_ptr + -1, src_ptr != (uint32_t *)(src_end + -4)) {
    dst_ptr = dst_ptr + -1;
    *dst_ptr = *src_ptr;
  }
  return;
}
