/* @k10d dispatch_mode_update_request_1038b660 @ 0x1038b660
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"

void dispatch_mode_update_request_1038b660(uint32_t mode_obj_base, int menu_item, uint32_t *word_pair_src, uint32_t mode_index)

{
  short this_adj;
  int first_word;
  int second_word;
  int vtbl_base;
  uint32_t *out_buf;
  uint32_t *pair_buf;
  uint32_t auStack_4c[3];
  uint32_t out_pair[2];

  pair_buf = auStack_4c + 1;
  auStack_4c[0] = mode_index;
  gui_point_new((GuiPoint *)(void *)pair_buf, 0, 0);
  switch (auStack_4c[0]) {
  case 0:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 6);
    first_word = gui_point_get_x((const GuiPoint *)(const void *)word_pair_src);
    second_word = gui_point_get_y((const GuiPoint *)(const void *)word_pair_src);
    gui_point_set((GuiPoint *)(void *)pair_buf, first_word + 0x36, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    out_pair[1] = pair_buf[1];
    out_pair[0] = pair_buf[0];
    out_buf = out_pair;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  case 1:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 6);
    first_word = gui_point_get_x((const GuiPoint *)(const void *)word_pair_src);
    second_word = gui_point_get_y((const GuiPoint *)(const void *)word_pair_src);
    gui_point_set((GuiPoint *)(void *)pair_buf, first_word + 0x42, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    out_pair[1] = pair_buf[1];
    out_pair[0] = pair_buf[0];
    out_buf = out_pair;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  case 2:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 6);
    first_word = gui_point_get_x((const GuiPoint *)(const void *)word_pair_src);
    second_word = gui_point_get_y((const GuiPoint *)(const void *)word_pair_src);
    gui_point_set((GuiPoint *)(void *)pair_buf, first_word + 0x4e, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    out_pair[1] = pair_buf[1];
    out_pair[0] = pair_buf[0];
    out_buf = out_pair;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  case 3:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 2);
    first_word = gui_point_get_x((const GuiPoint *)(const void *)word_pair_src);
    second_word = gui_point_get_y((const GuiPoint *)(const void *)word_pair_src);
    gui_point_set((GuiPoint *)(void *)pair_buf, first_word + 0x5a, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    out_pair[1] = pair_buf[1];
    out_pair[0] = pair_buf[0];
    out_buf = out_pair;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  case 4:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 6);
    first_word = gui_point_get_x((const GuiPoint *)(const void *)word_pair_src);
    second_word = gui_point_get_y((const GuiPoint *)(const void *)word_pair_src);
    gui_point_set((GuiPoint *)(void *)pair_buf, first_word + 0x66, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    out_pair[1] = pair_buf[1];
    out_pair[0] = pair_buf[0];
    out_buf = out_pair;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  case 5:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 6);
    first_word = gui_point_get_x((const GuiPoint *)(const void *)word_pair_src);
    second_word = gui_point_get_y((const GuiPoint *)(const void *)word_pair_src);
    gui_point_set((GuiPoint *)(void *)pair_buf, first_word + 0x72, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    out_pair[1] = pair_buf[1];
    out_pair[0] = pair_buf[0];
    out_buf = out_pair;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  case 6:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 6);
    first_word = gui_point_get_x((const GuiPoint *)(const void *)word_pair_src);
    second_word = gui_point_get_y((const GuiPoint *)(const void *)word_pair_src);
    gui_point_set((GuiPoint *)(void *)pair_buf, first_word + 0x7e, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    out_pair[1] = pair_buf[1];
    out_pair[0] = pair_buf[0];
    out_buf = out_pair;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  default:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[1].fn(
        *(short *)(*(int *)(menu_item + 0xc) + 8) + menu_item, 0);
    goto LAB_1038ba0c;
  }
  gui_point_delete((GuiPoint *)(void *)out_buf, 2);
LAB_1038ba0c:
  gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
  return;
}
