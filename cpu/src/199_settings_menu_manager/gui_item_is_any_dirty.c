/* @k10d gui_item_is_any_dirty @ 0x1049454a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

char gui_item_is_any_dirty(cls_105b48dc *raw_self)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  int *sub_ptr;
  int child_obj;
  int vtbl_ptr;
  char result;

  result = self->base.dirty;
  sub_ptr = (int *)self->sub_items.begin;
  if ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end) {
    do {
      child_obj = *sub_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
        result = ((int)vt[9].fn(child_obj + (int)vt[9].adj) != 0) || (result != '\0');
      }
      sub_ptr = sub_ptr + 1;
    } while ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end);
  }
  return result;
}
