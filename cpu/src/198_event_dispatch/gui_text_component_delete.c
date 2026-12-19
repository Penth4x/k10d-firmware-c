/* @k10d gui_text_component_delete @ 0x10493f2e
 * name: verified (structural evidence: stores vtable 0x105b46cc to *this; heap_free(this) under (param_2 & 1))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Deleting destructor of class cls_105b46cc (vtable 0x105b46cc): resets the vtable,
 *   destroys members/base, frees the object when flags&1.
 * summary:
 *   VERIFIED: stores vtable 0x105b46cc to *this; heap_free(this) under (param_2 & 1)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_leaf.h"
#include "gui_component.h"

void gui_text_component_delete(cls_105b46cc *raw_self, uint flags)
{
  GuiTextComponent *self;

  if (raw_self != (cls_105b46cc *)0x0) {
    self = (GuiTextComponent *)(void *)raw_self;
    self->base.vtable = (const vtbl_entry *)GUI_VTABLE_TEXT;
    heap_free((void *)self->text_buf.data);
    gui_leaf_delete((GuiLeaf *)(void *)(raw_self), 0);
    if ((flags & 1) != 0) {
      heap_free((void *)raw_self);
    }
  }
}
