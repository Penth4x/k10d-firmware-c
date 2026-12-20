/* @k10d dispatch_state_two_with_flag_toggle_10367cd4 @ 0x10367cd4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 009_mode_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_state_two_with_flag_toggle_10367cd4(cls_105579a8 *param_1)

{
  char cVar1;
  uint32_t *puVar2;
  
  puVar2 = (uint32_t *)&param_1->field_0x18;
  cVar1 = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)puVar2);
  if (cVar1 != '\0') {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)puVar2,1);
  }
  if (param_1->field_0x9c == 0) {
    configure_subobject_with_two_values((void *)param_1);
  }
  else if (param_1->field_0x9c == 1) {
    init_subobject_from_parent_fields((void *)param_1);
  }
  cVar1 = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)puVar2);
  if (cVar1 != '\0') {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)puVar2,0);
  }
  return;
}
