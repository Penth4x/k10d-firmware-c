/* @k10d set_flag_on_object_at_offset_0x70_104dee68 @ 0x104dee68
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 249_param_node_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
/* WARNING: Struct "cls_105bb314": ignoring overlapping field "field_0x8" */

uint32_t set_flag_on_object_at_offset_0x70_104dee68(cls_105bb314 *param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)param_1->field_0x70), *(uint32_t *)((int)param_1 + 0x50));
  return 1;
}
