/* @k10d svc_lens_fw_set_mode_0_or_2 @ 0x104706f6
 * ServiceCtrl: sets lens FW mode 0 or 2.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_lens_fw_set_mode_0_or_2(int param_1,int param_2)

{
  uint32_t mode;

  if (param_2 == 0) {
    mode = 0;
  }
  else {
    mode = 2;
  }
  call_helper_with_offset_args_10463110(*(int **)svc_ctrl_get_diag_ctrl_obj(param_1),mode);
}
