/* @k10d gui_container_draw_children @ 0x104935cc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Iterates over a linked list of objects and invokes a virtual method on each if a
 *   condition is met.
 * summary:
 *   The function reads a start pointer from offset 0x48 and an end pointer from offset 0x4c
 *   of the input object. It loops through the array of pointers, calling
 *   gui_component_is_visible on each element. If that call returns non-zero, it performs a
 *   virtual call on the element using the vtable pointer at offset 0xc. Finally, it calls
 *   gui_item_on_focus_blur on the input object. The specific role of the objects
 *   and the virtual method is not determinable from the provided context.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_component.h"

void gui_container_draw_children(cls_105b44b4 *raw_self)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int *child_ptr;
  int child_obj;
  int vtbl_ptr;

  child_ptr = (int *)self->children.begin;
  if ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end) {
    do {
      child_obj = *child_ptr;
      if (gui_component_is_visible(child_obj) != 0) {
        vtbl_ptr = *(int *)(child_obj + 0xc);
        {
          const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
          vt[8].fn(child_obj + (int)vt[8].adj);
        }
      }
      child_ptr = child_ptr + 1;
    } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
  }
  gui_item_on_focus_blur((GuiItem *)(void *)(raw_self));
}
