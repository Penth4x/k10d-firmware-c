/* @k10d dispatch_object_state_update_1036e02a @ 0x1036e02a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on an object field and conditionally calls one of three state-update
 *   routines based on a flag.
 * summary:
 *   The function first calls ui_screen_request_sync_code4 with the value at offset 0x14 of the
 *   object passed in param_1. It then branches on param_2: if zero, it calls
 *   init_object_with_three_calls_1052b7a2 with the result of
 *   get_or_init_sram_block_1052b6fc; otherwise, it calls dispatch_event_with_two_helpers
 *   with arguments (0xfe, 4) and call_three_helpers_on_struct_1052b72e with arguments (1,
 *   6), each preceded by a call to get_or_init_sram_block_1052b6fc. The specific roles of
 *   the callees are unknown, but the pattern suggests a state-dependent update or
 *   initialization sequence.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "sr_calibration.h"
#include "ui_screen_base.h"

void dispatch_object_state_update_1036e02a(cls_10557ecc *mode_ctrl, int state_flag)

{
  uint32_t sram_block;

  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)(void *)mode_ctrl->field_0x14);
  if (state_flag == 0) {
    init_object_with_three_calls_1052b7a2((uint32_t *)get_or_init_sram_block_1052b6fc());
  }
  else {
    sram_block = get_or_init_sram_block_1052b6fc();
    dispatch_event_with_two_helpers((uint32_t *)sram_block, 0xfe, 4);
    sram_block = get_or_init_sram_block_1052b6fc();
    call_three_helpers_on_struct_1052b72e((uint32_t *)sram_block, 1, 6);
  }
}
