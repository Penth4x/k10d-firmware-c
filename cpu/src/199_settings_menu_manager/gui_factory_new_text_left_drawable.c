/* @k10d gui_factory_new_text_left_drawable @ 0x104966a2
 * name: verified (structural evidence: heap_alloc(0x34); cls_105d722c_new; alloc_two_word_pair; copy_two_shorts; drawable vt[4])
 * unit: 199_settings_menu_manager
 * purpose:
 *   Allocates and constructs a left-aligned text drawable (0x34 bytes), initializing its
 *   dimensions and optional font.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_factory_new_text_left_drawable(void *unused_base, int font_ptr, uint32_t font_size, uint32_t pos_x, ushort pos_y)
{
  cls_105d722c *obj;
  uint32_t pair_result;
  uint32_t pair_buf [2];

  obj = (cls_105d722c *)heap_alloc((void *)0x34);
  if (obj != (cls_105d722c *)0x0) {
    cls_105d722c_new(obj);
    pair_result = (uintptr_t)(alloc_two_word_pair_1045bc2e(pair_buf, pos_x, (uint)pos_y));
    copy_two_shorts_from_source((uint16_t *)(obj), (uint32_t *)(pair_result));
    free_heap_block_if_flagged_1045bc54(pair_buf, 2);
    if (font_ptr != 0) {
      vtbl_entry *vt = (vtbl_entry *)(uintptr_t)gui_drawable_vtable((void *)obj);
      vt[4].fn((int)obj + (int)vt[4].adj, font_ptr, font_size);
    }
  }
  return (int)obj;
}
