/* @k10d svc_diag_ctrl_exit_service_mode @ 0x104706b2
 * ServiceCtrl: exits service mode (called by Units 158/160/294).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_diag_ctrl_exit_service_mode(int param_1)

{
  call_helper_with_self_and_one(*(int **)svc_ctrl_get_diag_ctrl_obj(param_1));
}
