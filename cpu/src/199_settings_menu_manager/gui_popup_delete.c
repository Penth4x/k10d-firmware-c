/* @k10d gui_popup_delete @ 0x10494cd2
 * name: verified (structural evidence: stores vtable 0x105b4dac to *this; heap_free(this) under (param_2 & 1))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b4dac (vtable 0x105b4dac): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b4dac to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_popup_delete(cls_105b4dac *raw_self, uint flags)
{
  GuiPopupWindow *self;

  if (raw_self != (cls_105b4dac *)0x0) {
    self = (GuiPopupWindow *)(void *)raw_self;
    self->base.base.base.vtable = (const vtbl_entry *)GUI_VTABLE_POPUP;
    free_heap_block_if_flagged_1045bc54(&self->preview_pos[0], 2);
    destroy_text_widget(&self->saved_rect[0], 2);
    destroy_text_widget(&self->popup_rect[0], 2);
    gui_container_delete((cls_105b44b4 *)raw_self, 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
