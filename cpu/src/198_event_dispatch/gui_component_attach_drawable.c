/* @k10d gui_component_attach_drawable @ 0x10493d98
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_component_attach_drawable(cls_1061e4c0 *raw_self, void *drawable, uint32_t style)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  self->drawable = drawable;
  self->component_id = style;
}
