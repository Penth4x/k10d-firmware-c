/* @k10d svc_settings_sync_all_entry @ 0x1046d812
 * ServiceCtrl: wrapper -> svc_settings_sync_all.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_settings_sync_all_entry(int param_1)

{
  svc_settings_sync_all(param_1);
  return;
}
