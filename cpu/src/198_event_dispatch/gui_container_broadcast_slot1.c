/* @k10d gui_container_broadcast_slot1 @ 0x10493990
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Iterates a pointer range and calls a virtual method on each item with param_2.
 * summary:
 *   Calls gui_item_set_visible ((GuiItem *)(uintptr_t)(virtual slot 1 of base class cls_105b48dc)) first.
 *   Then reads a start pointer from param_1+0x48 and an end pointer from param_1+0x4c. If
 *   they differ, it loops over the array of pointers, dereferencing each to get an object,
 *   reading a vtable pointer at offset 0xc, and invoking virtual slot 1 (offset 0xc) with a
 *   this-adjustment from offset 8 and param_2 as the second argument. This is a standard
 *   Cfront virtual call idiom dispatching to slot 1 of each element in the range.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_component.h"

void gui_container_broadcast_slot1(int raw_self, uint32_t arg)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int *child_ptr;
  int child_obj;
  int vtbl_ptr;

  gui_item_set_visible((GuiItem *)(uintptr_t)((uint32_t)raw_self), arg);
  child_ptr = (int *)self->children.begin;
  if (child_ptr != (int *)self->children.end) {
    do {
      child_obj = *child_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
        vt[1].fn(child_obj + (int)*(short *)((char *)vt + 8), arg);
      }
      child_ptr = child_ptr + 1;
    } while (child_ptr != (int *)self->children.end);
  }
}
