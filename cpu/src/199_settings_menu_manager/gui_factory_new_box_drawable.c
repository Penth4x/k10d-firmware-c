/* @k10d gui_factory_new_box_drawable @ 0x104965d4
 * name: verified (structural evidence: heap_alloc(0x28); cls_105b3e0c_new; alloc_two_word_pair; copy_two_shorts; store_value_at_offset)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a box drawable (0x28 bytes), initializing its dimensions and
 *   optional fill color.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_new_box_drawable(void *unused_base, int fill_color, uint32_t pos_x, uint32_t pos_y)
{
  cls_105b3e0c *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105b3e0c *)heap_alloc((void *)0x28);
  if (obj == (cls_105b3e0c *)0x0) {
    obj = (cls_105b3e0c *)0x0;
  }
  else {
    cls_105b3e0c_new(obj);
  }
  pair_result = (uintptr_t)(alloc_two_word_pair_1045bc2e(pair_buf, pos_x, pos_y));
  copy_two_shorts_from_source((uint16_t *)(obj), (uint32_t *)(pair_result));
  free_heap_block_if_flagged_1045bc54(pair_buf, 2);
  if (fill_color != 0) {
    store_value_at_offset_0x24_1048d938((int)obj, fill_color);
  }
  return (int)obj;
}
