/* @k10d svc_diag_set_indicator_a @ 0x1046fd28
 * Service diagnostics: set indicator A via diag_ctrl (passes 1 or 0xff).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_diag_set_indicator_a(int raw_self, int arg2)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  uint32_t val;

  val = 1;
  if (arg2 == 0) {
    val = 0xff;
  }
  call_helper_with_stack_param_10462cd6(self->diag_ctrl, val);
}
