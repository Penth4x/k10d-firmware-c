/* @k10d svc_diag_set_led_mode_2 @ 0x1046fd0c
 * Service diagnostics: set LED mode via diag_ctrl (passes 2 or 0).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_diag_set_led_mode_2(int raw_self, int arg2)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  uint32_t mode;

  mode = 2;
  if (arg2 == 0) {
    mode = 0;
  }
  call_helper_with_stack_param_10462c8e(self->diag_ctrl, mode);
}
