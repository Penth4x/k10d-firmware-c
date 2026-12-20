/* @k10d initialize_object_with_three_calls_103a0e62 @ 0x103a0e62
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 044_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

uint32_t initialize_object_with_three_calls_103a0e62(cls_1056482c *param_1)

{
  ui_screen_process_pair_array();
  ui_screen_clear_pair_array((uint32_t)&param_1->field5_0x8);
  clear_struct_field_at_offset_8((cls_10564e90 *)param_1);
  return 0;
}
