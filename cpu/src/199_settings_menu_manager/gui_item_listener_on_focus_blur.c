/* @k10d gui_item_listener_on_focus_blur @ 0x104946c6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 4 of an object pointer stored at offset 0x10 of the input structure.
 * summary:
 *   The function dereferences the pointer at param_1 + 0x10 to obtain an object pointer. If
 *   non-null, it performs a Cfront-style virtual call to slot 4 (offset 0x24) of that
 *   object, passing the this-adjusted object pointer and the value at param_1 + 4 as
 *   arguments. No specific camera subsystem behavior is evident from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_item_listener_on_focus_blur(int raw_self)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  int listener_ptr;

  listener_ptr = (int)(uintptr_t)self->listener;
  if (listener_ptr != 0) {
    {
      vtbl_entry *vt = (vtbl_entry *)(*(int *)listener_ptr);
      vt[4].fn((int)listener_ptr + (int)vt[4].adj, self->base.component_id);
    }
  }
}
