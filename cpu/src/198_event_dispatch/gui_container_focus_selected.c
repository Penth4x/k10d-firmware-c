/* @k10d gui_container_focus_selected @ 0x10493af4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 6 of an object reached via a pointer at offset 0x60 of the input
 *   object.
 * summary:
 *   Reads a pointer from param_1+0x60, then reads a sub-object pointer from offset 0xc of
 *   that. It then performs a Cfront-style virtual call on the sub-object using vtable
 *   offset 0x3c (slot 6), passing the sub-object adjusted by the this-adjustment short at
 *   vtable offset 0x38. No other side effects are visible.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_container_focus_selected(cls_105b4dac *raw_self)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int focused_obj;
  int vtbl_ptr;

  if (self->focused_item != (GuiComponent **)0) {
    focused_obj = *(int *)self->focused_item;
    vtbl_ptr = *(int *)(focused_obj + 0xc);
    {
      const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
      vt[7].fn(focused_obj + (int)vt[7].adj);
    }
  }
}
