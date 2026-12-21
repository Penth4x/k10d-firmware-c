/* @k10d init_object_subfields_103b8a18 @ 0x103b8a18
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * purpose:
 *   Initializes three sub-fields of an object by calling three helper functions on offsets
 *   0x1c, 0x48, and 0x40.
 * summary:
 *   The function takes a pointer to an object and calls rtos_task_alloc_and_create on the
 *   field at offset 0x1c with parameters 0x10, 0x2000, and 4. It then calls wait_flg_obj on
 *   the field at offset 0x48 with a zero argument, and finally calls rtos_alarm_create
 *   on the field at offset 0x40. It returns 1. The specific roles of the callees are
 *   unknown, but the pattern suggests initialization or configuration of object members.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"
#include "rtos_alarm.h"

uint32_t init_object_subfields_103b8a18(cls_10594c54 *param_1)

{
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2c1c),0x10,0x2000,4);
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x48), 0);
  rtos_alarm_create((RtosAlarm *)(&param_1->field_0x40));
  return 1;
}
