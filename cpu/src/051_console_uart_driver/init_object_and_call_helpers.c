/* @k10d init_object_and_call_helpers @ 0x103b6416
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 051_console_uart_driver (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void init_object_and_call_helpers(cls_10566724 *param_1)

{
  param_1->field_0x54 = 0;
  param_1->field_0x55 = '\0';
  ui_screen_clear_pair_array((int)&param_1->field5_0x8);
  ui_screen_process_pair_array();
  clear_struct_field_at_offset_8((cls_10564e90 *)param_1);
  return;
}
