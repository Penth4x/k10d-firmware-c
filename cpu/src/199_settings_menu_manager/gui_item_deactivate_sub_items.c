/* @k10d gui_item_deactivate_sub_items @ 0x1049463e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Iterates over a pointer range and invokes a virtual method on each element.
 * summary:
 *   The function reads a start pointer from offset 0x18 and an end pointer from offset 0x1c
 *   of the object in param_1. It loops through the array of pointers, dereferencing each to
 *   get an object, then calls a virtual function (slot 0xc4/4 = 49) on that object. The
 *   virtual call passes the object pointer adjusted by a this-adjustment value stored at
 *   offset 0xc0 of the vtable. No specific camera subsystem is identifiable from the code
 *   alone.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_item_deactivate_sub_items(cls_105b4dac *raw_self)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  int *sub_ptr;
  int child_obj;
  int vtbl_ptr;

  sub_ptr = (int *)self->sub_items.begin;
  if ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end) {
    do {
      child_obj = *sub_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
        vt[24].fn(child_obj + (int)vt[24].adj);
      }
      sub_ptr = sub_ptr + 1;
    } while ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end);
  }
}
