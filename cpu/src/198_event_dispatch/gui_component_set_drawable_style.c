/* @k10d gui_component_set_drawable_style @ 0x10493dd0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Invokes a helper on the first word of a struct if that word is non-null.
 * summary:
 *   Dereferences param_1 and checks whether the first 32-bit field is non-zero. If so, it
 *   calls store_value_at_offset_0x1c_1048cc92 with that pointer and param_2. No other side
 *   effects are visible.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_component_set_drawable_style(cls_1061e4c0 *raw_self, uint32_t style)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  if (self->drawable != (void *)0) {
    store_value_at_offset_0x1c_1048cc92(self->drawable, style);
  }
}
