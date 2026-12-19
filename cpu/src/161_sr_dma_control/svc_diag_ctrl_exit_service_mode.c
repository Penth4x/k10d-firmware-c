/* @k10d svc_diag_ctrl_exit_service_mode @ 0x104706b2
 * ServiceCtrl: exits service mode (called by Units 158/160/294).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_diag_ctrl_exit_service_mode(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  call_helper_with_self_and_one(self->diag_ctrl);
}
