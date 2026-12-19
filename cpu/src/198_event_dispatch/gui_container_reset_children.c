/* @k10d gui_container_reset_children @ 0x1049373e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Iterates over a range of pointers and invokes a virtual method on each entry.
 * summary:
 *   The function reads a start pointer from offset 0x48 and an end pointer from offset 0x4c
 *   of the object passed in param_1. It loops through the array of pointers between these
 *   bounds, dereferencing each to get a vtable pointer, and calls the virtual function at
 *   offset 0xbc with a this-adjustment from offset 0xb8. No specific camera subsystem is
 *   identified from the code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_container_reset_children(cls_105b47b4 *raw_self)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int *child_ptr;
  int child_obj;
  int vtbl_ptr;

  child_ptr = (int *)self->children.begin;
  if ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end) {
    do {
      child_obj = *child_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
        vt[23].fn(child_obj + (int)vt[23].adj);
      }
      child_ptr = child_ptr + 1;
    } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
  }
}
