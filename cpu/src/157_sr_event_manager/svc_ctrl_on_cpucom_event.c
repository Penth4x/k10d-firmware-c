/* @k10d svc_ctrl_on_cpucom_event @ 0x1046d584
 * ServiceCtrl: CPUCOM event handler — signals +0x44 bit 1 for events 0x1050001..0x1050007 & 0x1070001;
 * sets cancel flag +0x10 = 1 for event 0x1140002.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t svc_ctrl_on_cpucom_event(int param_1, int param_2)

{
  if (param_2 != 0x1050005) {
    if (param_2 < 0x1050006) {
      if (((param_2 != 0x1050001) && (param_2 != 0x1050002)) &&
         ((param_2 != 0x1050003 && (param_2 != 0x1050004)))) {
        return 0;
      }
    }
    else if (((param_2 != 0x1050006) && (param_2 != 0x1050007)) && (param_2 != 0x1070001)) {
      if (param_2 != 0x1140002) {
        return 0;
      }
      *(uint8_t *)(param_1 + 0x10) = 1;
      return 0;
    }
  }
  set_flg_obj((uint32_t *)(param_1 + 0x44), 0x1);
  return 0;
}
