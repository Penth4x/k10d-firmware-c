/* @k10d gui_container_is_any_dirty @ 0x10493622
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Iterates a linked list of objects and calls a virtual method on each, OR-ing the
 *   boolean results.
 * summary:
 *   The function reads a start and end pointer from offsets 0x48 and 0x4c of the input
 *   structure. It loops through the array of object pointers, invoking a virtual function
 *   (slot 9) on each object's vtable. The return value is the logical OR of the initial
 *   value from gui_item_is_any_dirty and the results of each virtual call.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_component.h"

uint gui_container_is_any_dirty(cls_105b47b4 *raw_self)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  uint result;
  int *child_ptr;
  int child_obj;
  int vtbl_ptr;
  int call_result;

  result = gui_item_is_any_dirty((GuiItem *)(void *)(raw_self));
  child_ptr = (int *)self->children.begin;
  if ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end) {
    do {
      child_obj = *child_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
        call_result = (int)vt[9].fn(child_obj + (int)vt[9].adj);
      }
      result = (uint)(call_result != 0 || result != 0);
      child_ptr = child_ptr + 1;
    } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
  }
  return result;
}
