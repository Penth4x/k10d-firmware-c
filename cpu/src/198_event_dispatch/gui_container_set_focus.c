/* @k10d gui_container_set_focus @ 0x10493b44
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

uint32_t gui_container_set_focus(int raw_self, int child_id)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int old_focused_ptr;
  int *child_ptr;
  int *match_ptr;
  int child_obj;
  int vtbl_ptr;

  if (child_id != 0) {
    match_ptr = (int *)self->children.begin;
    if (match_ptr != (int *)self->children.end) {
      do {
        if (child_id == *match_ptr) {
          old_focused_ptr = (int)(uintptr_t)self->focused_item;

          {
            const vtbl_entry *vt = self->base.base.vtable;
            vt[30].fn((int)raw_self + (int)vt[30].adj, child_id);
          }

          child_ptr = (int *)self->children.begin;
          if (child_ptr != (int *)self->children.end) {
            do {
              if (((child_ptr != (void *)old_focused_ptr) && (child_ptr != match_ptr)) &&
                  (gui_component_is_visible(*child_ptr) != 0)) {
                child_obj = *child_ptr;
                vtbl_ptr = *(int *)(child_obj + 0xc);
                {
                  const vtbl_entry *vt2 = (const vtbl_entry *)vtbl_ptr;
                  vt2[8].fn(child_obj + (int)vt2[8].adj);
                }
              }
              child_ptr = child_ptr + 1;
            } while (child_ptr != (int *)self->children.end);
          }

          self->focused_item = (GuiComponent **)match_ptr;
          {
            const vtbl_entry *vt3 = self->base.base.vtable;
            vt3[31].fn((int)raw_self + (int)vt3[31].adj);
          }
          return 1;
        }
        match_ptr = match_ptr + 1;
      } while (match_ptr != (int *)self->children.end);
    }
  }
  return 0;
}
