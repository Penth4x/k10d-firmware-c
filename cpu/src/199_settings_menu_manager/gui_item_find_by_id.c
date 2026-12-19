/* @k10d gui_item_find_by_id @ 0x1049432e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Iterates a linked list of objects, calling a virtual method on each until one returns
 *   non-zero.
 * summary:
 *   The function first checks if the object at param_1+4 matches param_2, returning param_1
 *   if so. Otherwise, it iterates through a range of pointers defined by fields at
 *   param_1+0x18 and param_1+0x1c. For each pointer, it performs a virtual call (slot 0x25)
 *   with param_2 as an argument. If the call returns non-zero, that value is returned;
 *   otherwise, it continues to the next item. Returns 0 if no handler matches.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

cls_105b48dc * gui_item_find_by_id(cls_105b48dc *raw_self, int id)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  cls_105b48dc *result;
  int *sub_ptr;
  int child_obj;
  int vtbl_ptr;

  if (((int)self->base.component_id == id) && (raw_self != (cls_105b48dc *)0x0)) {
    return raw_self;
  }

  sub_ptr = (int *)self->sub_items.begin;
  if ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end) {
    do {
      child_obj = *sub_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
        result = (cls_105b48dc *)vt[25].fn(child_obj + (int)*(short *)((char *)vt + 200), id);
      }
      if (result != (cls_105b48dc *)0x0) {
        return result;
      }
      sub_ptr = sub_ptr + 1;
    } while ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end);
  }
  return (cls_105b48dc *)0x0;
}
