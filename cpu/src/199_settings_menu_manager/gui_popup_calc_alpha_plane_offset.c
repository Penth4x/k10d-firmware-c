/* @k10d gui_popup_calc_alpha_plane_offset @ 0x1049552c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 199_settings_menu_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_component.h"

int gui_popup_calc_alpha_plane_offset(int raw_self)
{
  GuiPopupWindow *self = (GuiPopupWindow *)(void *)raw_self;
  struct {   /* the stock frame: SP-0x24 .. SP+0x0, every local at its stock offset */
    uint8_t _pad_0[4];
    uint8_t auStack_20[4];
    uint32_t auStack_1c[5];
    uint8_t _pad_1c[8];
  } _frm;
  int osd_info;
  int copy_off;
  int prev_off;
  int fb_width;
  int fb_height;
  int rect_x;
  int rect_y;
  uint stride_w;
  uint32_t *dims_pair;

  dims_pair = _frm.auStack_1c + 1;
  alloc_and_zero_two_words_1045c3bc(dims_pair);
  osd_info = *(int *)((uintptr_t)self->osd_ctx + 4);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)_frm.auStack_1c + copy_off + 8) = *(uint32_t *)(prev_off + osd_info + 0x10);
    copy_off = prev_off;
  } while (prev_off != 0);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((uint8_t *)&_frm + copy_off) = *(uint32_t *)((int)_frm.auStack_1c + copy_off + 8);
    copy_off = prev_off;
  } while (prev_off != 0);
  copy_off = 8;
  do {
    prev_off = copy_off - 4;
    *(uint32_t *)((int)_frm.auStack_1c + copy_off) = *(uint32_t *)((uint8_t *)&_frm + copy_off);
    copy_off = prev_off;
  } while (prev_off != 0);
  free_heap_if_flagged_1045c402(_frm.auStack_20, 2);
  fb_width = return_first_word_1045c514(dims_pair);
  fb_height = read_struct_field_at_offset_4(dims_pair);
  rect_x = call_single_helper_1045c0f2((uint32_t *)self->popup_rect);
  rect_y = call_single_helper_with_param_1045c10e((int)self->popup_rect);
  stride_w = return_first_word_1045c514(dims_pair);
  free_heap_if_flagged_1045c402(dims_pair, 2);
  return ((uint)(fb_width * fb_height * 3) >> 1) + rect_x / 2 + rect_y * (stride_w >> 1);
}

