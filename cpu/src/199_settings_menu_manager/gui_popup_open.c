/* @k10d gui_popup_open @ 0x10494d34
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls two helper functions on the object and sets a one-time initialization flag at
 *   offset 0xac.
 * summary:
 *   Checks the byte at param_1+0xac; if it is zero, invokes gui_item_on_focus_gain and
 *   gui_container_on_enter with the object pointer, then sets the flag to 1.
 *   Acts as a guarded one-time initialization routine. The specific subsystem is not
 *   identifiable from the available callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_popup_open(cls_105b4dac *param_1)

{
  if (param_1->field_0xac == '\0') {
    gui_item_on_focus_gain((cls_105b4ad4 *)param_1);
    gui_container_on_enter((cls_105b44b4 *)param_1);
    param_1->field_0xac = 1;
  }
  return;
}
