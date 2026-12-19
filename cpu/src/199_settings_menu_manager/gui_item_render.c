/* @k10d gui_item_render @ 0x10494486
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Checks a global flag, invokes a virtual method on an object, and notifies a list of
 *   registered listeners.
 * summary:
 *   The function first calls gui_component_is_visible to check a condition. If true, it
 *   performs a virtual call (slot 10) on the object pointed to by param_1+0xc. Based on the
 *   result, it may call another virtual method (slot 9) and then a third virtual method
 *   (slot 14) with an argument of 0 or 1. Finally, it iterates through a list of pointers
 *   (from param_1+0x18 to param_1+0x1c) and calls a virtual method (slot 10) on each object
 *   in the list. It clears a byte at param_1+9 before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_item_render(cls_105b48dc *raw_self)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  int slot13_result;
  int slot15_result;
  int *sub_ptr;
  int child_obj;
  int vtbl_ptr;

  if (gui_component_is_visible((int)raw_self) != 0) {
    {
      vtbl_entry *vt = (vtbl_entry *)(uintptr_t)self->base.vtable;
      slot13_result = (int)vt[13].fn((int)raw_self + (int)vt[13].adj);
    }
    if (slot13_result == 0) {
      {
        vtbl_entry *vt2 = (vtbl_entry *)(uintptr_t)self->base.vtable;
        vt2[28].fn((int)raw_self + (int)vt2[28].adj, 1);
      }
    } else {
      {
        vtbl_entry *vt3 = (vtbl_entry *)(uintptr_t)self->base.vtable;
        slot15_result = (int)vt3[15].fn((int)raw_self + (int)vt3[15].adj);
      }
      if (slot15_result == 0) {
        {
          vtbl_entry *vt4 = (vtbl_entry *)(uintptr_t)self->base.vtable;
          vt4[28].fn((int)raw_self + (int)vt4[28].adj, 0);
        }
      } else {
        {
          vtbl_entry *vt5 = (vtbl_entry *)(uintptr_t)self->base.vtable;
          vt5[28].fn((int)raw_self + (int)vt5[28].adj, 1);
        }
      }
    }
  }

  sub_ptr = (int *)self->sub_items.begin;
  if ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end) {
    do {
      child_obj = *sub_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        vtbl_entry *vt6 = (vtbl_entry *)vtbl_ptr;
        vt6[10].fn(child_obj + (int)vt6[10].adj);
      }
      sub_ptr = sub_ptr + 1;
    } while ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end);
  }
  self->base.dirty = 0;
}
