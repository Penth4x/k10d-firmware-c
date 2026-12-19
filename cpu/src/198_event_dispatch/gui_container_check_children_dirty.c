/* @k10d gui_container_check_children_dirty @ 0x104938e0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Iterates a pointer range and calls a virtual method on each element until one returns
 *   non-zero.
 * summary:
 *   Checks a global function call result; if zero, iterates from param_1+0x48 to
 *   param_1+0x4c. For each pointer, it dereferences a vtable-like structure at offset 0xc
 *   and calls a virtual method (slot derived from offset 0xb4) with a this-adjustment.
 *   Returns early if the method returns non-zero.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_container_check_children_dirty(cls_105b4dac *raw_self)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int result;
  int *child_ptr;
  int child_obj;
  int vtbl_ptr;

  result = gui_component_is_dirty((int)raw_self);
  if (result == 0) {
    child_ptr = (int *)self->children.begin;
    if ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end) {
      do {
        child_obj = *child_ptr;
        vtbl_ptr = *(int *)(child_obj + 0xc);
        {
          const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
          result = (int)vt[22].fn(child_obj + (int)vt[22].adj);
        }
        if (result != 0) {
          return;
        }
        child_ptr = child_ptr + 1;
      } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
    }
  }
}
