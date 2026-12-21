/* @k10d set_flag_at_offset_0xcc @ 0x1039e3be
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 042_debug_menu_state (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

#include "rtos_event_flag.h"
void set_flag_at_offset_0xcc(cls_10564150 *param_1)

{
  rtos_event_flag_set((RtosEventFlag *)(void *)((void *)&param_1->field_0xcc), 0x80);
  return;
}
