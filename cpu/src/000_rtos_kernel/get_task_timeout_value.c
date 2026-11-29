/* @k10d get_task_timeout_value @ 0x10010424
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Retrieves the timeout value for a specific task from the kernel's timeout queue.
 * summary:
 *   Validates the task ID against the range defined by DAT_10011d42. Accesses a 16-byte
 *   structure at DAT_10011d08 + id*0x10. If the status field (offset -0x10) is -2, returns
 *   an error (0xffffffd6). If -1, treats the timeout as 0. Otherwise, copies the timeout
 *   value to the output pointer and returns 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "uitron.h"

uint32_t get_task_timeout_value(int task_id, short *timeout_out)

{
  short status;
  int entry_base;
  int timeout_val;
  uint32_t result;

  if ((task_id < 1) || (DAT_10011d42/*ROM*/ < task_id)) {
    result = E_ID;
  }
  else {
    /* status field: signed halfword at entry_base - 0x10 */
    status = *(short *)(DAT_10011d08/*ROM*/ + task_id * 0x10 - 0x10);
    if (status == -2) {
      result = E_NOEXS;
    }
    else {
      if (status == -1) {
        status = 0;
      }
      *timeout_out = status;
      entry_base = DAT_10011d08/*ROM*/ + task_id * 0x10;
      /* timeout field: 32-bit word at entry_base - 8 */
      timeout_val = *(int *)(entry_base - 8);
      if (timeout_val == entry_base - 8) {
        /* self-referencing sentinel: zero the 32-bit timeout slot */
        timeout_out[2] = 0;
        timeout_out[3] = 0;
      }
      else {
        *(int *)(timeout_out + 2) = timeout_val;
      }
      result = 0;
    }
  }
  return result;
}
