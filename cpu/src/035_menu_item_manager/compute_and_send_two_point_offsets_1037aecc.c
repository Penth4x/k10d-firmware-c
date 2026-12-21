/* @k10d compute_and_send_two_point_offsets_1037aecc @ 0x1037aecc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Extracts two object pairs, computes relative offsets against a 0x260 baseline, and
 *   dispatches the results via virtual calls.
 * summary:
 *   The function retrieves two objects via menu_item_register and invokes virtual methods
 *   (slots at +0x2c and +0x1c) to populate local buffers. It processes these buffers using
 *   return_first_word_1045c514 and get_second_word_of_struct, passing the results to
 *   alloc_two_word_pair_1045bc2e with a constant 0x260 (608) as a reference value. Finally,
 *   it copies the computed data into a local array and sends it to both objects via virtual
 *   calls at offset +0x14, followed by cleanup calls to free_heap_block_if_flagged_1045bc54
 *   and free_heap_if_flagged_1045c402.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "gui_size.h"
#include "gui_point.h"
#include "ui_screen_base.h"

void compute_and_send_two_point_offsets_1037aecc(cls_10558990 *obj)

{
  short sVar1;
  vtbl_entry *vtbl_ptr;
  int iVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  uint32_t second_word;
  int copy_idx;
  int vtbl_off_0x18;
  uint8_t scratch [8];
  uint32_t buf_a [2];
  uint32_t buf_b [2];
  uint32_t buf_a2[2];
  uint32_t buf_b2[2];
  uint32_t pair_buf [9];
  
  iVar3 = menu_item_register((int)obj,0x3030005);
  iVar4 = menu_item_register((int)obj,0x3030006);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].fn)
            (buf_a,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].adj + iVar3);
  (((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].fn)
            (buf_b,((vtbl_entry*)(*(int *)(iVar4 + 0xc)))[5].adj + iVar4);
  vtbl_off_0x18 = 0x18;
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].fn)
            (buf_a2,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].adj + iVar3);
  vtbl_ptr = (vtbl_entry *)(*(int *)(iVar4 + 0xc) + vtbl_off_0x18);
  (vtbl_ptr->fn)(buf_b2,vtbl_ptr->adj + iVar4);
  iVar5 = gui_size_get_width((const GuiSize *)(const void *)buf_b);
  iVar6 = gui_size_get_width((const GuiSize *)(const void *)buf_a);
  second_word = gui_point_get_y((const GuiPoint *)(const void *)buf_a2);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(pair_buf + 1), (0x260 - iVar5) - iVar6, second_word);
  iVar5 = gui_size_get_width((const GuiSize *)(const void *)buf_b);
  second_word = gui_point_get_y((const GuiPoint *)(const void *)buf_b2);
  gui_point_new((GuiPoint *)(void *)(uintptr_t)(pair_buf + 3), 0x260 - iVar5, second_word);
  iVar6 = *(int *)(iVar3 + 0xc);
  sVar1 = *(short *)(iVar6 + 0x10);
  iVar5 = 8;
  do {
    copy_idx = iVar5 + -4;
    *(uint32_t *)(scratch + iVar5 + -4) = *(uint32_t *)((int)pair_buf + iVar5);
    iVar5 = copy_idx;
  } while (copy_idx != 0);
  (((vtbl_entry*)(iVar6))[2].fn)(iVar3 + sVar1,scratch);
  gui_point_delete((GuiPoint *)(void *)scratch, 2);
  iVar6 = *(int *)(iVar4 + 0xc);
  sVar1 = *(short *)(iVar6 + 0x10);
  iVar5 = 8;
  do {
    iVar3 = iVar5 + -4;
    *(uint32_t *)(scratch + iVar5 + -4) = *(uint32_t *)((int)pair_buf + iVar5 + 8);
    iVar5 = iVar3;
  } while (iVar3 != 0);
  (((vtbl_entry*)(iVar6))[2].fn)(sVar1 + iVar4,scratch);
  gui_point_delete((GuiPoint *)(void *)scratch, 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(pair_buf + 3), 2);
  gui_point_delete((GuiPoint *)(void *)(uintptr_t)(pair_buf + 1), 2);
  gui_point_delete((GuiPoint *)(void *)buf_b2, 2);
  gui_point_delete((GuiPoint *)(void *)buf_a2, 2);
  gui_size_delete((GuiSize *)(void *)buf_b, 2);
  gui_size_delete((GuiSize *)(void *)buf_a, 2);
  return;
}
