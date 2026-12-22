/* @k10d dispatch_event_with_state_check_1036f384 @ 0x1036f384
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 027_sr_calibration_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sr_calibration.h"
#include "ui_screen_base.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_event_with_state_check_1036f384(cls_10557f3c *obj,int dispatch_enabled)

{
  bool should_dispatch;
  int state;
  uint32_t sram_block;
  
  should_dispatch = false;
  if ((dispatch_enabled != 0) &&
     ((((state = obj->field_0xb0, state == 0 || (state == 3)) ||
       ((state == 1 && (obj->field_0xb4 == 0)))) &&
      ((_DAT_80015d1c/*SDRAM*/ == 2 && (DAT_80015f14/*SDRAM*/ != '\0')))))) {
    should_dispatch = true;
  }
  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)(void *)obj->field_0x2c);
  if (should_dispatch) {
    sram_block = get_or_init_sram_block_1052b6fc();
    dispatch_event_with_two_helpers((void *)sram_block,0xfe,4);
    sram_block = get_or_init_sram_block_1052b6fc();
    call_three_helpers_on_struct_1052b72e((void *)sram_block,1,6);
  }
  else {
    sram_block = get_or_init_sram_block_1052b6fc();
    init_object_with_three_calls_1052b7a2((uint32_t *)sram_block);
  }
  return;
}
