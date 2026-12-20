/* @k10d call_helper_with_zero_1039c4e2 @ 0x1039c4e2
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 040_settings_manager (unit names are model-proposed)
 * purpose:
 *   Forwards its single argument to ui_screen_stub_true with a second argument of
 *   0.
 * summary:
 *   A one-line wrapper that calls ui_screen_stub_true(param_1, 0) and returns. No
 *   local state is modified and no other side effects are visible. The role of
 *   ui_screen_stub_true is unknown, so the subsystem cannot be inferred.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void call_helper_with_zero_1039c4e2(uint32_t param_1)

{
  ui_screen_stub_true(param_1,0);
  return;
}
