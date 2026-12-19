/* @k10d svc_diag_ctrl_enter_service_mode @ 0x104706a0
 * ServiceCtrl: enters service mode (called by Units 158/160/294).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_diag_ctrl_enter_service_mode(int param_1)

{
  initialize_object_with_defaults((int *)(*(uint32_t *)(param_1 + 0x2c)));
  return;
}
