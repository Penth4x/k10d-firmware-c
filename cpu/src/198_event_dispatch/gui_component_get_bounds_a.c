/* @k10d gui_component_get_bounds_a @ 0x10493c50
 * name: Ghidra default (naming grind) (Ghidra decompile of a previously uncatalogued stock function; 2 bytes)
 * unit: 198_event_dispatch (address-natural: after gui_component_get_pos 0x10493c26)
 * purpose:
 *   Reached from the candidate only through 19 vtable slots; recovered to C so the original code region
 *   is no longer executed.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_component_get_bounds_a(int raw_out, int *raw_self)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  uint32_t *out = (uint32_t *)(void *)raw_out;
  const vtbl_entry *vt;
  uint32_t tmp_rect[4];
  uint32_t converted[8];

  vt = gui_drawable_vtable(self->drawable);
  vt[3].fn((uint8_t *)tmp_rect, (int)self->drawable + (int)vt[3].adj);
  copy_struct_via_stack((uint8_t *)converted, (uint8_t *)tmp_rect);
  destroy_text_widget((uint8_t *)tmp_rect, 2);
  out[1] = converted[1];
  out[0] = converted[0];
}
