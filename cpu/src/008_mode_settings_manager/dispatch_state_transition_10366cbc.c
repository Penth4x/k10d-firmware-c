/* @k10d dispatch_state_transition_10366cbc @ 0x10366cbc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 008_mode_settings_manager (unit names are model-proposed)
 * purpose:
 *   Dispatches a state machine transition based on a field at offset 0x4c, bracketed by
 *   flag checks.
 * summary:
 *   The function reads a state value from offset 0x4c of the input object and branches on
 *   values 1 through 4, calling different helper functions
 *   (set_object_flags_via_virtual_calls, transition_mode_state, dispatch_six_mode_cases)
 *   for each case. It wraps the dispatch logic with calls to ui_screen_get_active_byte and
 *   ui_screen_dispatch_state_update on a sub-object at offset 0x20, likely managing a
 *   lock or status flag. If the state is 0 or unrecognized, it calls
 *   read_two_shorts_from_param2_103674ca with a pointer to offset 0x280.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_state_transition_10366cbc(cls_105577f8 *mode_ctx)

{
  int state;
  char status_byte;
  uint32_t *sub_obj;

  sub_obj = &mode_ctx->field_0x20;
  status_byte = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)sub_obj);
  if (status_byte != '\0') {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)sub_obj, 1);
  }
  state = mode_ctx->field_0x4c;
  if (state != 0) {
    if (state == 1) {
      set_object_flags_via_virtual_calls(sub_obj, 0);
      transition_mode_state(sub_obj, mode_ctx->field_0x18);
      dispatch_six_mode_cases(mode_ctx);
      goto LAB_10366d4a;
    }
    if (state == 2) {
      set_object_flags_via_virtual_calls(sub_obj, 1);
      goto LAB_10366d4a;
    }
    if (state == 3) {
      transition_mode_state(sub_obj, mode_ctx->field_0x18);
      dispatch_six_mode_cases(mode_ctx);
    }
    else {
      if (state != 4) goto LAB_10366d4a;
      dispatch_six_mode_cases(mode_ctx);
    }
  }
  read_two_shorts_from_param2_103674ca(mode_ctx, &mode_ctx->field_0x280);
LAB_10366d4a:
  status_byte = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)sub_obj);
  if (status_byte != '\0') {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)sub_obj, 0);
  }
  return;
}
