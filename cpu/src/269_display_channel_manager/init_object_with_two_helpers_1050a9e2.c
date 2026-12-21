/* @k10d init_object_with_two_helpers_1050a9e2 @ 0x1050a9e2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 269_display_channel_manager (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helper functions on its fields at offsets 0x28 and
 *   8.
 * summary:
 *   The function takes a pointer to an object (param_1) and calls wait_flg_obj on the field
 *   at offset 0x28 with a zero argument. It then calls rtos_task_alloc_and_create on the
 *   field at offset 8 with arguments 0x10, 0x1000, and 4. It returns 1. The specific roles
 *   of the callees and the object fields are not determinable from the provided
 *   information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"

uint32_t init_object_with_two_helpers_1050a9e2(cls_105d5470 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x28), 0);
  rtos_task_alloc_and_create((RtosTask *)&param_1->field_0x8,0x10,0x1000,4);
  return 1;
}
