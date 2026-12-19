/* @k10d gui_factory_new_bitmap_drawable @ 0x104962ea
 * name: verified (structural evidence: heap_alloc(0x34); cls_105b3ee0_new; alloc_two_word_pair; copy_two_shorts; write_two_fields)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a bitmap drawable (0x34 bytes), initializing its dimensions
 *   and optional field.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_new_bitmap_drawable(void *unused_base, int field_value, uint32_t pair_arg_lo, uint32_t pair_arg_hi)
{
  cls_105b3ee0 *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105b3ee0 *)heap_alloc((void *)0x34);
  if (obj == (cls_105b3ee0 *)0x0) {
    obj = (cls_105b3ee0 *)0x0;
  }
  else {
    cls_105b3ee0_new(obj);
  }
  pair_result = (uintptr_t)(alloc_two_word_pair_1045bc2e(pair_buf, pair_arg_lo, pair_arg_hi));
  copy_two_shorts_from_source((uint16_t *)(obj), (uint32_t *)(pair_result));
  free_heap_block_if_flagged_1045bc54(pair_buf, 2);
  if (field_value != 0) {
    write_two_fields_to_struct(obj, field_value, 7);
  }
  return (int)obj;
}
