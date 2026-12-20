/* @k10d dispatch_mode_handler_1036f306 @ 0x1036f306
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 027_sr_calibration_control (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_mode_handler_1036f306(cls_10557f3c *obj)

{
  int mode_id;
  char pending;

  pending = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)obj->field_0x2c);
  if (pending != '\0') {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)obj->field_0x2c, 1);
  }
  mode_id = obj->field_0xb0;
  if (mode_id == 0) {
    configure_subobject_from_globals(obj);
  }
  else if (mode_id == 1) {
    configure_mode_dependent_struct(obj);
  }
  else if (mode_id == 2) {
    populate_struct_from_global_block(obj);
  }
  else if (mode_id == 3) {
    call_two_helpers_on_object_1036fca6(obj);
  }
  pending = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)obj->field_0x2c);
  if (pending != '\0') {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)obj->field_0x2c, 0);
  }
  return;
}
