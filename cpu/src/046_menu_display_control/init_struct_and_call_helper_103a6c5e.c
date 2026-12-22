/* @k10d init_struct_and_call_helper_103a6c5e @ 0x103a6c5e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 046_menu_display_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sr_calibration.h"
#include "ui_screen_base.h"

uint32_t init_struct_and_call_helper_103a6c5e(cls_10565040 *param_1)

{
  uint32_t *puVar1;
  
  puVar1 = (uint32_t *)get_or_init_sram_block_1052b6fc();
  init_object_with_three_calls_1052b7a2(puVar1);
  ui_screen_process_pair_array();
  param_1->field_0x40 = 0x0;
  param_1->field_0x48 = 0x0;
  *(uint8_t *)((uint8_t *)param_1 + 0x44) = 0x0;
  *(uint8_t *)((uint8_t *)param_1 + 0x45) = 0x0;
  *(uint8_t *)((uint8_t *)param_1 + 0x46) = 0x0;
  clear_struct_field_at_offset_8((cls_10564e90 *)param_1);
  return 0;
}
