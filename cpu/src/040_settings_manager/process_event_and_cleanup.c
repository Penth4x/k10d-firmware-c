/* @k10d process_event_and_cleanup @ 0x10392c56
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Processes an event via a helper and performs cleanup if the helper succeeds.
 * summary:
 *   The function calls forward_three_args_to_helper_10394a5e with the input parameter and
 *   three stack-allocated output variables (initialized to 0). If
 *   forward_three_args_to_helper_10394a5e returns 0 (success), it calls
 *   set_three_fields_at_offset_c with the input and the three output values, then calls
 *   call_three_init_helpers_10392d02, ui_screen_request_sync_code4(with a pointer from offset 8
 *   of the input), get_or_create_sram_object_1040a240, and init_object_flag_and_subobj. The
 *   specific subsystem is not identifiable from the available information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void process_event_and_cleanup(void *param_1)

{
  int iVar1;
  /* stock frame offsets 0x14..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_14[2];
    uint8_t pad_0_[3];
    byte bStack_9;
  } frame_;
  frame_.bStack_9 = 0;
  frame_.auStack_14[0] = 0;
  frame_.auStack_14[1] = 0;
  iVar1 = forward_three_args_to_helper_10394a5e(param_1,&frame_.bStack_9,&frame_.auStack_14[0],&frame_.auStack_14[1]);
  if (iVar1 != 0) {
    set_three_fields_at_offset_c(param_1,(uint)frame_.bStack_9,(short)frame_.auStack_14[0],(short)frame_.auStack_14[1]);
    call_three_init_helpers_10392d02(param_1);
    ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)*(void **)((int)param_1 + 8));
    init_object_flag_and_subobj((uint32_t)get_or_create_sram_object_1040a240());
  }
  return;
}
