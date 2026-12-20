/* @k10d toggle_flag_and_run_handler @ 0x1036e20a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 024_mode_transition_control (unit names are model-proposed)
 * purpose:
 *   Checks a flag on a sub-object, sets it, runs a handler, then clears the flag.
 * summary:
 *   Reads a pointer at offset 0x14 of param_1 and queries its state via
 *   ui_screen_get_active_byte. If the state is non-zero, it sets the state to 1 via
 *   ui_screen_dispatch_state_update. It then calls map_mode_state_pair to get a
 *   value, passes it to register_and_select_menu_item_1038d2ac at offset 0x18, and calls
 *   read_two_shorts_from_buffer. Finally, it re-checks the state and sets it to 0 if it was
 *   non-zero. The pattern suggests a guarded execution of a handler with state management.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void toggle_flag_and_run_handler(cls_10557ecc *obj)

{
  uint32_t state;
  uint32_t mode_state;

  state = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)obj->field_0x14);
  if (state != 0) {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)obj->field_0x14, 1);
  }
  mode_state = map_mode_state_pair(obj);
  register_and_select_menu_item_1038d2ac((int)&obj->field_0x18, (int)mode_state);
  read_two_shorts_from_buffer((int)obj);
  state = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)obj->field_0x14);
  if (state != 0) {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)obj->field_0x14, 0);
  }
  return;
}
