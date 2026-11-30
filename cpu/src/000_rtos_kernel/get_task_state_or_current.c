/* @k10d get_task_state_or_current @ 0x1000e710
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 000_rtos_kernel (unit names are model-proposed)
 * purpose:
 *   Returns the state of a task given by param_1, or the current task state if param_1
 *   matches a special sentinel.
 * summary:
 *   The function checks if param_1 equals the global _DAT_6a003758. If it does, it calls
 *   the function at 0x1000d3ca (likely a kernel service to get the current task's state)
 *   and stores the result in *param_2. Otherwise, it treats param_1 as an index into the
 *   array at DAT_6a0018c0 and stores the value at that index in *param_2. This pattern is
 *   typical for a kernel API that can query the state of a specific task or the current
 *   task.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void get_task_state_or_current(int task_id, uint32_t *state_out)

{
  uint32_t current_state;

  if (task_id == (int16_t)_DAT_6a003758) {
    current_state = (*(code *)0x1000d3ca/*ROM*/)();
    *state_out = current_state;
  }
  else {
    *state_out = *(uint32_t *)((uint8_t *)&DAT_6a0018c0 + task_id * 4);
  }
  return;
}
