/* @k10d call_two_offsets_on_two_members @ 0x10516e8c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes rtos_task_start on two pointer members of the object with fixed offsets.
 * summary:
 *   Reads the 4-byte members at offsets 4 and 0xc of the object passed in param_1. Calls
 *   rtos_task_start with the first member plus 0x14, then with the second member plus
 *   0xc. No other side effects are visible in the pseudocode.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_task.h"

void call_two_offsets_on_two_members(cls_105d6450 *param_1)

{
  rtos_task_start((cls_105a2c1c *)((param_1->field_0x4 + 0x14)));
  rtos_task_start((cls_105a2c1c *)((param_1->field_0xc + 0xc)));
  return;
}
