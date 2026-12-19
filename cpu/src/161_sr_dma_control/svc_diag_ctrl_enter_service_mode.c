/* @k10d svc_diag_ctrl_enter_service_mode @ 0x104706a0
 * ServiceCtrl: enters service mode (called by Units 158/160/294).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_diag_ctrl_enter_service_mode(int param_1)

{
  initialize_object_with_defaults(*(int **)svc_ctrl_get_diag_ctrl_obj(param_1));
}
