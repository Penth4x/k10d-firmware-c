/* @k10d clamp_difference_to_two_words @ 0x1045c49c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Computes the non-negative difference between two 2-word values and stores the result
 *   into a destination buffer.
 * summary:
 *   The function calculates the difference between the 32-bit values pointed to by param_2
 *   and param_3 for both the low and high words, clamping any negative result to zero. It
 *   calls alloc_and_zero_two_words_1045c3bc and free_heap_if_flagged_1045c402, which likely
 *   perform initialization or normalization on the intermediate stack buffer before the
 *   final 8-byte result is copied to param_1. The behavior is a standard unsigned
 *   subtraction with saturation, commonly used for range calculations or offset
 *   adjustments.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Type propagation algorithm not settling */

void clamp_difference_to_two_words(void *dest_ptr, uint *src_hi_ptr, uint *src_lo_ptr)

{
  uint32_t stk_frame[2];   /* frame slots Ghidra left untyped (stack0xffffffe0..) */
  int loop_offset;
  int loop_count;
  uint32_t local_result[3];

  alloc_and_zero_two_words_1045c3bc(local_result + 1);

  /* low word: unsigned clamped difference */
  if (*src_lo_ptr < *src_hi_ptr) {
    local_result[1] = *src_hi_ptr - *src_lo_ptr;
  }
  else {
    local_result[1] = 0;
  }

  /* high word: unsigned clamped difference */
  if (src_lo_ptr[1] < src_hi_ptr[1]) {
    local_result[2] = src_hi_ptr[1] - src_lo_ptr[1];
  }
  else {
    local_result[2] = 0;
  }

  /* copy 8 bytes from local_result to intermediate stack buffer */
  loop_count = 8;
  do {
    loop_offset = loop_count - 4;
    *(uint32_t *)(((uint8_t *)stk_frame + 0x0) + loop_count) = *(uint32_t *)((int)local_result + loop_count);
    loop_count = loop_offset;
  } while (loop_offset != 0);

  free_heap_if_flagged_1045c402(local_result + 1, 2);

  /* copy 8 bytes from intermediate stack buffer to destination */
  loop_count = 8;
  do {
    loop_offset = loop_count - 4;
    *(uint32_t *)(loop_offset + (int)dest_ptr) = *(uint32_t *)(((uint8_t *)stk_frame + 0x0) + loop_count);
    loop_count = loop_offset;
  } while (loop_offset != 0);

  return;
}
