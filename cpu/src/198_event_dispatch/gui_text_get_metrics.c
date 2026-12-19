/* @k10d gui_text_get_metrics @ 0x10493ea4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_text_get_metrics(void *raw_out, int *raw_self)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  uint32_t *out = (uint32_t *)raw_out;
  const vtbl_entry *vt;
  uint32_t metrics[2];

  vt = gui_drawable_vtable(self->drawable);
  vt[5].fn((uint8_t *)metrics, (int)self->drawable + (int)vt[5].adj);
  out[1] = metrics[1];
  out[0] = metrics[0];
}
