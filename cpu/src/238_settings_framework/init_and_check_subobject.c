/* @k10d init_and_check_subobject @ 0x104ce7ea
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 238_settings_framework (unit names are model-proposed)
 * purpose:
 *   Initializes a sub-object at offset 8 and returns whether a check on offset 0x24 is
 *   positive.
 * summary:
 *   Calls rtos_task_alloc_and_create to initialize a 0x14-byte region at param_1+8 with
 *   parameters 0x1000 and 4. Then calls wait_flg_obj on param_1+0x24 with argument 0 and
 *   returns true if the result is greater than 0. The function acts as a virtual method
 *   (slot 2) of cls_105b9674, likely performing setup and a validity check on an object
 *   member.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"

bool init_and_check_subobject(cls_105b9674 *param_1)

{
  int iVar1;
  
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0x14,0x1000,4);
  iVar1 = rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x24), 0);
  return 0 < iVar1;
}
