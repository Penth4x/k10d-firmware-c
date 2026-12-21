/* @k10d initialize_object_with_four_calls @ 0x103abed6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 047_debug_scaling_menu (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "rtos_alarm.h"
#include "ui_screen_base.h"

uint32_t initialize_object_with_four_calls(cls_10565770 *param_1)

{
  ui_screen_remove_table_entry(&param_1->field5_0x8,0);
  ui_screen_remove_table_entry(&param_1->field5_0x8,1);
  rtos_alarm_stop((void *)&param_1->field_0x40);
  clear_struct_field_at_offset_8((cls_10564e90 *)param_1);
  return 0;
}
