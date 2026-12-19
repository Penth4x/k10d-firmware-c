/* @k10d gui_factory_new_rect_drawable @ 0x104963cc
 * name: verified (structural evidence: heap_alloc(0x2c); cls_105b3d9c_new; alloc_two_word_pair; copy_two_shorts; drawable vt[4])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a rect drawable (0x2c bytes), clamping dimensions to minimum
 *   2, and initializing its size via the drawable vtable.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_new_rect_drawable(void *unused_base, uint32_t color, uint32_t pos_x, uint32_t pos_y,
                                  ushort width, ushort height)
{
  cls_105b3d9c *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  if (width < 2) {
    width = 2;
  }
  if (height < 2) {
    height = 2;
  }
  obj = (cls_105b3d9c *)heap_alloc((void *)0x2c);
  if (obj != (cls_105b3d9c *)0x0) {
    cls_105b3d9c_new(obj);
    pair_result = (uintptr_t)(alloc_two_word_pair_1045bc2e(pair_buf, pos_x, pos_y));
    copy_two_shorts_from_source((uint16_t *)(obj), (uint32_t *)(pair_result));
    free_heap_block_if_flagged_1045bc54(pair_buf, 2);
    {
      vtbl_entry *vt = (vtbl_entry *)(uintptr_t)gui_drawable_vtable((void *)obj);
      vt[4].fn((int)obj + (int)vt[4].adj, width, height, color);
    }
  }
  return (int)obj;
}
