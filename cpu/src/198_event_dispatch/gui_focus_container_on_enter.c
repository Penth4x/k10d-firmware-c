/* @k10d gui_focus_container_on_enter @ 0x10493fe0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Stores a pointer from a helper into param_1+0x60 and invokes a virtual method on that
 *   object.
 * summary:
 *   Calls gui_container_find_default_focus to obtain an object pointer and stores it at offset 0x60
 *   of param_1. It then performs a virtual call through the object's vtable (slot derived
 *   from offset 0x3c) with a this-adjustment, and finally calls gui_item_on_focus_gain
 *   with param_1. The specific subsystem is not identifiable from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_component.h"

void gui_focus_container_on_enter(cls_105b47b4 *raw_self)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int *focused;
  int vtbl_ptr;

  focused = (int *)gui_container_find_default_focus((int)raw_self);
  self->focused_item = (GuiComponent **)focused;
  if (focused != (int *)0) {
    vtbl_ptr = *(int *)(*focused + 0xc);
    {
      const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
      vt[7].fn(*focused + (int)vt[7].adj);
    }
    gui_item_on_focus_gain((GuiItem *)(void *)(raw_self));
  }
}
