/* @k10d call_single_helper_1039c502 @ 0x1039c502
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single unnamed helper function and returns.
 * summary:
 *   This function is a thin wrapper that calls ui_screen_invalidate_event_ctx with no
 *   arguments. It has no local variables or additional logic. The role of the callee is
 *   unknown, so the specific subsystem cannot be determined.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void call_single_helper_1039c502(cls_105b4254 *param_1)

{
  ui_screen_invalidate_event_ctx((UiScreenBase *)(uintptr_t)param_1);
  return;
}
