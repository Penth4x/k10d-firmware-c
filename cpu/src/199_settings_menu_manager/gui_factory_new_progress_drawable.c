/* @k10d gui_factory_new_progress_drawable @ 0x1049655a
 * name: verified (structural evidence: heap_alloc(0x30); cls_105b3cfc_new; alloc_two_word_pair; copy_two_shorts; store_four_words)
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a progress drawable (0x30 bytes), initializing its dimensions,
 *   fill color, and bar thickness.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

int gui_factory_new_progress_drawable(void *unused_base, uint16_t fill_color, int pos_x, int pos_y,
                                      uint16_t width, uint16_t height)
{
  cls_105b3cfc *obj;
  uint32_t pair_result;
  uint16_t *fill_ptr;
  /* stock frame offsets 0x28..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_28[1];
    uint8_t pad_0_[20];
    uint32_t auStack_10[2];
  } frame_;

  fill_ptr = (uint16_t *)frame_.auStack_28;
  obj = (cls_105b3cfc *)heap_alloc((void *)0x30);
  if (obj == (cls_105b3cfc *)0x0) {
    obj = (cls_105b3cfc *)0x0;
  }
  else {
    cls_105b3cfc_new(obj);
  }
  pair_result = (uintptr_t)(alloc_two_word_pair_1045bc2e(frame_.auStack_10, pos_x, pos_y));
  copy_two_shorts_from_source((uint16_t *)(obj), (uint32_t *)(pair_result));
  free_heap_block_if_flagged_1045bc54(frame_.auStack_10, 2);
  fill_ptr[1] = fill_color;
  store_four_words_at_struct_offsets((int)obj, width, height, 4, fill_ptr[1]);
  return (int)obj;
}
