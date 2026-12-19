/* @k10d svc_settings_sync_all_entry @ 0x1046d812
 * ServiceCtrl: wrapper -> svc_settings_sync_all.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void svc_settings_sync_all_entry(int raw_self)

{
  svc_settings_sync_all(raw_self);
  return;
}
