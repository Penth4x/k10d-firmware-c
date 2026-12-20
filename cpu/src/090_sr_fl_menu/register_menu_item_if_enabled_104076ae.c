/* @k10d register_menu_item_if_enabled_104076ae @ 0x104076ae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 090_sr_fl_menu (unit names are model-proposed)
 * purpose:
 *   Returns 0 or the result of a helper if a byte at offset 4 of the input struct is non-
 *   zero.
 * summary:
 *   The function checks if the byte at param_1+4 is non-zero. If it is, it calls
 *   menu_item_register with param_1+8 as an argument, then calls gui_component_is_visible and
 *   returns its result. Otherwise, it returns 0. The specific roles of the callees are
 *   unknown, so the behavior is described mechanically.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"
#include "ui_screen_base.h"

uint32_t register_menu_item_if_enabled_104076ae(int param_1)

{
  uint32_t uVar1;
  
  uVar1 = 0;
  if (*(char *)(param_1 + 4) != '\0') {
    uVar1 = gui_component_is_visible((GuiComponent *)(uintptr_t)menu_item_register(param_1 + 8,0x2070005));
  }
  return uVar1;
}
