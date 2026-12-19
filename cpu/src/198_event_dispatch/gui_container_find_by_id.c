/* @k10d gui_container_find_by_id @ 0x1049392e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Iterates over a linked list of objects and calls a virtual method on each with a
 *   parameter.
 * summary:
 *   The function first calls gui_component_match_id (0x10493dc4). If that returns 0, it calls
 *   gui_item_find_by_id with the input parameters. If that also returns 0, it iterates
 *   through a list of pointers stored between offsets 0x48 and 0x4c of the object in
 *   param_1. For each object in the list, it retrieves a vtable pointer from offset 0xc,
 *   calculates a virtual slot address using a short offset at vtable+200, and calls that
 *   virtual method with the current object and param_2. The loop terminates early if the
 *   virtual call returns non-zero.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_component.h"

void gui_container_find_by_id(cls_105b4dac *raw_self, int id)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int result;
  int *child_ptr;
  int child_obj;
  int vtbl_ptr;

  result = gui_component_match_id((int)raw_self, id);
  if (result == 0) {
    result = (int)gui_item_find_by_id((GuiItem *)(void *)(raw_self), id);
    if (result == 0) {
      child_ptr = (int *)self->children.begin;
      if ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end) {
        do {
          child_obj = *child_ptr;
          vtbl_ptr = *(int *)(child_obj + 0xc);
          {
            vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
            result = (int)vt[25].fn(child_obj + (int)*(short *)((char *)vt + 200), id);
          }
          if (result != 0) {
            return;
          }
          child_ptr = child_ptr + 1;
        } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
      }
    }
  }
}
