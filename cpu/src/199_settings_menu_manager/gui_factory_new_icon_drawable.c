/* @k10d gui_factory_new_icon_drawable @ 0x1049635c
 * name: verified (structural evidence: heap_alloc(0x28); cls_105b3ea0_new; alloc_two_word_pair; copy_two_shorts; write_two_bytes)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs an icon drawable (0x28 bytes), initializing its dimensions
 *   and optional field.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_new_icon_drawable(void *unused_base, int field_value, void *pos_x, void *pos_y)
{
  cls_105b3ea0 *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105b3ea0 *)heap_alloc((void *)0x28);
  if (obj == (cls_105b3ea0 *)0x0) {
    obj = (cls_105b3ea0 *)0x0;
  }
  else {
    cls_105b3ea0_new(obj);
  }
  pair_result = (uintptr_t)(alloc_two_word_pair_1045bc2e(pair_buf, (uint32_t)(pos_x), (uint32_t)(pos_y)));
  copy_two_shorts_from_source((uint16_t *)(obj), (uint32_t *)(pair_result));
  free_heap_block_if_flagged_1045bc54(pair_buf, 2);
  if (field_value != 0) {
    write_two_bytes_to_offset_0x24((int)obj, (short)field_value);
  }
  return (int)obj;
}
