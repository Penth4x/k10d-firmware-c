/* @k10d compute_and_store_pair_deltas @ 0x1037b3ac
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Extracts two 8-byte blocks from objects, computes their relative offsets, and writes
 *   the results back.
 * summary:
 *   The function calls menu_item_register twice to obtain two object pointers. It uses
 *   virtual calls to extract 8-byte data blocks into local stack variables. It calls
 *   return_first_word_1045c514 and get_second_word_of_struct to process these blocks, and
 *   alloc_two_word_pair_1045bc2e to calculate differences (e.g., 0x260 - value). Finally,
 *   it writes the computed 8-byte results back to the objects via virtual calls and cleans
 *   up the local buffers using free_heap_block_if_flagged_1045bc54 and
 *   free_heap_if_flagged_1045c402. The specific camera subsystem is not identifiable from
 *   the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void compute_and_store_pair_deltas(cls_10558a60 *menu_ctx)

{
  short this_adj;
  vtbl_entry *vtbl_offset_ptr;
  int iVar3;
  int obj_b;
  int iVar5;
  int iVar6;
  uint32_t second_word;
  int copy_idx;
  int vtbl_slot_offset;
  uint8_t out_buf [8];
  uint32_t block_a [2];
  uint32_t block_b [2];
  uint32_t delta_a[2];
  uint32_t delta_b[2];
  uint32_t pair_result [9];
  
  iVar3 = menu_item_register((int)menu_ctx,0x3040005);
  obj_b = menu_item_register((int)menu_ctx,0x3040006);
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].fn)
            (block_a,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[5].adj + iVar3);
  (((vtbl_entry*)(*(int *)(obj_b + 0xc)))[5].fn)
            (block_b,((vtbl_entry*)(*(int *)(obj_b + 0xc)))[5].adj + obj_b);
  vtbl_slot_offset = 0x18;
  (((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].fn)
            (delta_a,((vtbl_entry*)(*(int *)(iVar3 + 0xc)))[3].adj + iVar3);
  vtbl_offset_ptr = (vtbl_entry *)(*(int *)(obj_b + 0xc) + vtbl_slot_offset);
  (vtbl_offset_ptr->fn)(delta_b,vtbl_offset_ptr->adj + obj_b);
  iVar5 = return_first_word_1045c514(block_b);
  iVar6 = return_first_word_1045c514(block_a);
  second_word = get_second_word_of_struct(delta_a);
  alloc_two_word_pair_1045bc2e(pair_result + 1,(0x260 - iVar5) - iVar6,second_word);
  iVar5 = return_first_word_1045c514(block_b);
  second_word = get_second_word_of_struct(delta_b);
  alloc_two_word_pair_1045bc2e(pair_result + 3,0x260 - iVar5,second_word);
  iVar6 = *(int *)(iVar3 + 0xc);
  this_adj = *(short *)(iVar6 + 0x10);
  iVar5 = 8;
  do {
    copy_idx = iVar5 + -4;
    *(uint32_t *)(out_buf + iVar5 + -4) = *(uint32_t *)((int)pair_result + iVar5);
    iVar5 = copy_idx;
  } while (copy_idx != 0);
  (((vtbl_entry*)(iVar6))[2].fn)(iVar3 + this_adj,out_buf);
  free_heap_block_if_flagged_1045bc54(out_buf,2);
  iVar6 = *(int *)(obj_b + 0xc);
  this_adj = *(short *)(iVar6 + 0x10);
  iVar5 = 8;
  do {
    iVar3 = iVar5 + -4;
    *(uint32_t *)(out_buf + iVar5 + -4) = *(uint32_t *)((int)pair_result + iVar5 + 8);
    iVar5 = iVar3;
  } while (iVar3 != 0);
  (((vtbl_entry*)(iVar6))[2].fn)(this_adj + obj_b,out_buf);
  free_heap_block_if_flagged_1045bc54(out_buf,2);
  free_heap_block_if_flagged_1045bc54(pair_result + 3,2);
  free_heap_block_if_flagged_1045bc54(pair_result + 1,2);
  free_heap_block_if_flagged_1045bc54(delta_b,2);
  free_heap_block_if_flagged_1045bc54(delta_a,2);
  free_heap_if_flagged_1045c402(block_b,2);
  free_heap_if_flagged_1045c402(block_a,2);
  return;
}
