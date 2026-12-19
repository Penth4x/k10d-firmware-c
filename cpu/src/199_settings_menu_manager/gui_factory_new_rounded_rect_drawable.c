/* @k10d gui_factory_new_rounded_rect_drawable @ 0x1049645a
 * name: verified (structural evidence: heap_alloc(0x2c); cls_105b3e68_new; alloc_two_word_pair; copy_two_shorts; store_three_words)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a rounded rect drawable (0x2c bytes), clamping dimensions to
 *   minimum 8, and initializing its size and corner radius.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_new_rounded_rect_drawable(void *unused_base, uint32_t color, uint32_t pos_x, uint32_t pos_y,
                                          ushort width, ushort height)
{
  cls_105b3e68 *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  if (width < 8) {
    width = 8;
  }
  if (height < 8) {
    height = 8;
  }
  obj = (cls_105b3e68 *)heap_alloc((void *)0x2c);
  if (obj == (cls_105b3e68 *)0x0) {
    obj = (cls_105b3e68 *)0x0;
  }
  else {
    cls_105b3e68_new(obj);
  }
  pair_result = (uintptr_t)(alloc_two_word_pair_1045bc2e(pair_buf, pos_x, pos_y));
  copy_two_shorts_from_source((uint16_t *)(obj), (uint32_t *)(pair_result));
  free_heap_block_if_flagged_1045bc54(pair_buf, 2);
  store_three_words_at_offset_0x24((int)(obj), (uint16_t)(width), (uint16_t)(height), (uint16_t)(color));
  return (int)obj;
}
