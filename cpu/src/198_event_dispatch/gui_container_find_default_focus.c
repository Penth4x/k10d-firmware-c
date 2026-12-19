/* @k10d gui_container_find_default_focus @ 0x10493a14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_component.h"

int * gui_container_find_default_focus(int raw_self)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  uint32_t slot17_result;
  int expected;
  int *child_ptr;
  int child_obj;
  int vtbl_ptr;
  int call_result;

  {
    const vtbl_entry *vt = self->base.base.vtable;
    slot17_result = (uint32_t)vt[17].fn((int)raw_self + (int)vt[17].adj);
  }
  expected = gui_item_listener_get_default_focus((GuiItem *)(uintptr_t)(raw_self), slot17_result);

  child_ptr = (int *)self->children.begin;
  if (child_ptr != (int *)self->children.end) {
    do {
      child_obj = *child_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        const vtbl_entry *vt2 = (const vtbl_entry *)vtbl_ptr;
        call_result = (int)vt2[17].fn(child_obj + (int)vt2[17].adj);
      }
      if (call_result == expected) {
        vtbl_ptr = *(int *)(child_obj + 0xc);
        {
          const vtbl_entry *vt3 = (const vtbl_entry *)vtbl_ptr;
          call_result = (int)vt3[13].fn(child_obj + (int)vt3[13].adj);
        }
        if (call_result != 0) break;
      }
      child_ptr = child_ptr + 1;
    } while (child_ptr != (int *)self->children.end);
  }

  if ((child_ptr == (int *)self->children.end) &&
      (child_ptr = (int *)self->children.begin, child_ptr != (int *)self->children.end)) {
    do {
      child_obj = *child_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        const vtbl_entry *vt4 = (const vtbl_entry *)vtbl_ptr;
        call_result = (int)vt4[13].fn(child_obj + (int)vt4[13].adj);
      }
      if (call_result != 0) break;
      child_ptr = child_ptr + 1;
    } while (child_ptr != (int *)self->children.end);
  }

  if (child_ptr == (int *)self->children.end) {
    return (int *)0x0;
  }
  return child_ptr;
}
