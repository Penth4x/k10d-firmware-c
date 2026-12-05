/* @k10d copy_struct_via_stack @ 0x1045bffe
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * purpose:
 *   Copies an 8-byte structure from param_2 to param_1 using stack temporaries and helper
 *   calls.
 * summary:
 *   The function initializes a stack buffer via alloc_two_word_pair_1045c3dc, processes
 *   param_2 into a local variable via copy_four_words_from_source_1045bfe8, and combines
 *   them with add_two_structs_into_param1. It then performs a series of 4-byte memory moves
 *   to transfer data from the stack to param_1, calling free_heap_if_flagged_1045c402 on
 *   the intermediate buffers. The specific data semantics are unclear as the callees are
 *   unnamed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* dest = src's (x2, y2) + (1, 1): the size of the rectangle at src.
 * Stock keeps the sum in one frame slot and moves it through two more before copying it out; the
 * decompile expressed those moves as reads before/after a split local array (garbage in C). */
void copy_struct_via_stack(void *dest,void *src)

{
  uint32_t one[2];                 /* the pair (1, 1) */
  uint32_t pair[2];                /* copy_four_words_from_source: 8 bytes from src */
  uint32_t sum[2];                 /* pair + one */
  uint32_t result[2];

  alloc_two_word_pair_1045c3dc(one,1,1);
  copy_four_words_from_source_1045bfe8(pair,src);
  add_two_structs_into_param1(sum,(int *)pair,(int *)one);
  result[0] = sum[0];
  result[1] = sum[1];
  free_heap_if_flagged_1045c402(sum,2);
  free_heap_if_flagged_1045c402(pair,2);
  free_heap_if_flagged_1045c402(one,2);
  ((uint32_t *)dest)[0] = result[0];
  ((uint32_t *)dest)[1] = result[1];
  return;
}
