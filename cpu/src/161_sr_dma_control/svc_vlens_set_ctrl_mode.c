/* @k10d svc_vlens_set_ctrl_mode @ 0x10470714
 * ServiceCtrl: sets V-lens control mode based on param.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_vlens_set_ctrl_mode(int param_1,int param_2)

{
  uint32_t uVar1;
  
  if (param_2 == 0) {
    uVar1 = 0xff;
  }
  else {
    uVar1 = 0x80;
  }
  call_helper_with_offset_args_10463110((int *)(*(uint32_t *)(param_1 + 0x2c)),uVar1);
  return;
}
