/* @k10d svc_settings_sync_all @ 0x1046d81a
 * ServiceCtrl: wraps invoke_virtual_methods_on_object_array(settings_store) between post_event_to_subobject 1/0.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "eeprom_io.h"

void svc_settings_sync_all(int raw_self)

{
  ServiceCtrl *self = (ServiceCtrl *)(void *)raw_self;
  post_event_to_subobject(raw_self, 1);
  invoke_virtual_methods_on_object_array((char *)(uintptr_t)self->settings_store);
  post_event_to_subobject(raw_self, 0);
}
