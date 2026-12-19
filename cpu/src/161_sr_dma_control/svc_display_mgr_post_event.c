/* @k10d svc_display_mgr_post_event @ 0x104706c4
 * ServiceCtrl: dispatches event to +0x3c display_mode_mgr (called by Units 158/159/160/294).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_display_mgr_post_event(int param_1,uint32_t param_2)

{
  dispatch_sr_command((uint32_t)(uintptr_t)svc_ctrl_get_display_mode_mgr(param_1),param_2,1);
}
