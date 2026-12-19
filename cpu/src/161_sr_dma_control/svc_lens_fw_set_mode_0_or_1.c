/* @k10d svc_lens_fw_set_mode_0_or_1 @ 0x104706d8
 * ServiceCtrl: sets lens FW mode 0 or 1.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_lens_fw_set_mode_0_or_1(int raw_self,int arg2)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  call_helper_with_offset_args_10463110(self->diag_ctrl,(uint32_t)(arg2 != 0));
}
