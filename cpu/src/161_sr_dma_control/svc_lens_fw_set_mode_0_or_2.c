/* @k10d svc_lens_fw_set_mode_0_or_2 @ 0x104706f6
 * ServiceCtrl: sets lens FW mode 0 or 2.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_lens_fw_set_mode_0_or_2(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0;
  }
  else {
    uVar1 = 2;
  }
  call_helper_with_offset_args_10463110((int *)(*(uint32_t *)(param_1 + 0x2c)),(uint32_t)(uVar1));
  return;
}
