/* @k10d gui_factory_new_numeric_drawable @ 0x104964de
 * name: verified (structural evidence: heap_alloc(0x30); cls_105b3f00_new; alloc_two_word_pair; copy_two_shorts; store_three_field_record)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a numeric drawable (0x30 bytes), initializing its dimensions
 *   and optional format fields.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_new_numeric_drawable(void *unused_base, int format_ptr, uint32_t pos_x, uint32_t pos_y,
                                     uint8_t min_digits, char max_digits)
{
  cls_105b3f00 *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105b3f00 *)heap_alloc((void *)0x30);
  if (obj == (cls_105b3f00 *)0x0) {
    obj = (cls_105b3f00 *)0x0;
  }
  else {
    cls_105b3f00_new(obj);
  }
  pair_result = (uintptr_t)(alloc_two_word_pair_1045bc2e(pair_buf, pos_x, pos_y));
  copy_two_shorts_from_source((uint16_t *)(obj), (uint32_t *)(pair_result));
  free_heap_block_if_flagged_1045bc54(pair_buf, 2);
  if (format_ptr != 0) {
    store_three_field_record((int)obj, (uint16_t *)format_ptr, min_digits, max_digits == '\0');
  }
  return (int)obj;
}
