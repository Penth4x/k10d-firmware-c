/* @k10d gui_rect_set_bounds @ 0x10494a7a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_rect_set_bounds(cls_105b989c *raw_self, uint32_t x, uint32_t y,
                         uint32_t w, uint16_t h, uint16_t extra)
{
  GuiComponent *self = (GuiComponent *)(void *)raw_self;
  short adj_slot2;
  void *pair_ptr;
  uint32_t auStack_10[2];
  int drawable_obj;
  int vtbl_ptr;

  {
    vtbl_entry *vt = (vtbl_entry *)(uintptr_t)self->vtable;
    vt[31].fn((int)raw_self + (int)vt[31].adj, &h, &extra);
  }
  drawable_obj = (int)(uintptr_t)self->drawable;
  vtbl_ptr = *(int *)(drawable_obj + 0x20);
  {
    vtbl_entry *vt2 = (vtbl_entry *)(uintptr_t)vtbl_ptr;
    vt2[4].fn(drawable_obj + (int)vt2[4].adj, h, extra, x);
  }
  adj_slot2 = *(short *)((char *)(uintptr_t)self->vtable + 0x10);
  pair_ptr = alloc_two_word_pair_1045bc2e(auStack_10, y, w);
  {
    vtbl_entry *vt3 = (vtbl_entry *)(uintptr_t)self->vtable;
    vt3[2].fn((int)raw_self + (int)adj_slot2, pair_ptr);
  }
  free_heap_block_if_flagged_1045bc54(auStack_10, 2);
  self->dirty = 1;
}
