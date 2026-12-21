/* @k10d init_object_with_two_helpers_1042619a @ 0x1042619a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 101_parameter_event_handler (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling two helper functions on fields at offsets 0x2c and 8.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs two initialization
 *   steps. It first calls wait_flg_obj on the field at offset 0x2c with a zero argument. It
 *   then calls rtos_task_alloc_and_create on the field at offset 8 with arguments 0xf,
 *   0x1000, and 4. Finally, it returns 1. The specific roles of the callees and the object
 *   type are not determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"

uint32_t init_object_with_two_helpers_1042619a(cls_1059df50 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x2c), 0);
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2c1c),0xf,0x1000,4);
  return 1;
}
