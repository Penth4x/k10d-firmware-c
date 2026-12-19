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
#include "gui_component.h"

void gui_popup_render_preview(cls_105b4dac *raw_self)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;

  gui_item_render((cls_105b48dc *)raw_self);
  if (((self->popup_open == '\0') &&
       (gui_component_is_visible((int)raw_self) != 0)) &&
      (self->has_preview != '\0')) {
    GuiComponent *focused;
    const vtbl_entry *vt;
    gui_popup_move_focus_to_preview((int)raw_self);
    focused = *self->base.focused_item;
    vt = focused->vtable;
    vt[10].fn((int)(uintptr_t)focused + (int)vt[10].adj);
    gui_popup_restore_focus_rect((int)raw_self);
  }
  gui_container_set_children_dirty(raw_self, 0);
}
