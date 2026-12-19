/* @k10d gui_focus_container_on_exit @ 0x104940b4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 198_event_dispatch (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_item.h"
#include "gui_component.h"

void gui_focus_container_on_exit(cls_105b47b4 *raw_self)
{
  GuiContainer *self = (GuiContainer *)(void *)raw_self;
  uint32_t sram_block;
  int child_obj;
  int vtbl_ptr;
  int *child_ptr;
  int result;

  sram_block = get_or_init_sram_block_10409fec();
  empty_stub_1040a01e(sram_block, self->base.base.component_id);

  if (gui_component_is_visible((uint32_t)raw_self) != 0) {
    gui_item_render((GuiItem *)(void *)(raw_self));

    child_ptr = (int *)self->children.begin;
    if ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end) {
      do {
        child_obj = *child_ptr;
        vtbl_ptr = *(int *)(child_obj + 0xc);
        {
          const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
          result = (int)vt[13].fn(vt[13].adj + child_obj);
        }
        if (result == 0) {
          {
            const vtbl_entry *vt2 = (const vtbl_entry *)vtbl_ptr;
            vt2[10].fn(vt2[10].adj + child_obj);
          }
        }
        child_ptr = child_ptr + 1;
      } while ((uint32_t)(uintptr_t)child_ptr != (uint32_t)(uintptr_t)self->children.end);
    }

    if (self->focused_item != (GuiComponent **)0) {
      vtbl_ptr = *(int *)(*(uint32_t *)self->focused_item + 0xc);
      {
        const vtbl_entry *vt = (const vtbl_entry *)vtbl_ptr;
        vt[10].fn(*(uint32_t *)self->focused_item + (int)vt[10].adj);
      }
    }
  }

  gui_container_set_children_dirty((cls_105b4dac *)raw_self, 0);
  sram_block = get_or_init_sram_block_10409fec();
  empty_stub_1040a020(sram_block, self->base.base.component_id);
}
