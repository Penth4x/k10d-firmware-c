/* @k10d svc_vlens_set_ctrl_mode @ 0x10470714
 * ServiceCtrl: sets V-lens control mode based on param.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_vlens_set_ctrl_mode(int raw_self,int arg2)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  uint32_t mode;

  if (arg2 == 0) {
    mode = 0xff;
  }
  else {
    mode = 0x80;
  }
  call_helper_with_offset_args_10463110(self->diag_ctrl,mode);
}
