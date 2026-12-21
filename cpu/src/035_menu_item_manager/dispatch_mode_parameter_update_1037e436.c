/* @k10d dispatch_mode_parameter_update_1037e436 @ 0x1037e436
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Selects one of six parameter-update paths based on param_2 and applies it to two object
 *   instances.
 * summary:
 *   Retrieves two object pointers via menu_item_register, toggles a virtual slot (offset
 *   0xc) on each, and then branches on param_2 (0-5). Each branch calls a virtual method at
 *   offset 0xec with argument 2, gathers data via read_first_word_1045bd4c/56, passes it to
 *   store_two_words_to_memory with a distinct offset, copies 8 bytes to a local buffer,
 *   invokes a virtual method at offset 0x14, and finally calls
 *   free_heap_block_if_flagged_1045bc54. The function cleans up local objects via
 *   free_heap_block_if_flagged_1045bc54 before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void dispatch_mode_parameter_update_1037e436(int menu_id, uint32_t case_index)

{
  short adj_b;
  uint32_t *pair_buf;
  int obj_a;
  int obj_b;
  int vtbl_b;
  uint32_t buf_a[2];
  uint32_t pair_words[4];
  uint32_t scratch_pair[2];

  obj_a = menu_item_register(menu_id,0x306001d);
  obj_b = menu_item_register(menu_id,0x306001e);
  (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[1].fn)(*(short *)(*(int *)(obj_a + 0xc) + 8) + obj_a, 1);
  (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(*(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 0);
  (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[3].fn)
            (buf_a, obj_a + ((vtbl_entry *)(*(int *)(obj_a + 0xc)))[3].adj);
  pair_buf = pair_words + 1;
  gui_point_new((GuiPoint *)(void *)pair_buf, 0, 0);
  switch (case_index) {
  case 0:
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].fn)(((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].adj + obj_b, 2);
    obj_a = gui_point_get_x((const GuiPoint *)(const void *)buf_a);
    vtbl_b = gui_point_get_y((const GuiPoint *)(const void *)buf_a);
    gui_point_set((GuiPoint *)(void *)pair_buf, obj_a + 0x5e, vtbl_b + 8);
    vtbl_b = *(int *)(obj_b + 0xc);
    adj_b = *(short *)(vtbl_b + 0x10);
    scratch_pair[1] = pair_buf[1];
    scratch_pair[0] = pair_buf[0];
    (((vtbl_entry *)(vtbl_b))[2].fn)(adj_b + obj_b, scratch_pair);
    gui_point_delete((GuiPoint *)(void *)scratch_pair, 2);
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(*(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 1);
    break;
  case 1:
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].fn)(((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].adj + obj_b, 2);
    obj_a = gui_point_get_x((const GuiPoint *)(const void *)buf_a);
    vtbl_b = gui_point_get_y((const GuiPoint *)(const void *)buf_a);
    gui_point_set((GuiPoint *)(void *)pair_buf, obj_a + 0xbe, vtbl_b + 8);
    vtbl_b = *(int *)(obj_b + 0xc);
    adj_b = *(short *)(vtbl_b + 0x10);
    scratch_pair[1] = pair_buf[1];
    scratch_pair[0] = pair_buf[0];
    (((vtbl_entry *)(vtbl_b))[2].fn)(adj_b + obj_b, scratch_pair);
    gui_point_delete((GuiPoint *)(void *)scratch_pair, 2);
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(*(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 1);
    break;
  case 2:
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].fn)(((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].adj + obj_b, 2);
    obj_a = gui_point_get_x((const GuiPoint *)(const void *)buf_a);
    vtbl_b = gui_point_get_y((const GuiPoint *)(const void *)buf_a);
    gui_point_set((GuiPoint *)(void *)pair_buf, obj_a + 0xa6, vtbl_b + 8);
    vtbl_b = *(int *)(obj_b + 0xc);
    adj_b = *(short *)(vtbl_b + 0x10);
    scratch_pair[1] = pair_buf[1];
    scratch_pair[0] = pair_buf[0];
    (((vtbl_entry *)(vtbl_b))[2].fn)(adj_b + obj_b, scratch_pair);
    gui_point_delete((GuiPoint *)(void *)scratch_pair, 2);
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(*(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 1);
    break;
  case 3:
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].fn)(((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].adj + obj_b, 2);
    obj_a = gui_point_get_x((const GuiPoint *)(const void *)buf_a);
    vtbl_b = gui_point_get_y((const GuiPoint *)(const void *)buf_a);
    gui_point_set((GuiPoint *)(void *)pair_buf, obj_a + 0xd4, vtbl_b + 8);
    vtbl_b = *(int *)(obj_b + 0xc);
    adj_b = *(short *)(vtbl_b + 0x10);
    scratch_pair[1] = pair_buf[1];
    scratch_pair[0] = pair_buf[0];
    (((vtbl_entry *)(vtbl_b))[2].fn)(adj_b + obj_b, scratch_pair);
    gui_point_delete((GuiPoint *)(void *)scratch_pair, 2);
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(*(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 1);
    break;
  case 4:
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].fn)(((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].adj + obj_b, 2);
    obj_a = gui_point_get_x((const GuiPoint *)(const void *)buf_a);
    vtbl_b = gui_point_get_y((const GuiPoint *)(const void *)buf_a);
    gui_point_set((GuiPoint *)(void *)pair_buf, obj_a + 0x76, vtbl_b + 8);
    vtbl_b = *(int *)(obj_b + 0xc);
    adj_b = *(short *)(vtbl_b + 0x10);
    scratch_pair[1] = pair_buf[1];
    scratch_pair[0] = pair_buf[0];
    (((vtbl_entry *)(vtbl_b))[2].fn)(adj_b + obj_b, scratch_pair);
    gui_point_delete((GuiPoint *)(void *)scratch_pair, 2);
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(*(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 1);
    break;
  case 5:
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].fn)(((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].adj + obj_b, 2);
    obj_a = gui_point_get_x((const GuiPoint *)(const void *)buf_a);
    vtbl_b = gui_point_get_y((const GuiPoint *)(const void *)buf_a);
    gui_point_set((GuiPoint *)(void *)pair_buf, obj_a + 0x8e, vtbl_b + 8);
    vtbl_b = *(int *)(obj_b + 0xc);
    adj_b = *(short *)(vtbl_b + 0x10);
    scratch_pair[1] = pair_buf[1];
    scratch_pair[0] = pair_buf[0];
    (((vtbl_entry *)(vtbl_b))[2].fn)(adj_b + obj_b, scratch_pair);
    gui_point_delete((GuiPoint *)(void *)scratch_pair, 2);
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(*(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 1);
    break;
  default:
    break;
  }
  gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
  gui_point_delete((GuiPoint *)(void *)buf_a, 2);
  return;
}
