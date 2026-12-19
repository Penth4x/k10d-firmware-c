/* @k10d gui_leaf_render @ 0x1049477e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object if a status check passes, then clears a byte at
 *   offset 9.
 * summary:
 *   The function first calls gui_component_is_visible to check a condition. If the result is
 *   non-zero, it performs a virtual call on the object pointed to by param_1. The virtual
 *   call uses the vtable pointer at param_1 + 0xc, specifically slot 0xe4/8 (slot 29),
 *   passing the object (adjusted by the this-adjustment at param_1+0xc+0xe0) and the
 *   integer 1. Finally, it writes 0 to the byte at param_1 + 9. The specific subsystem is
 *   not identifiable from the provided information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_leaf_render(cls_105c136c *raw_self)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;

  if (gui_component_is_visible((int)raw_self) != 0) {
    {
      vtbl_entry *vt = (vtbl_entry *)(uintptr_t)self->vtable;
      vt[28].fn((int)raw_self + (int)vt[28].adj, 1);
    }
  }
  self->dirty = 0;
}
