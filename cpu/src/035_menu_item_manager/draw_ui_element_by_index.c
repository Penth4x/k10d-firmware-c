/* @k10d draw_ui_element_by_index @ 0x1037edb4
 * name: model (proposed by the local model from the decompile, confidence 0.50)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Draws a UI element at a given index by invoking virtual methods on two objects
 *   retrieved from a lookup.
 * summary:
 *   The function retrieves two object pointers via menu_item_register and calls virtual
 *   methods on them to prepare and draw a UI element. It branches on param_2 (0-16) to
 *   adjust drawing parameters and offsets before calling store_two_words_to_memory and a
 *   virtual method at offset 0x14 to perform the actual rendering. Finally, it releases the
 *   temporary objects using free_heap_block_if_flagged_1045bc54.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void draw_ui_element_by_index(int item_base, int item_index)

{
  short vtbl_adj;
  uint32_t *pair_buf;
  int obj_a;
  int obj_b;
  int word_lo;
  int word_hi;
  uint32_t pair_word0[2];
  uint32_t src_words[4];
  uint32_t dst_pair[2];

  obj_a = menu_item_register(item_base,0x3060027);
  obj_b = menu_item_register(item_base,0x3060028);
  (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[1].fn)(*(short *)(*(int *)(obj_a + 0xc) + 8) + obj_a, 0);
  (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(*(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 0);
  (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[3].fn)
            (pair_word0, ((vtbl_entry *)(*(int *)(obj_a + 0xc)))[3].adj + obj_a);
  pair_buf = src_words + 1;
  gui_point_new((GuiPoint *)(void *)pair_buf, 0, 0);
  switch (item_index) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].fn)(((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].adj + obj_b, 6);
    word_lo = gui_point_get_x((const GuiPoint *)(const void *)pair_word0);
    word_hi = gui_point_get_y((const GuiPoint *)(const void *)pair_word0);
    gui_point_set((GuiPoint *)(void *)pair_buf, word_lo + ((8 - item_index) * -8 + 0x9eU & 0xffff), word_hi + 0x14);
    word_hi = *(int *)(obj_b + 0xc);
    vtbl_adj = *(short *)(word_hi + 0x10);
    dst_pair[1] = pair_buf[1];
    dst_pair[0] = pair_buf[0];
    (((vtbl_entry *)(word_hi))[2].fn)(vtbl_adj + obj_b, dst_pair);
    gui_point_delete((GuiPoint *)(void *)dst_pair, 2);
    (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[1].fn)(*(short *)(*(int *)(obj_a + 0xc) + 8) + obj_a, 1);
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(*(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 1);
    break;
  case 8:
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].fn)(((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].adj + obj_b, 2);
    word_lo = gui_point_get_x((const GuiPoint *)(const void *)pair_word0);
    word_hi = gui_point_get_y((const GuiPoint *)(const void *)pair_word0);
    gui_point_set((GuiPoint *)(void *)pair_buf, word_lo + 0x9c, word_hi + 0x14);
    word_hi = *(int *)(obj_b + 0xc);
    vtbl_adj = *(short *)(word_hi + 0x10);
    dst_pair[1] = pair_buf[1];
    dst_pair[0] = pair_buf[0];
    (((vtbl_entry *)(word_hi))[2].fn)(vtbl_adj + obj_b, dst_pair);
    gui_point_delete((GuiPoint *)(void *)dst_pair, 2);
    (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[1].fn)(*(short *)(*(int *)(obj_a + 0xc) + 8) + obj_a, 1);
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(*(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 1);
    break;
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
  case 0x10:
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].fn)(((vtbl_entry *)(*(int *)(obj_b + 0xc)))[29].adj + obj_b, 6);
    word_lo = gui_point_get_x((const GuiPoint *)(const void *)pair_word0);
    word_hi = gui_point_get_y((const GuiPoint *)(const void *)pair_word0);
    gui_point_set((GuiPoint *)(void *)pair_buf, word_lo + ((item_index + -8) * 8 + 0x9aU & 0xffff), word_hi + 0x14);
    word_hi = *(int *)(obj_b + 0xc);
    vtbl_adj = *(short *)(word_hi + 0x10);
    dst_pair[1] = pair_buf[1];
    dst_pair[0] = pair_buf[0];
    (((vtbl_entry *)(word_hi))[2].fn)(vtbl_adj + obj_b, dst_pair);
    gui_point_delete((GuiPoint *)(void *)dst_pair, 2);
    (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[1].fn)(*(short *)(*(int *)(obj_a + 0xc) + 8) + obj_a, 1);
    (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[1].fn)(*(short *)(*(int *)(obj_b + 0xc) + 8) + obj_b, 1);
    break;
  default:
    break;
  }
  gui_point_delete((GuiPoint *)(void *)pair_buf, 2);
  gui_point_delete((GuiPoint *)(void *)pair_word0, 2);
  return;
}
