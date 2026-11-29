/* @k10d clear_task_flag_bits @ 0x1000e1d0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Clears specific bits in a task control block's flag field based on a bitmask.
 * summary:
 *   Validates the task ID against a global limit (DAT_10011d46) and checks for a specific
 *   state (-2) in the TCB. If valid, it performs a bitwise AND with the inverse of the
 *   provided mask (param_2) on the flag field located at offset -4 within the 12-byte TCB
 *   structure. Returns 0 on success or error codes 0xffffffee and 0xffffffd6 on failure.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t clear_task_flag_bits(int task_id, uint keep_mask)

{
  uint32_t result;
  int tcb_addr;

  if ((task_id < 1) || (DAT_10011d46/*ROM*/ < task_id)) {
    result = E_ID;
  }
  else {
    /* TCB array base is a pointer stored at 0x10011d10; each entry is 12 bytes */
    tcb_addr = DAT_10011d10/*ROM*/ + (short)task_id * 0xc;
    /* state field at offset -12 (last word of previous entry / header) */
    if (*(short *)(tcb_addr + -0xc) == -2) {
      result = E_NOEXS;
    }
    else if (keep_mask == 0xffffffff) {
      result = 0;
    }
    else {
      /* flag field at offset -4 within the 12-byte TCB */
      *(uint *)(tcb_addr + -4) = *(uint *)(tcb_addr + -4) & keep_mask;
      result = 0;
    }
  }
  return result;
}
