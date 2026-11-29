/* @k10d write_task_control_block_entry @ 0x1000f94c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Writes a 10-byte task control block entry into a kernel table at an index given by
 *   param_1.
 * summary:
 *   The function computes an offset of param_1 * 10 from the base DAT_10011d14 and writes
 *   five 16-bit fields. It sets the first two fields to 0xffff, then copies the low and
 *   high halves of the 32-bit values at param_2[0] and param_2[1] into the remaining three
 *   fields. This matches the structure of a µITRON task control block (TCB) entry, where
 *   0xffff often represents an invalid task ID or empty slot, and the other fields hold
 *   task attributes or pointers. The function is part of the rtos_kernel module, consistent
 *   with kernel-level task management operations.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void write_task_control_block_entry(short slot_index, uint16_t *src)
{
  int byte_offset;

  byte_offset = slot_index * 10;
  *(uint16_t *)(DAT_10011d14/*ROM*/ + byte_offset - 10) = 0xffff;
  *(uint16_t *)(DAT_10011d14/*ROM*/ + byte_offset - 8)  = 0xffff;
  *(uint16_t *)(DAT_10011d14/*ROM*/ + byte_offset - 4)  = (uint16_t)*(uint32_t *)(src + 2);
  *(uint16_t *)(DAT_10011d14/*ROM*/ + byte_offset - 6)  = src[0];
  *(uint16_t *)(DAT_10011d14/*ROM*/ + byte_offset - 2)  = (uint16_t)*(uint32_t *)(src + 4);
}
