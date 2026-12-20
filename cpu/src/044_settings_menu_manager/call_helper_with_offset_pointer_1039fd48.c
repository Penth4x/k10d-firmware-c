/* @k10d call_helper_with_offset_pointer_1039fd48 @ 0x1039fd48
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 044_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Passes a pointer to param_1+8 to a single helper function.
 * summary:
 *   The function takes an integer parameter, adds 8 to it to form a pointer, and passes
 *   that pointer to ui_screen_request_sync_code4. It performs no other operations and returns
 *   void. The role of the callee is unknown, so the specific subsystem cannot be
 *   determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void call_helper_with_offset_pointer_1039fd48(cls_105992d4 *param_1)

{
  ui_screen_request_sync_code4((UiScreenBase *)(uintptr_t)&param_1->field_0x8);
  return;
}
