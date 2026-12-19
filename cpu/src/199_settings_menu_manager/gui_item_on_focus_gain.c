/* @k10d gui_item_on_focus_gain @ 0x104943d2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on the object, and if it returns non-zero, iterates a linked
 *   list calling a virtual method on each element.
 * summary:
 *   The function performs a virtual call on the object at param_1 using vtable offset 0x7c.
 *   If the result is non-zero, it iterates through a list of pointers stored between
 *   offsets 0x18 and 0x1c of the object. For each item in the list, it performs another
 *   virtual call using the item's own vtable at offset 0xc. Finally, it calls
 *   gui_item_listener_on_focus_gain and sets a flag at offset 9 of the object to
 *   1. The specific camera subsystem role is not determinable from the pseudocode alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_item_on_focus_gain(cls_105b4ad4 *raw_self)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  int slot15_result;
  int *sub_ptr;
  int child_obj;
  int vtbl_ptr;

  {
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)self->base.vtable;
    slot15_result = (int)vt[15].fn((int)raw_self + (int)vt[15].adj);
  }
  if (slot15_result != 0) {
    sub_ptr = (int *)self->sub_items.begin;
    if ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end) {
      do {
        child_obj = *sub_ptr;
        vtbl_ptr = *(int *)(child_obj + 0xc);
        {
          vtbl_entry *vt2 = (vtbl_entry *)(uintptr_t)vtbl_ptr;
          vt2[1].fn(child_obj + (int)*(short *)((char *)vt2 + 8), 1);
        }
        sub_ptr = sub_ptr + 1;
      } while ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end);
    }
    gui_item_listener_on_focus_gain((uint32_t)raw_self);
    self->base.dirty = 1;
  }
}
