/* @k10d call_helper_with_offset_eight_1039fd9e @ 0x1039fd9e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 044_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Passes param_1 plus 8 to a single helper function and returns.
 * summary:
 *   The function takes one integer argument, adds 8 to it, and forwards the result to
 *   ui_screen_invalidate_event_ctx. No other operations, globals, or side effects are
 *   visible in the pseudocode. The role of the callee is unknown, so the behavior is
 *   described mechanically.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void call_helper_with_offset_eight_1039fd9e(cls_105992d4 *param_1)

{
  ui_screen_invalidate_event_ctx((UiScreenBase *)(uintptr_t)(cls_105b4254 *)&param_1->field_0x8);
  return;
}
