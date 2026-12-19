/* @k10d svc_settings_sync_and_save_all @ 0x1046d876
 * ServiceCtrl: wraps sync + save_block0 + save_block1 between post_event_to_subobject 1/0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_settings_sync_and_save_all(int param_1)

{
  post_event_to_subobject(param_1, 1);
  invoke_virtual_methods_on_object_array((char *)(uintptr_t)svc_ctrl_get_settings_store(param_1));
  settings_save_block0((int)(uintptr_t)svc_ctrl_get_settings_store(param_1));
  settings_save_block1((int)(uintptr_t)svc_ctrl_get_settings_store(param_1));
  post_event_to_subobject(param_1, 0);
}
