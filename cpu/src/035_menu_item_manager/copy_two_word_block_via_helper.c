/* @k10d copy_two_word_block_via_helper @ 0x103891e6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void copy_two_word_block_via_helper(void)

{
  int idx_next;
  int idx;
  uintptr_t unused_sp;
  int dst_base;
  uint32_t pair_buf[3];

  /* Allocate a two-word pair at pair_buf+1 (ctx-8 in original) */
  alloc_two_word_pair_1045c3dc(pair_buf + 1, 0x100, 0xc0);

  /* Copy 2 words from pair_buf (ctx-8,ctx-4) down to stack0xffffffe4 (ctx-16,ctx-12) */
  idx = 8;
  do {
    idx_next = idx - 4;
    *(uint32_t *)(&stack0xffffffe4 + idx) = *(uint32_t *)((int)pair_buf + idx);
    idx = idx_next;
  } while (idx_next != 0);

  /* Free the allocated pair */
  free_heap_if_flagged_1045c402(pair_buf + 1, 2);

  /* Copy 2 words from stack0xffffffe4 (ctx-16,ctx-12) up to *(ctx+8) destination */
  idx = 8;
  do {
    idx_next = idx - 4;
    *(uint32_t *)(idx_next + dst_base) = *(uint32_t *)(&stack0xffffffe4 + idx);
    idx = idx_next;
  } while (idx_next != 0);
  return;
}
