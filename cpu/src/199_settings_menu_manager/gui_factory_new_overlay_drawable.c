/* @k10d gui_factory_new_overlay_drawable @ 0x10496644
 * name: verified (structural evidence: heap_alloc(0x30); cls_105b3ec0_new; alloc_two_word_pair; copy_two_shorts)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs an overlay drawable (0x30 bytes), initializing its dimensions.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_new_overlay_drawable(void *unused_base, uint32_t pos_x, uint32_t pos_y)
{
  cls_105b3ec0 *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105b3ec0 *)heap_alloc((void *)0x30);
  if (obj == (cls_105b3ec0 *)0x0) {
    obj = (cls_105b3ec0 *)0x0;
  }
  else {
    cls_105b3ec0_new(obj);
  }
  pair_result = (uintptr_t)(alloc_two_word_pair_1045bc2e(pair_buf, pos_x, pos_y));
  copy_two_shorts_from_source((uint16_t *)(obj), (uint32_t *)(pair_result));
  free_heap_block_if_flagged_1045bc54(pair_buf, 2);
  return (int)obj;
}
