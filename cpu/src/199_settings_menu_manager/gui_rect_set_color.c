/* @k10d gui_rect_set_color @ 0x104949f6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Calls virtual slot 5 of an object's vtable and sets a flag byte at offset 9.
 * summary:
 *   The function dereferences a pointer at offset 0x20 of the object pointed to by param_1
 *   to get a sub-object. It then performs a virtual call to slot 5 (offset 0x2c) of that
 *   sub-object, passing the adjusted this pointer and param_2. Finally, it sets the byte at
 *   offset 9 of the original object to 1. No specific camera subsystem behavior is evident
 *   from the code alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_rect_set_color(cls_105b989c *raw_self, uint16_t color)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;

  {
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)gui_drawable_vtable(self->drawable);
    vt[5].fn((int)self->drawable + (int)vt[5].adj, color);
  }
  self->dirty = 1;
}
