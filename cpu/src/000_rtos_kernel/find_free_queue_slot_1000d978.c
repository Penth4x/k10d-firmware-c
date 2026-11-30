/* @k10d find_free_queue_slot_1000d978 @ 0x1000d978
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Searches a fixed-size array of 14-byte entries for a slot marked -2 and dispatches the
 *   request to it.
 * summary:
 *   Validates that the low 12 bits of the first word in param_1 are zero, then either
 *   checks a specific index against a bound (DAT_10011d4c) or scans DAT_10011d40 entries at
 *   DAT_10011d04 for a value of -2. If a free slot is found, it calls initialize_queue_node
 *   with the slot index and the request pointer; otherwise it returns error codes -0x22 (no
 *   free slot) or -0xb (invalid request). The source module is identified as rtos_kernel,
 *   suggesting this manages a kernel-level resource or message queue.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

int find_free_queue_slot_1000d978(ushort *req)

{
  int slot_idx;
  int ret_code;

  if ((*req & 0xfffc) == 0) {
    if ((*req == 3) && (((short)req[1] < 1 || (DAT_10011d4c/*ROM*/ < (short)req[1])))) {
      ret_code = E_PAR;
    }
    else {
      slot_idx = 0;
      /* B-9: original dereferences DAT_10011d04 (ldi:32 0x10011d04,r12 / ld @r12,r3) */
      int queue_base = DAT_10011d04;
      if (0 < DAT_10011d40/*ROM*/) {
        do {
          if (*(short *)(queue_base + slot_idx * 0xe) == -2) {
            ret_code = (int)(short)((short)slot_idx + 1);
            break;
          }
          slot_idx = (int)(short)((short)slot_idx + 1);
        } while (slot_idx < DAT_10011d40/*ROM*/);
      }
      if (slot_idx < DAT_10011d40/*ROM*/) {
        initialize_queue_node((short)ret_code, req);
      }
      else {
        ret_code = E_NOID;
      }
    }
  }
  else {
    ret_code = E_RSATR;
  }
  return ret_code;
}
