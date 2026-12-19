/* @k10d svc_lens_fw_set_mode_0_or_1 @ 0x104706d8
 * ServiceCtrl: sets lens FW mode 0 or 1.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_lens_fw_set_mode_0_or_1(int param_1,int param_2)

{
  call_helper_with_offset_args_10463110((int *)(*(uint32_t *)(param_1 + 0x2c)),(uint32_t)(param_2 != 0));
  return;
}
