/* @k10d init_timeout_queue_node @ 0x10011cf8
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Initializes a timeout queue node structure at a calculated offset in DAT_10011cf8 using
 *   parameters from param_2.
 * summary:
 *   The function calculates an index based on param_1 and writes a series of fields to a
 *   structure located at DAT_10011cf8 + (param_1 * 0x20) - 0x20. It sets up a doubly-linked
 *   list node (self-referencing pointers) and stores calculated values derived from param_2
 *   fields (offsets 2, 4, 6) and param_3. The source module is identified as rtos_kernel,
 *   and the structure layout (linked list pointers, timeout values) is consistent with a
 *   timeout queue or timer management structure in a µITRON/REALOS kernel.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void init_timeout_queue_node(int slot_index, uint16_t *timer_req, void *node_ptr)

{
  uint tick_count;
  int period;
  int slot_byte_offset;
  uint node_offset;

  period = *(int *)(timer_req + 6);
  tick_count = (*(int *)(timer_req + 2) - 4U) / (period + 4U);
  slot_byte_offset = slot_index * 0x20;

  *(uint16_t *)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x20) = 0xffff;
  *(uint16_t *)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x1e) = 0xffff;
  *(uint16_t *)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x14) = *timer_req;

  if (*(int *)(timer_req + 4) == 0) {
    *(ushort *)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x14) |= 0x8000;
  }

  *(uint32_t *)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0xc) = *(uint32_t *)(timer_req + 6);
  *(uint32_t *)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x10) = tick_count * *(int *)(timer_req + 6);
  *(void **)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 8) = node_ptr;
  *(void **)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x1c) = node_ptr;
  *(void **)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x18) = node_ptr;

  /* (tick_count * period) >> 2 << 2 — clears low 2 bits (4-byte alignment) */
  node_offset = tick_count * period & 0xfffffffc;
  *(uint32_t *)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 4) = (int)node_ptr + node_offset;

  /* Self-referencing doubly-linked list: node points to itself in both directions */
  **(int **)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x1c) = DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x1c;
  *(int *)(*(int *)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x1c) + 4) = DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x1c;
  *(uint32_t *)(*(int *)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x1c) + 8) = 0;
  *(uint32_t *)(*(int *)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x1c) + 0xc) = tick_count;

  /* Link the node into the timeout chain at the computed offset */
  {
    int node_base = *(int *)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 0x1c);
    *(int *)(node_offset + node_base - 4) = node_base;
  }

  *(uint32_t *)(*(int *)(DAT_10011cf8/*ROM*/ + slot_byte_offset - 4) + tick_count * 4) = 0x80000000;
  return;
}
