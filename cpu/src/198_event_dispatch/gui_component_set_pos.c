/* @k10d gui_component_set_pos @ 0x10493c08
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_component_set_pos(cls_1061e4c0 *raw_self, uint32_t pos_ptr)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  copy_two_shorts_from_source((uint16_t *)self->drawable, (uint32_t *)(uintptr_t)pos_ptr);
  self->dirty = 1;
}
