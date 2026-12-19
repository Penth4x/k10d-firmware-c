/* @k10d svc_ctrl_on_cpucom_event @ 0x1046d584
 * ServiceCtrl: CPUCOM event handler — signals +0x44 bit 1 for events 0x1050001..0x1050007 & 0x1070001;
 * sets cancel flag +0x10 = 1 for event 0x1140002.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

uint32_t svc_ctrl_on_cpucom_event(int param_1, int param_2)

{
  if (param_2 <= 0x1050007) {
    if (param_2 >= 0x1050001) {
      set_flg_obj(svc_obj_get_done_flg(param_1), 0x1);
    }
  }
  else if (param_2 == 0x1070001) {
    set_flg_obj(svc_obj_get_done_flg(param_1), 0x1);
  }
  else if (param_2 == 0x1140002) {
    svc_obj_set_cancel_flag(param_1, 1);
  }
  return 0;
}
