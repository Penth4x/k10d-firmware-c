/* @k10d gui_focus_container_draw_children @ 0x10494018
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_component.h"

void gui_focus_container_draw_children(cls_105b47b4 *raw_self, uint32_t flags, void *arg3, void *arg4)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int *focused;
  int *child_ptr;
  int child_obj;
  int vtbl_ptr;

  focused = gui_container_find_default_focus((int)raw_self);
  self->focused_item = (GuiComponent **)focused;
  if ((focused == (int *)0x0) || (*focused == 0)) {
    console_printf((void *)0x105b48b4, (void *)focused, arg3, arg4);
  }

  child_ptr = (int *)self->children.begin;
  if ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end) {
    do {
      child_obj = *child_ptr;
      if ((gui_component_is_visible(child_obj) != 0) &&
          ((GuiComponent **)child_ptr != self->focused_item)) {
        vtbl_ptr = *(int *)(child_obj + 0xc);
        {
          const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
          vt[8].fn(vt[8].adj + child_obj);
        }
      }
      child_ptr = child_ptr + 1;
    } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
  }

  if (self->focused_item != (GuiComponent **)0) {
    vtbl_ptr = *(int *)(*(uint32_t *)self->focused_item + 0xc);
    {
      const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
      vt[8].fn(*(uint32_t *)self->focused_item + (int)vt[8].adj);
    }
  }
  gui_item_on_focus_blur((GuiItem *)(void *)(raw_self));
}
