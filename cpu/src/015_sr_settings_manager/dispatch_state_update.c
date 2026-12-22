/* @k10d dispatch_state_update @ 0x1036a83c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 015_sr_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sr_calibration.h"
#include "ui_screen_base.h"

void dispatch_state_update(cls_10557b38 *obj, int state_code)

{
  bool needs_sram_init;
  uint32_t sram_block;
  uint32_t *sram_block_ptr;

  needs_sram_init = false;
  if ((state_code != 0) &&
      (*(uint32_t *)((int)obj + 0xb0) == 2) &&
      (*(uint8_t *)((int)obj + 0x2a8) != 0)) {
    needs_sram_init = true;
  }
  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&obj->field_0x14);
  if (needs_sram_init) {
    sram_block = get_or_init_sram_block_1052b6fc();
    dispatch_event_with_two_helpers((void *)sram_block, 0xfe, 4);
    sram_block = get_or_init_sram_block_1052b6fc();
    call_three_helpers_on_struct_1052b72e((void *)sram_block, 1, 6);
  }
  else {
    sram_block_ptr = (uint32_t *)get_or_init_sram_block_1052b6fc();
    init_object_with_three_calls_1052b7a2(sram_block_ptr);
  }
  return;
}
