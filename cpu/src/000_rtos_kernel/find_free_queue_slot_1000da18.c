/* @k10d find_free_queue_slot_1000da18 @ 0x1000da18
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates a queue descriptor and locates the first free slot in a fixed-size table.
 * summary:
 *   Checks that the descriptor's type field is zero and that its start/end indices are
 *   valid and ordered. It then scans a global table of 10-byte entries (DAT_10011d14) for a
 *   slot marked -2 (free) up to the count in DAT_10011d48. If a free slot is found, it
 *   calls write_task_control_block_entry with the slot index and the descriptor; otherwise
 *   it returns error codes (-0x22, -0x11, or -0xb) for no free slot, invalid indices, or
 *   invalid type.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_queue_slot_1000da18(ushort *qdesc)

{
  uint end_idx;
  int slot_idx;
  int ret_code;

  if ((*qdesc & 0xfffe) == 0) {
    /* qdesc+4 = start index, qdesc+8 = end index (ushort* stride) */
    if ((((*(uint *)(qdesc + 2) < 0x10000) &&
         (end_idx = *(uint *)(qdesc + 4), end_idx != 0)) &&
        (end_idx < 0x10000)) &&
        (*(uint *)(qdesc + 2) <= end_idx)) {

      slot_idx = 0;
      if (0 < DAT_10011d48/*ROM*/) {
        do {
          if (*(short *)(slot_idx * 10 + DAT_10011d14/*ROM*/) == -2) {
            ret_code = (int)(short)((short)slot_idx + 1);
            break;
          }
          slot_idx = (int)(short)((short)slot_idx + 1);
        } while (slot_idx < DAT_10011d48/*ROM*/);
      }
      if (slot_idx < DAT_10011d48/*ROM*/) {
        write_task_control_block_entry((short)ret_code, qdesc);
      }
      else {
        ret_code = E_NOID;
      }
    }
    else {
      ret_code = E_PAR;
    }
  }
  else {
    ret_code = E_RSATR;
  }
  return ret_code;
}
