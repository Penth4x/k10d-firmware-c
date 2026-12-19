/* @k10d svc_settings_sync_all @ 0x1046d81a
 * ServiceCtrl: wraps invoke_virtual_methods_on_object_array(settings_store) between post_event_to_subobject 1/0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_settings_sync_all(int param_1)

{
  post_event_to_subobject(param_1, 1);
  invoke_virtual_methods_on_object_array((char *)(uintptr_t)svc_ctrl_get_settings_store(param_1));
  post_event_to_subobject(param_1, 0);
}
