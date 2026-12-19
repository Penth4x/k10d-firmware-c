/* @k10d gui_popup_is_any_dirty @ 0x10494db4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Evaluates a boolean condition based on object fields and a virtual method call.
 * summary:
 *   The function checks a byte at offset 0xac of the input object. If zero, it calls
 *   gui_component_is_visible and, if that returns non-zero and another byte at 0xa0 is non-
 *   zero, it performs a virtual call via a pointer chain from offset 0x60. If the byte at
 *   0xac is non-zero, it calls gui_container_is_any_dirty. The result is combined
 *   with the return value of gui_item_is_any_dirty to produce a boolean.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

bool gui_popup_is_any_dirty(cls_105b4dac *raw_self)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;
  bool self_dirty;
  bool result;
  int focused_obj;
  const vtbl_entry *vt;
  int dirty_check;

  self_dirty = (gui_item_is_any_dirty((cls_105b48dc *)raw_self) != 0);
  if (self->popup_open == '\0') {
    result = self_dirty;
    if ((gui_component_is_visible((uint32_t)raw_self) != 0) && (self->has_preview != '\0')) {
      focused_obj = (int)(uintptr_t)(*self->base.focused_item);
      vt = (*self->base.focused_item)->vtable;
      dirty_check = (int)vt[9].fn(focused_obj + (int)vt[9].adj);
      result = (dirty_check != 0) || self_dirty;
    }
  } else {
    dirty_check = gui_container_is_any_dirty((cls_105b47b4 *)raw_self);
    result = (dirty_check != 0) || self_dirty;
  }
  return result;
}
