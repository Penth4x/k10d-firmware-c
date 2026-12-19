/* @k10d gui_container_update_children @ 0x104938a2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Iterates over a pointer range and calls a virtual method on each element.
 * summary:
 *   The function reads a start pointer from offset 0x48 and an end pointer from offset 0x4c
 *   of the object in param_1. It loops through the array of pointers, dereferencing each to
 *   get an object, then performs a virtual call using the vtable at offset 0x5c of that
 *   object's vtable. The this-pointer is adjusted by the short value at vtable offset 0x58.
 *   No specific camera subsystem is identifiable from the code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_container_update_children(cls_105b47b4 *raw_self)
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
        vt[11].fn(child_obj + (int)vt[11].adj);
      }
      child_ptr = child_ptr + 1;
    } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
  }
}
