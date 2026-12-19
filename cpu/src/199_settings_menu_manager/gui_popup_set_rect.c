/* @k10d gui_popup_set_rect @ 0x10494f30
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Copies two 8-byte blocks from helper outputs into offsets 0x80 and 0xa4 of the object
 *   and sets a flag byte.
 * summary:
 *   The function calls two unnamed helpers (0x1045c290, 0x1045bce8) to produce two 8-byte
 *   buffers on the stack, then copies each into the object at param_1+0x80 and param_1+0xa4
 *   via 4-byte word loops. It calls copy_eight_bytes_1045bf68 with (param_1+0x80, param_2),
 *   sets byte param_1+9 to 1, and calls free_heap_block_if_flagged_1045bc54 on the stack
 *   buffers (likely a free/destroy). No camera-specific subsystem is evident from the code
 *   or callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_popup_set_rect(cls_105b4dac *raw_self, void *rect_src)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;
  int prev_off;
  int copy_off;
  int *rect_ptr;
  uint32_t auStack_30[2];   /* a two-word pair: stock's next slot is its second word */
  struct {   /* stock frame layout: SP-0x2c .. SP-0x8 (0x24 bytes, merged) */
    uint32_t uStack_2c;  /* +0x00 */
    uint8_t auStack_28[4];  /* +0x04 */
    uint32_t uStack_24;  /* +0x08 */
    uint8_t auStack_20[24];  /* +0x0c */
  } _cfg_2c;

  rect_ptr = (int *)self->popup_rect;
  FUN_1045c290((int)(_cfg_2c.auStack_28), (int)rect_ptr);
  compute_and_store_vector_delta((int)(auStack_30), (int *)(rect_src), (int *)(_cfg_2c.auStack_28));
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)&_cfg_2c.uStack_24 + copy_off) = *(uint32_t *)((uint8_t *)auStack_30 + copy_off - 4);
    copy_off = prev_off;
  } while (prev_off != 0);
  free_heap_block_if_flagged_1045bc54(auStack_30, 2);
  free_heap_block_if_flagged_1045bc54(_cfg_2c.auStack_28, 2);
  copy_eight_bytes_1045bf68(rect_ptr, rect_src);
  add_two_point_structs((int)(_cfg_2c.auStack_28), (int *)(self->preview_pos), (int *)(_cfg_2c.auStack_20));
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)(prev_off + (int)self->preview_pos) = *(uint32_t *)((int)&_cfg_2c.uStack_2c + copy_off);
    copy_off = prev_off;
  } while (prev_off != 0);
  free_heap_block_if_flagged_1045bc54(_cfg_2c.auStack_28, 2);
  self->base.base.base.dirty = 1;
  free_heap_block_if_flagged_1045bc54(_cfg_2c.auStack_20, 2);
}
