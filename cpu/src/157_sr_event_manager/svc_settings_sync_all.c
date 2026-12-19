/* @k10d svc_settings_sync_all @ 0x1046d81a
 * ServiceCtrl: wraps invoke_virtual_methods_on_object_array(settings_store) between post_event_to_subobject 1/0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_settings_sync_all(int param_1)

{
  post_event_to_subobject(param_1,1);
  invoke_virtual_methods_on_object_array((char *)(*(uint32_t *)(param_1 + 0x14)));
  post_event_to_subobject(param_1,0);
  return;
}
