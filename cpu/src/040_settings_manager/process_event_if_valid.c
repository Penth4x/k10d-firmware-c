/* @k10d process_event_if_valid @ 0x10392bfa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Validates an event object and, if successful, dispatches it through a sequence of
 *   handler calls.
 * summary:
 *   The function calls forward_three_args_via_helper to validate or extract data from
 *   param_1 into local stack variables. If the validation returns non-zero, it proceeds to
 *   call set_three_fields_at_offset_c with the extracted data, followed by
 *   call_three_init_helpers_10392d02, a call to ui_screen_request_sync_code4 using a pointer from
 *   param_1+8, and finally two additional functions get_or_create_sram_object_1040a240 and
 *   init_object_flag_and_subobj. The specific subsystem is not identifiable from the
 *   available callee names.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void process_event_if_valid(void *param_1)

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
  iVar1 = forward_three_args_via_helper(param_1,&frame_.bStack_9,&frame_.auStack_14[0],&frame_.auStack_14[1]);
  if (iVar1 != 0) {
    set_three_fields_at_offset_c(param_1,(uint)frame_.bStack_9,(short)frame_.auStack_14[0],(short)frame_.auStack_14[1]);
    call_three_init_helpers_10392d02(param_1);
    ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)*(void **)((int)param_1 + 8));
    init_object_flag_and_subobj((uint32_t)get_or_create_sram_object_1040a240());
  }
  return;
}
