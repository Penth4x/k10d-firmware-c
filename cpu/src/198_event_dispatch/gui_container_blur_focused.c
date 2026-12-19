/* @k10d gui_container_blur_focused @ 0x10493ad4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_container_blur_focused(cls_105b4dac *raw_self)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int focused_obj;
  int vtbl_ptr;

  if (self->focused_item != (GuiComponent **)0) {
    focused_obj = *(int *)self->focused_item;
    vtbl_ptr = *(int *)(focused_obj + 0xc);
    {
      const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
      vt[8].fn(focused_obj + (int)vt[8].adj);
    }
  }
}
