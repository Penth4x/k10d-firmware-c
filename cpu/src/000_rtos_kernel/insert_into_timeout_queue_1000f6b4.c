/* @k10d insert_into_timeout_queue_1000f6b4 @ 0x1000f6b4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Inserts a timeout queue node at the position specified by param_1, linking it into the
 *   list if the node is not already active.
 * summary:
 *   The function writes fields from the source structure (param_2) into a slot in the
 *   global timeout queue array (DAT_10011cf4) indexed by param_1. It sets the node's self-
 *   pointer if the status bits (bits 1 and 2 of the first word) are clear, indicating the
 *   node is not currently in the queue. Otherwise, it calls
 *   insert_into_timeout_queue_1000fcd4 to handle the insertion into the active list. This
 *   is consistent with the µITRON/REALOS timeout queue management described in the project
 *   brief.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void insert_into_timeout_queue_1000f6b4(short slot_index, ushort *src_tcb)

{
  int slot_offset;

  slot_offset = slot_index * 0x1c;

  /* Copy TCB fields into the queue slot (base = *(uint32_t *)0x10011cf4) */
  *(uint32_t *)(DAT_10011cf4/*ROM*/ + slot_offset - 0x14) = *(uint32_t *)(src_tcb + 8);
  *(uint32_t *)(DAT_10011cf4/*ROM*/ + slot_offset - 0xc)  = *(uint32_t *)(src_tcb + 6);
  *(ushort  *)(DAT_10011cf4/*ROM*/ + slot_offset - 0xe)  = *src_tcb;
  *(short   *)(DAT_10011cf4/*ROM*/ + slot_offset - 0x10) = slot_index;
  *(uint32_t *)(DAT_10011cf4/*ROM*/ + slot_offset - 8)   = *(uint32_t *)(src_tcb + 4);
  *(uint32_t *)(DAT_10011cf4/*ROM*/ + slot_offset - 4)   = *(uint32_t *)(src_tcb + 2);

  /* bits 1-2 of TCB status word: 0 = not yet in queue, non-zero = already linked */
  if ((*src_tcb & 6) == 0) {
    /* self-link: store constant -28 (0xFFFFFFE4) at slot_offset - 0x38 */
    *(int *)(DAT_10011cf4/*ROM*/ + slot_offset - 0x38) = -28;
  }
  else {
    insert_into_timeout_queue_1000fcd4((uint32_t *)(DAT_10011cf4/*ROM*/ + slot_offset - 0x1c));
  }
  return;
}
