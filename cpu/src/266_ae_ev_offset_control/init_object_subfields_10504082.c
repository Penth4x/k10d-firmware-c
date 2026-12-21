/* @k10d init_object_subfields_10504082 @ 0x10504082
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 266_ae_ev_offset_control (unit names are model-proposed)
 * purpose:
 *   Initializes two sub-fields of an object by calling two helper functions with fixed
 *   parameters.
 * summary:
 *   The function takes an object pointer (param_1) and calls wait_flg_obj on the field at
 *   offset 0x2c with a zero argument. It then calls rtos_task_alloc_and_create on the field
 *   at offset 8 with arguments 0xf, 0x1000, and 4. It returns 1. The specific roles of the
 *   callees and the object fields are not determinable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_event_flag.h"
#include "rtos_task.h"

uint32_t init_object_subfields_10504082(cls_105d4ed8 *param_1)

{
  rtos_event_flag_create_auto((RtosEventFlag *)(void *)(&param_1->field_0x2c), 0);
  rtos_task_alloc_and_create((RtosTask *)(&param_1->base_105a2b50.base_105a2c1c),0xf,0x1000,4);
  return 1;
}
