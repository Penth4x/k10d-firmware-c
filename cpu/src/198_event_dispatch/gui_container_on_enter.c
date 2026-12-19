/* @k10d gui_container_on_enter @ 0x1049358e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 198_event_dispatch (unit names are model-proposed)
 * purpose:
 *   Initializes an object structure at param_1 and invokes a virtual method on a linked
 *   object if present.
 * summary:
 *   Calls three unknown initialization functions (gui_container_draw_children,
 *   gui_item_on_focus_gain, gui_container_find_default_focus). Stores the result of
 *   gui_container_find_default_focus at offset 0x60 of the object. If the stored pointer is non-
 *   null and its first field is non-zero, it performs a virtual call on the object pointed
 *   to by the first field's offset 0xc. The specific camera subsystem is not identifiable
 *   from the provided pseudocode or unknown callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_component.h"

void gui_container_on_enter(cls_105b44b4 *raw_self)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  int *focused;
  int focused_obj;
  int vtbl_ptr;

  gui_container_draw_children(raw_self);
  gui_item_on_focus_gain((GuiItem *)(void *)(raw_self));
  focused = (int *)gui_container_find_default_focus((int)raw_self);
  self->focused_item = (GuiComponent **)focused;
  if ((focused != (int *)0x0) && (focused_obj = *focused, focused_obj != 0)) {
    vtbl_ptr = *(int *)(focused_obj + 0xc);
    {
      const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
      vt[7].fn(vt[7].adj + focused_obj);
    }
  }
}
