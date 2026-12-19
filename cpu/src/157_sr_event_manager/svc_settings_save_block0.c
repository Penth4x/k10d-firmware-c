/* @k10d svc_settings_save_block0 @ 0x1046d848
 * ServiceCtrl: wraps settings_save_block0 between post_event_to_subobject 1/0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_settings_save_block0(int param_1)

{
  post_event_to_subobject(param_1, 1);
  settings_save_block0((int)(uintptr_t)svc_ctrl_get_settings_store(param_1));
  post_event_to_subobject(param_1, 0);
}
