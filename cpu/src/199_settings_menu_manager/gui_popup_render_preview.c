/* @k10d gui_popup_render_preview @ 0x10494e24
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object if two byte flags in the context struct are set.
 * summary:
 *   The function first calls gui_item_render. It then checks if byte at
 *   offset 0xac is zero, calls gui_component_is_visible, and checks if byte at offset 0xa0 is
 *   non-zero. If these conditions are met, it calls gui_popup_move_focus_to_preview,
 *   performs a virtual call via a pointer chain from offset 0x60, and calls
 *   gui_popup_restore_focus_rect. Finally, it calls
 *   gui_container_set_children_dirty with the context and 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void gui_popup_render_preview(cls_105b4dac *param_1)

{
  int iVar1;
  
  gui_item_render((cls_105b48dc *)param_1);
  if (((param_1->field_0xac == '\0') && (iVar1 = gui_component_is_visible((int)(param_1)), iVar1 != 0)) &&
     (param_1->field_0xa0 != '\0')) {
    gui_popup_move_focus_to_preview((int)(param_1));
    iVar1 = *(int *)(*(int *)param_1->field_0x60 + 0xc);
    (((vtbl_entry*)(iVar1))[10].fn)(*(int *)param_1->field_0x60 + (int)((vtbl_entry*)(iVar1))[10].adj);
    gui_popup_restore_focus_rect((int)(param_1));
  }
  gui_container_set_children_dirty(param_1,0);
  return;
}
