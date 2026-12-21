/* @k10d compute_and_send_two_value_pairs_1037f606 @ 0x1037f606
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Extracts two values from each of two objects, computes derived metrics, and sends the
 *   results via virtual calls.
 * summary:
 *   The function retrieves two object pointers from param_1 using menu_item_register. It
 *   invokes virtual methods on both objects to populate local buffers, then processes these
 *   buffers with return_first_word_1045c514 and get_second_word_of_struct to calculate
 *   values. These values are passed to alloc_two_word_pair_1045bc2e, and the final results
 *   are copied into arrays and sent via virtual calls (slot 1) on the original objects. The
 *   function concludes by releasing the local resources using
 *   free_heap_block_if_flagged_1045bc54 and free_heap_if_flagged_1045c402.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void compute_and_send_two_value_pairs_1037f606(cls_10558da4 *menu_mgr)

{
  short this_adj;
  vtbl_entry *vtbl_b;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint32_t second_word;
  int copy_idx2;
  int offset_0x18;
  /* stock frame offsets 0x50..0x8: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    uint8_t auStack_50[8];
    uint8_t pad_0_[28];
    uint32_t auStack_2c[9];
  } frame_;
  uint32_t buf_a [2];
  uint32_t buf_b [2];
  uint32_t buf_a2[2];
  uint32_t buf_b2[2];
  iVar3 = menu_item_register((int)menu_mgr,0x307001b);
  iVar4 = menu_item_register((int)menu_mgr,0x307001c);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].fn)
            (buf_a,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].adj + iVar3);
  (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].fn)
            (buf_b,((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].adj + iVar4);
  offset_0x18 = 0x18;
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].fn)
            (buf_a2,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].adj + iVar3);
  vtbl_b = (vtbl_entry *)(*(int *)(iVar4 + 0xc) + offset_0x18);
  (vtbl_b->fn)(buf_b2,vtbl_b->adj + iVar4);
  iVar5 = gui_size_get_width((const GuiSize *)(const void *)buf_b);
  iVar6 = gui_size_get_width((const GuiSize *)(const void *)buf_a);
  second_word = gui_point_get_y((const GuiPoint *)(const void *)buf_a2);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_2c + 1), (0x260 - iVar5) - iVar6, second_word);
  iVar5 = gui_size_get_width((const GuiSize *)(const void *)buf_b);
  second_word = gui_point_get_y((const GuiPoint *)(const void *)buf_b2);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_2c + 3), 0x260 - iVar5, second_word);
  iVar6 = *(int *)(iVar3 + 0xc);
  this_adj = *(short *)(iVar6 + 0x10);
  iVar5 = 8;
  do {
    copy_idx2 = iVar5 + -4;
    *(uint32_t *)(frame_.auStack_50 + iVar5 + -4) = *(uint32_t *)((int)frame_.auStack_2c + iVar5);
    iVar5 = copy_idx2;
  } while (copy_idx2 != 0);
  (((vtbl_entry*)(iVar6))[2].fn)(iVar3 + this_adj,frame_.auStack_50);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_50, 2);
  iVar6 = *(int *)(iVar4 + 0xc);
  this_adj = *(short *)(iVar6 + 0x10);
  iVar5 = 8;
  do {
    iVar3 = iVar5 + -4;
    *(uint32_t *)(frame_.auStack_50 + iVar5 + -4) = *(uint32_t *)((int)frame_.auStack_2c + iVar5 + 8);
    iVar5 = iVar3;
  } while (iVar3 != 0);
  (((vtbl_entry*)(iVar6))[2].fn)(this_adj + iVar4,frame_.auStack_50);
  gui_point_delete((GuiPoint *)(void *)frame_.auStack_50, 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_2c + 3), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(frame_.auStack_2c + 1), 2);
  gui_point_delete((GuiPoint *)(void *)buf_b2, 2);
  gui_point_delete((GuiPoint *)(void *)buf_a2, 2);
  gui_size_delete((GuiSize *)(void *)buf_b, 2);
  gui_size_delete((GuiSize *)(void *)buf_a, 2);
  return;
}
