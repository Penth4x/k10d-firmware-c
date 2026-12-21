/* @k10d compute_and_send_two_point_offsets_1038eab4 @ 0x1038eab4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Extracts two object pointers, calls virtual methods to populate local buffers, computes
 *   offsets relative to 0x260, and sends the results via virtual calls.
 * summary:
 *   The function retrieves two pointers using menu_item_register. It invokes virtual
 *   methods on these objects to fill local stack buffers (auStack_48, auStack_40,
 *   auStack_38, auStack_30). It then processes these buffers with
 *   return_first_word_1045c514 and get_second_word_of_struct, passing the results to
 *   alloc_two_word_pair_1045bc2e to calculate values involving the constant 0x260. Finally,
 *   it copies the computed data into local_50 and sends it via virtual method calls (slot
 *   at offset 0x14) on the original objects, followed by cleanup calls to
 *   free_heap_block_if_flagged_1045bc54 and free_heap_if_flagged_1045c402.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void compute_and_send_two_point_offsets_1038eab4(cls_1055a090 *menu_obj)

{
  short this_adj;
  vtbl_entry *vtbl_base;
  int iVar3;
  int reg_ret2;
  int iVar5;
  int tmp_b;
  uint32_t uVar7;
  int iVar8;
  int vtbl_slot_offset;
  uint8_t send_buf [8];
  uint32_t buf_a [2];
  uint32_t buf_b [2];
  uint32_t auStack_38[2];
  uint32_t buf_d[2];
  uint32_t pair_buf [9];
  
  iVar3 = menu_item_register((int)menu_obj,0x3140005);
  reg_ret2 = menu_item_register((int)menu_obj,0x3140006);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].fn)
            (buf_a,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].adj + iVar3);
  (((vtbl_entry*)(*(int *)(reg_ret2 + 0xc)))[5].fn)
            (buf_b,((vtbl_entry*)(*(int *)(reg_ret2 + 0xc)))[5].adj + reg_ret2);
  vtbl_slot_offset = 0x18;
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].fn)
            (auStack_38,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].adj + iVar3);
  vtbl_base = (vtbl_entry *)(*(int *)(reg_ret2 + 0xc) + vtbl_slot_offset);
  (vtbl_base->fn)(buf_d,vtbl_base->adj + reg_ret2);
  iVar5 = gui_size_get_width((const GuiSize *)(const void *)buf_b);
  tmp_b = gui_size_get_width((const GuiSize *)(const void *)buf_a);
  uVar7 = gui_point_get_y((const GuiPoint *)(const void *)auStack_38);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(pair_buf + 1), (0x260 - iVar5) - tmp_b, uVar7);
  iVar5 = gui_size_get_width((const GuiSize *)(const void *)buf_b);
  uVar7 = gui_point_get_y((const GuiPoint *)(const void *)buf_d);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(pair_buf + 3), 0x260 - iVar5, uVar7);
  tmp_b = *(int *)(iVar3 + 0xc);
  this_adj = *(short *)(tmp_b + 0x10);
  iVar5 = 8;
  do {
    iVar8 = iVar5 + -4;
    *(uint32_t *)(send_buf + iVar5 + -4) = *(uint32_t *)((int)pair_buf + iVar5);
    iVar5 = iVar8;
  } while (iVar8 != 0);
  (((vtbl_entry*)(tmp_b))[2].fn)(iVar3 + this_adj,send_buf);
  gui_point_delete((GuiPoint *)(void *)send_buf, 2);
  tmp_b = *(int *)(reg_ret2 + 0xc);
  this_adj = *(short *)(tmp_b + 0x10);
  iVar5 = 8;
  do {
    iVar3 = iVar5 + -4;
    *(uint32_t *)(send_buf + iVar5 + -4) = *(uint32_t *)((int)pair_buf + iVar5 + 8);
    iVar5 = iVar3;
  } while (iVar3 != 0);
  (((vtbl_entry*)(tmp_b))[2].fn)(this_adj + reg_ret2,send_buf);
  gui_point_delete((GuiPoint *)(void *)send_buf, 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(pair_buf + 3), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(pair_buf + 1), 2);
  gui_point_delete((GuiPoint *)(void *)buf_d, 2);
  gui_point_delete((GuiPoint *)(void *)auStack_38, 2);
  gui_size_delete((GuiSize *)(void *)buf_b, 2);
  gui_size_delete((GuiSize *)(void *)buf_a, 2);
  return;
}
