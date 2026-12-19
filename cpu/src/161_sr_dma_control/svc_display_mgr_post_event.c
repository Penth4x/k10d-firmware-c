/* @k10d svc_display_mgr_post_event @ 0x104706c4
 * ServiceCtrl: dispatches event to +0x3c display_mode_mgr (called by Units 158/159/160/294).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_display_mgr_post_event(int raw_self,uint32_t arg2)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  dispatch_sr_command((uint32_t)(uintptr_t)self->display_mode_mgr,arg2,1);
}
