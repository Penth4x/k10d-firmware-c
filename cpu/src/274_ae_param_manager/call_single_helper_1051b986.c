/* @k10d call_single_helper_1051b986 @ 0x1051b986
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 274_ae_param_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single unnamed helper function and returns.
 * summary:
 *   The function consists solely of a call to gui_leaf_render with
 *   no arguments and no local state manipulation. It acts as a thin wrapper or thunk around
 *   the callee. No camera-specific behavior or side effects are visible in this function's
 *   own code.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_leaf.h"

void call_single_helper_1051b986(cls_105d67fc *param_1)

{
  gui_leaf_render((GuiLeaf *)(void *)(param_1));
  return;
}
