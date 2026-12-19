/* @k10d gui_item_add_sub_item @ 0x10494188
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Invokes a virtual method on an object and then calls a helper with a derived pointer.
 * summary:
 *   The function performs a virtual call on the object pointed to by param_2, using the
 *   vtable entry at offset 0xc. It then calls forward_struct_and_second_field, passing a
 *   pointer to param_1+0x18 and the address of a local variable initialized to param_2.
 *   Finally, it returns 1.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

uint32_t gui_item_add_sub_item(int raw_self, void *child)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  int child_ptr = (int)child;
  int iStack_c;

  {
    vtbl_entry *vt = (vtbl_entry *)(*(int *)(child_ptr + 0xc));
    vt[1].fn((int)*(short *)((char *)vt + 8) + child_ptr, 0);
  }
  iStack_c = child_ptr;
  forward_struct_and_second_field((int *)&self->sub_items, &iStack_c);
  return 1;
}
