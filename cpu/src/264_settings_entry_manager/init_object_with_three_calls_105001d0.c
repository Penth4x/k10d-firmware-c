/* @k10d init_object_with_three_calls_105001d0 @ 0x105001d0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 264_settings_entry_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_alarm.h"
#include "async_listener_slot.h"

/* WARNING: Struct "cls_105d4c70": ignoring multiple overlapping fields */

void init_object_with_three_calls_105001d0(cls_105d4c70 *param_1)

{
  toggle_pointer_field_flags((uint32_t)param_1);
  rtos_alarm_stop((RtosAlarm *)(&((uint32_t *)&(param_1->field_0x4))[2]));
  async_listener_slot_notify((AsyncListenerSlot *)(AsyncListenerSlot *)&param_1->field_0x1c,0xe00004,9);
  return;
}
