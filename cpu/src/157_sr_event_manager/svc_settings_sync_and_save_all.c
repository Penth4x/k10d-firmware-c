/* @k10d svc_settings_sync_and_save_all @ 0x1046d876
 * ServiceCtrl: wraps sync + save_block0 + save_block1 between post_event_to_subobject 1/0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_settings_sync_and_save_all(int param_1)

{
  post_event_to_subobject(param_1,1);
  invoke_virtual_methods_on_object_array((char *)(*(uint32_t *)(param_1 + 0x14)));
  settings_save_block0(*(int *)(param_1 + 0x14));
  settings_save_block1(*(int *)(param_1 + 0x14));
  post_event_to_subobject(param_1,0);
  return;
}
