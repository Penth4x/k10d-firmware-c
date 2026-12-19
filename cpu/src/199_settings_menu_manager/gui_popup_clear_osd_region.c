/* @k10d gui_popup_clear_osd_region @ 0x10495188
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * purpose:
 *   Reads sensor state, computes three derived values, and reports them via a common output
 *   helper.
 * summary:
 *   The function checks two status functions on a sub-object at param_1+0x80; if both are
 *   zero, it calls an error handler. It then copies 8 bytes from a linked list node into a
 *   local buffer, calls a processing helper, and reads three integer values from param_1
 *   via separate getters. It calculates half-values of two of these integers and calls
 *   gui_popup_fill_plane_rect three times with different combinations of the raw and
 *   halved values, likely reporting different sensor or AFE metrics.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

void gui_popup_clear_osd_region(int raw_self, void *arg2, void *arg3, void *arg4)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;
  uint16_t half_stride;
  uint32_t *dims_pair;
  int osd_info;
  int copy_off;
  int prev_off;
  int rect_w;
  uint rect_h;
  int plane_off;
  uint half_w;
  uint32_t *rect_ptr;
  uint half_h;
  int fb_base;
  int fb_width;
  uint8_t *arg_bytes;
  uint16_t *arg_halves;
  /* stock frame offsets 0x4c..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint32_t auStack_4c[2];
    uint8_t pad_0_[32];
    uint32_t uStack_24;
    uint8_t auStack_20[4];
    uint32_t auStack_1c[5];
  } frame_;
  arg_bytes = (uint8_t *)frame_.auStack_4c;
  arg_halves = (uint16_t *)frame_.auStack_4c;
  rect_ptr = (uint32_t *)self->popup_rect;
  if ((call_helper_with_offset_pointer_1045c1ce((int)rect_ptr) == 0) ||
      (read_field_at_offset_8_1045c1b4((int)rect_ptr) == 0)) {
    console_printf((void *)0x105b4eac/*ROM*/, arg2, arg3, arg4);
  }
  dims_pair = frame_.auStack_1c + 1;
  alloc_and_zero_two_words_1045c3bc(dims_pair);
  osd_info = *(int *)((uintptr_t)self->osd_ctx + 4);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)frame_.auStack_1c + copy_off + 8) = *(uint32_t *)(prev_off + osd_info + 0x10);
    copy_off = prev_off;
  } while (prev_off != 0);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)(frame_.auStack_20 + copy_off - 4) = *(uint32_t *)((int)frame_.auStack_1c + copy_off + 8);
    copy_off = prev_off;
  } while (prev_off != 0);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)frame_.auStack_1c + copy_off) = *(uint32_t *)(frame_.auStack_20 + copy_off - 4);
    copy_off = prev_off;
  } while (prev_off != 0);
  free_heap_if_flagged_1045c402(frame_.auStack_20, 2);
  rect_w = increment_callee_result_1045c1c4((uint)rect_ptr);
  rect_h = increment_callee_result_1045c1de(rect_ptr);
  call_single_helper_1045c0f2(rect_ptr);
  fb_width = return_first_word_1045c514(dims_pair);
  fb_base = gui_popup_get_osd_fb_base();
  plane_off = gui_popup_calc_cb_plane_offset(raw_self);
  half_stride = (uint16_t)(fb_width / 2);
  arg_halves[1] = half_stride;
  frame_.uStack_24 = 0x80;
  half_w = (uint)(rect_w / 2) & 0xffff;
  half_h = (uint)((int)rect_h / 2) & 0xffff;
  arg_bytes[7] = 0x80;
  gui_popup_fill_plane_rect(raw_self, fb_base + plane_off, half_w, half_h, arg_halves[1], arg_bytes[7]);
  fb_base = gui_popup_get_osd_fb_base();
  plane_off = gui_popup_calc_cr_plane_offset(raw_self);
  arg_halves[1] = half_stride;
  arg_bytes[7] = (char)frame_.uStack_24;
  gui_popup_fill_plane_rect(raw_self, fb_base + plane_off, half_w, half_h, arg_halves[1], arg_bytes[7]);
  fb_base = gui_popup_get_osd_fb_base();
  plane_off = gui_popup_calc_alpha_plane_offset(raw_self);
  arg_halves[1] = half_stride;
  arg_bytes[7] = 0;
  gui_popup_fill_plane_rect(raw_self, fb_base + plane_off, half_w, rect_h & 0xffff, arg_halves[1], arg_bytes[7]);
  free_heap_if_flagged_1045c402(dims_pair, 2);
}
