/* @k10d svc_ctrl_on_cpucom_event @ 0x1046d584
 * ServiceCtrl: CPUCOM event handler — signals +0x44 bit 1 for events 0x1050001..0x1050007 & 0x1070001;
 * sets cancel flag +0x10 = 1 for event 0x1140002.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

uint32_t svc_ctrl_on_cpucom_event(int raw_self, int arg2)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  if (arg2 <= 0x1050007) {
    if (arg2 >= 0x1050001) {
      set_flg_obj(self->done_flg, 0x1);
    }
  }
  else if (arg2 == 0x1070001) {
    set_flg_obj(self->done_flg, 0x1);
  }
  else if (arg2 == 0x1140002) {
    self->cancel_flag = 1;
  }
  return 0;
}
