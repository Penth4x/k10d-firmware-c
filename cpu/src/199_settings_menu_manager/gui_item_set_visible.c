/* @k10d gui_item_set_visible @ 0x10494596
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Sets a flag in the object and invokes virtual slot 1 on each element in an internal
 *   range.
 * summary:
 *   The function writes param_2 to offset 8 and 1 to offset 9 of the object pointed to by
 *   param_1. It then iterates through a range defined by pointers at offsets 0x18 and 0x1c.
 *   For each element in this range, it retrieves a vtable pointer from offset 0xc and calls
 *   virtual slot 1 (offset 0xc) with the element as the first argument and 0 as the second.
 *   This pattern is typical for notifying observers or listeners of a state change or event
 *   completion.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_item_set_visible(int raw_self, uint8_t visible)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  int *sub_ptr;
  int child_obj;
  int vtbl_ptr;

  self->base.visible = visible;
  self->base.dirty = 1;
  sub_ptr = (int *)self->sub_items.begin;
  if (sub_ptr != (int *)self->sub_items.end) {
    do {
      child_obj = *sub_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
        vt[1].fn(child_obj + (int)*(short *)((char *)vt + 8), 0);
      }
      sub_ptr = sub_ptr + 1;
    } while (sub_ptr != (int *)self->sub_items.end);
  }
}
