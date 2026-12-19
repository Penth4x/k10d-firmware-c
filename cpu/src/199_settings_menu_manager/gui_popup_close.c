/* @k10d gui_popup_close @ 0x10494d62
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Conditionally calls a cleanup routine, invokes a helper, retrieves a pointer, and calls
 *   a virtual method on the retrieved object.
 * summary:
 *   The function checks a flag at offset 0xac of the input object. If set, it calls
 *   gui_container_draw_children and clears the flag. It then calls
 *   gui_item_on_focus_blur. It retrieves a pointer via gui_container_find_default_focus,
 *   stores it at offset 0x60, and performs a virtual call on the object pointed to by that
 *   pointer using the vtable entry at offset 0x44.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_popup_close(cls_105b4dac *raw_self)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;
  GuiComponent **focused_ptr;
  GuiComponent *focused;
  const vtbl_entry *vt;

  if (self->popup_open != '\0') {
    gui_container_draw_children((cls_105b44b4 *)raw_self);
    self->popup_open = 0;
  }
  gui_item_on_focus_blur((cls_105b48dc *)raw_self);
  focused_ptr = (GuiComponent **)gui_container_find_default_focus((int)raw_self);
  self->base.focused_item = focused_ptr;
  focused = *focused_ptr;
  vt = focused->vtable;
  vt[8].fn((int)(uintptr_t)focused + (int)vt[8].adj);
}
