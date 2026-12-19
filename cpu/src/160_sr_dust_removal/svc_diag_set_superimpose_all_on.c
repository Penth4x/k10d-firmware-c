/* @k10d svc_diag_set_superimpose_all_on @ 0x1046fd44
 * Service diagnostics: set SUPERIMPOSE ALL ON via diag_ctrl (passes 10 or 0xff).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_diag_set_superimpose_all_on(int param_1, int param_2)

{
  uint32_t val;

  val = 10;
  if (param_2 == 0) {
    val = 0xff;
  }
  call_helper_with_stack_param_10462cb2(*(int **)(param_1 + 0x2c), val);
}
