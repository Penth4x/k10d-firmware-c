/* @k10d gui_decorator_find_by_id @ 0x1049492e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls a virtual method on an object if a status check returns zero.
 * summary:
 *   The function first calls gui_item_find_by_id. If the return value is 0, it
 *   dereferences a pointer at offset 0x48 in param_1 to get an object pointer, then reads a
 *   vtable pointer from that object. It performs a virtual call using slot 0xcc/4 (slot 33)
 *   with a this-adjustment read from offset 200 of the vtable, passing param_2 as the
 *   second argument. The specific subsystem is not identifiable from the provided
 *   information.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_decorator_find_by_id(cls_105b4ad4 *raw_self, int id)
{
  GuiDecoratorItem *self = (GuiDecoratorItem *)(void *)raw_self;
  int found;
  int wrapped_obj;
  int vtbl_ptr;

  found = (int)(uintptr_t)gui_item_find_by_id((cls_105b48dc *)raw_self, id);
  if (found == 0) {
    if (self->wrapped != (GuiComponent *)0) {
      wrapped_obj = (int)(uintptr_t)self->wrapped;
      vtbl_ptr = *(int *)(wrapped_obj + 0xc);
      {
        vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
        vt[25].fn(wrapped_obj + (int)*(short *)((char *)vt + 200), id);
      }
    }
  }
}
