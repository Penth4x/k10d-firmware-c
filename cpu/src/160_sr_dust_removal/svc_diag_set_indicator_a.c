/* @k10d svc_diag_set_indicator_a @ 0x1046fd28
 * Service diagnostics: set indicator A via diag_ctrl (passes 1 or 0xff).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_diag_set_indicator_a(int param_1, int param_2)

{
  uint32_t val;

  val = 1;
  if (param_2 == 0) {
    val = 0xff;
  }
  call_helper_with_stack_param_10462cd6(svc_obj_get_diag_ctrl(param_1), val);
}
