/* @k10d svc_diag_set_led_mode_2 @ 0x1046fd0c
 * Service diagnostics: set LED mode via diag_ctrl (passes 2 or 0).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_diag_set_led_mode_2(int param_1, int param_2)

{
  uint32_t mode;

  mode = 2;
  if (param_2 == 0) {
    mode = 0;
  }
  call_helper_with_stack_param_10462c8e(*(int **)(param_1 + 0x2c), mode);
}
