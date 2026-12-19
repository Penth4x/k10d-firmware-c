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

int gui_popup_handle_nav_key(cls_105b4dac *param_1,uint32_t param_2)

{
  int iVar1;
  
  iVar1 = gui_item_find_next_link((int)(param_1), (int)(param_2));
  if (iVar1 != 0) {
    param_1->field_0x7c = param_2;
    gui_popup_notify_listener((int)param_1);
  }
  return iVar1;
}
