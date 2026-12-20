/* @k10d svc_screen_base_on_exit @ 0x10486794
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 180_menu_manager (unit names are model-proposed)
 * purpose:
 *   Invokes a single helper function with the provided parameter and returns.
 * summary:
 *   This function is a thin wrapper that passes its single integer argument directly to
 *   svc_screen_disable_display. It performs no other operations, local variable
 *   manipulation, or state changes. The specific role of the underlying helper is unknown
 *   as it is not named.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_screen_base_on_exit(cls_105b2e98 *param_1)

{
  svc_screen_disable_display((int)param_1);
  return;
}
