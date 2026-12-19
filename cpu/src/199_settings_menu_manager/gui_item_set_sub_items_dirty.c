/* @k10d gui_item_set_sub_items_dirty @ 0x10494388
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_item_set_sub_items_dirty(cls_105b48dc *raw_self, uint32_t flags)
{
  GuiItem *self = (GuiItem *)(void *)raw_self;
  int *sub_ptr;
  int child_obj;
  int vtbl_ptr;

  gui_component_set_dirty((int)raw_self, (uint8_t)flags);
  sub_ptr = (int *)self->sub_items.begin;
  if ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end) {
    do {
      child_obj = *sub_ptr;
      vtbl_ptr = *(int *)(child_obj + 0xc);
      {
        vtbl_entry *vt = (vtbl_entry *)vtbl_ptr;
        vt[21].fn(child_obj + (int)vt[21].adj, flags);
      }
      sub_ptr = sub_ptr + 1;
    } while ((uint32_t)(uintptr_t)sub_ptr != (uint32_t)(uintptr_t)self->sub_items.end);
  }
}
