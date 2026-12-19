/* @k10d gui_popup_restore_focus_rect @ 0x10495120
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Performs a virtual method call on an object retrieved from param_1, passing two
 *   computed values as arguments.
 * summary:
 *   The function retrieves a pointer from param_1+0x60, then accesses an offset within that
 *   structure to find a virtual function table entry. It calls the virtual function at
 *   offset 0x94, passing the object pointer and a this-adjusted pointer. It then calls two
 *   helper functions (call_single_helper_1045c0f2 and
 *   call_single_helper_with_param_1045c10e) with param_1+0x90 as an argument, masks the
 *   results to 16 bits, and finally calls a function at 0x1048cc66 with the virtual call
 *   result and the two masked values.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_popup_restore_focus_rect(int raw_self)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;
  uint saved_x;
  uint saved_y;
  GuiComponent *focused = *self->base.focused_item;
  const vtbl_entry *vt = focused->vtable;
  int drawable;

  drawable = (int)vt[18].fn((int)(uintptr_t)focused + (int)vt[18].adj);
  saved_x = call_single_helper_1045c0f2((uint32_t *)self->saved_rect);
  saved_y = call_single_helper_with_param_1045c10e((int)self->saved_rect);
  FUN_1048cc66((uint16_t *)(drawable), (int)(drawable + 4), (uint16_t)(saved_x & 0xffff), (uint16_t)(saved_y & 0xffff), (uint8_t)(1), (uint8_t)(0));   /* stack args: stock stores them at @(r15+3/+7) */
}
