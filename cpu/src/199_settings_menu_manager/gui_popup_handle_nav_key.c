/* @k10d gui_popup_handle_nav_key @ 0x10494f0a
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a check function and, if it returns non-zero, stores param_2 at offset 0x7c of
 *   param_1 and calls gui_popup_notify_listener.
 * summary:
 *   Invokes an unknown function at 0x1049460e. If the result is non-zero, writes param_2
 *   into the structure pointed to by param_1 at offset 0x7c, then calls
 *   gui_popup_notify_listener with param_1. Returns the check result. The specific
 *   subsystem is not identifiable from the available information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_popup_handle_nav_key(cls_105b4dac *raw_self, uint32_t key_code)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;
  int result;

  result = gui_item_find_next_link((int)raw_self, (int)key_code);
  if (result != 0) {
    self->pending_key = key_code;
    gui_popup_notify_listener((int)raw_self);
  }
  return result;
}
