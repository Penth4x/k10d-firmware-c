/* @k10d gui_container_broadcast_slot19 @ 0x1049380e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Iterates over a pointer array range and invokes a virtual method on each element.
 * summary:
 *   The function first calls an external routine at 0x10494608. It then reads two pointers
 *   from offsets 0x48 and 0x4c of the object in param_1. If they differ, it loops through
 *   the array of pointers, dereferencing each to get an object, reading a vtable pointer at
 *   offset 0xc, and calling the virtual function at vtable offset 0x9c. The call passes a
 *   this-adjusted pointer (based on a short at vtable offset 0x98) and param_2 as
 *   arguments.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_component.h"

void gui_container_broadcast_slot19(cls_105b4dac *raw_self, uint32_t arg)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int *child_ptr;
  int child_obj;
  int vtbl_ptr;

  gui_item_set_listener((GuiItem *)(uintptr_t)((int)raw_self), arg);
  child_ptr = (int *)self->children.begin;
  if ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end) {
    do {
      child_obj = *child_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
        vt[19].fn(child_obj + (int)vt[19].adj, arg);
      }
      child_ptr = child_ptr + 1;
    } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
  }
}
