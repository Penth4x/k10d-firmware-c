/* @k10d gui_container_contains_child @ 0x10493b14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

uint32_t gui_container_contains_child(int raw_self, int child_id)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int *child_ptr;

  if ((child_id != 0) &&
      (child_ptr = (int *)self->children.begin, child_ptr != (int *)self->children.end)) {
    do {
      if (child_id == *child_ptr) {
        return 1;
      }
      child_ptr = child_ptr + 1;
    } while (child_ptr != (int *)self->children.end);
  }
  return 0;
}
