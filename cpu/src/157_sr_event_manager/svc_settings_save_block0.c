/* @k10d svc_settings_save_block0 @ 0x1046d848
 * ServiceCtrl: wraps settings_save_block0 between post_event_to_subobject 1/0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_settings_save_block0(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  post_event_to_subobject(raw_self, 1);
  settings_save_block0((int)(uintptr_t)self->settings_store);
  post_event_to_subobject(raw_self, 0);
}
