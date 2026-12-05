/* @k10d add_two_structs_into_param1 @ 0x1045c444
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 129_settings_pair_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Type propagation algorithm not settling */

void add_two_structs_into_param1(void *dst, int *src_a, int *src_b)

{
  uint32_t stk_frame[2];   /* frame slots Ghidra left untyped (stack0xffffffe0..) */
  int next_off;
  int off;
  int pair_buf[3];

  alloc_and_zero_two_words_1045c3bc(pair_buf + 1);
  pair_buf[1] = *src_a + *src_b;
  pair_buf[2] = src_a[1] + src_b[1];
  off = 8;
  do {
    next_off = off + -4;
    *(uint32_t *)(((uint8_t *)stk_frame + 0x0) + off) = *(uint32_t *)((int)pair_buf + off);
    off = next_off;
  } while (next_off != 0);
  free_heap_if_flagged_1045c402(pair_buf + 1, 2);
  off = 8;
  do {
    next_off = off + -4;
    *(uint32_t *)(next_off + (int)dst) = *(uint32_t *)(((uint8_t *)stk_frame + 0x0) + off);
    off = next_off;
  } while (next_off != 0);
  return;
}
