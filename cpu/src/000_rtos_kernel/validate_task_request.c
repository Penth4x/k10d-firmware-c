/* @k10d validate_task_request @ 0x1000e344
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Validates a task index and request flags, returning specific error codes or dispatching
 *   a valid request.
 * summary:
 *   Checks if param_1 is within the range defined by DAT_10011d40. If valid, it inspects
 *   the flags in *param_2; if the lower 12 bits are zero, it checks a specific sub-
 *   condition involving param_2[1] and DAT_10011d4c. If the state at DAT_10011d04 +
 *   param_1*0xe is -2, it calls initialize_queue_node. Returns 0 on success or negative
 *   error codes (0xffffffee, 0xffffffef, 0xffffffd7, 0xfffffff5) on failure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t validate_task_request(int task_id, ushort *req_flags)
{
  uint32_t result;

  if ((task_id < 1) || (DAT_10011d40/*ROM*/ < task_id)) {
    result = E_ID;
  }
  else if ((*req_flags & 0xfffc) == 0) {
    if ((*req_flags == 3) && (((short)req_flags[1] < 1 || (DAT_10011d4c/*ROM*/ < (short)req_flags[1])))) {
      result = E_PAR;
    }
    else if (*(short *)((short)task_id * 0xe + DAT_10011d04/*ROM*/ + -0xe) == -2) {
      initialize_queue_node((short)task_id, req_flags);
      result = 0;
    }
    else {
      result = E_OBJ;
    }
  }
  else {
    result = E_RSATR;
  }
  return result;
}
