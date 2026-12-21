/* @k10d init_object_with_four_helpers_10513fda @ 0x10513fda
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 273_ae_register_writer (unit names are model-proposed)
 * purpose:
 *   Initializes an object by calling four helper functions on its fields and setting a flag
 *   at offset 0x298.
 * summary:
 *   The function takes a pointer to an object (param_1) and performs initialization by
 *   calling four unnamed helper functions on specific offsets: 0x14, 0x34c, 0x344, and
 *   0x28. It then sets the 4-byte value at offset 0x298 to 1 and returns 1. The callees are
 *   not named, so their specific roles are unknown, but the pattern suggests a standard
 *   object initialization routine.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_mutex.h"
#include "rtos_task.h"
#include "rtos_cyclic.h"

/* WARNING: Struct "cls_105d624c": ignoring overlapping field "field_0x14" */

uint32_t init_object_with_four_helpers_10513fda(cls_105d624c *param_1)

{
  rtos_task_alloc_and_create((RtosTask *)(&((uint32_t *)&(param_1->field_0xc))[2]),0xd,0x1000,4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x34c), 0);
  rtos_mutex_create_auto((RtosMutex *)(void *)&param_1->field_0x344, 1, 0x1f);
  rtos_cyclic_create((RtosCyclic *)(&param_1->field_0x28),5);
  param_1->field_0x298 = 1;
  return 1;
}
