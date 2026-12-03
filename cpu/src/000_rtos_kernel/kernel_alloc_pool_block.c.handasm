/* @k10d kernel_alloc_pool_block @ 0x10010138
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Allocates a memory block from a specific kernel memory pool by searching its free list.
 * summary:
 *   Validates pool index and block count, then iterates through the pool's free list
 *   (linked via pointers at offset -0x1c) to find a suitable block. Calls
 *   allocate_heap_block_1000e82c to perform the actual allocation or split operation.
 *   Returns 0 on success or a negative error code (e.g., 0xffffffee for invalid pool,
 *   0xffffffef for invalid size).
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t kernel_alloc_pool_block(int pool_idx, void *req_size, uint32_t *out_block)

{
  int pool_state;
  int blk_unit;
  uint32_t ret;
  int pool_rec;
  int *cur_node;

  if ((pool_idx < 1) || (DAT_10011d3a/*ROM*/ < pool_idx)) {
    ret = E_ID;
  }
  else if ((int)req_size < 1) {
    ret = E_PAR;
  }
  else {
    pool_rec = DAT_10011cf8/*ROM*/ + pool_idx * 0x20;
    pool_state = (int)*(short *)(pool_rec + -0x20);
    if (pool_state == -2) {
      ret = E_NOEXS;
    }
    else if (*(void **)(pool_rec + -0x10) < req_size) {
      ret = E_PAR;
    }
    else {
      cur_node = *(int **)(pool_rec + -0x1c);
      blk_unit = *(int *)(pool_rec + -0xc);
      if ((pool_state == -1) ||
         ((*(short *)(pool_rec + -0x14) == 1 &&
          (*(short *)(_DAT_6a003758 * 0x44 + 0x6a001c00) < *(short *)(pool_state * 0x44 + 0x6a001c00)))))
      {
        for (; cur_node != (int *)(pool_rec + -0x1c); cur_node = (int *)*cur_node) {
          pool_state = allocate_heap_block_1000e82c(out_block, cur_node,
                        ((int)req_size + blk_unit + -1) / blk_unit, pool_idx);
          if (pool_state == 1) {
            return 0;
          }
        }
      }
      ret = E_TMOUT;
    }
  }
  return ret;
}
