/* @k10d svc_diag_set_indicator_c @ 0x1046fd9e
 * Service diagnostics: set indicator C via diag_ctrl (passes 2 or 0xff).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_diag_set_indicator_c(int raw_self, int arg2)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  uint32_t val;

  val = 2;
  if (arg2 == 0) {
    val = 0xff;
  }
  call_helper_with_stack_param_10462cb2(self->diag_ctrl, val);
}
