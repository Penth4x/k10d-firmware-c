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

void compute_and_store_pair_deltas(cls_10558a60 *menu_ctx)

{
  short this_adj;
  short *vtbl_offset_ptr;
  int obj_a;
  int obj_b;
  int first_word_a;
  int first_word_b;
  uint32_t second_word;
  int copy_idx;
  uint32_t vtbl_slot_offset;
  uint8_t out_buf[8];
  uint32_t block_a[2];
  uint32_t block_b[2];
  uint8_t delta_a[8];
  uint8_t delta_b[4];
  uint32_t pair_result[9];

  obj_a = menu_item_register((int)menu_ctx);
  obj_b = menu_item_register((int)menu_ctx);

  /* Virtual call entry[5] on obj_a: extract 8-byte block into block_a */
  ((vtbl_entry *)(*(int *)(obj_a + 0xc)))[5].fn(
      block_a,
      ((vtbl_entry *)(*(int *)(obj_a + 0xc)))[5].adj + obj_a);

  /* Virtual call entry[5] on obj_b: extract 8-byte block into block_b */
  ((vtbl_entry *)(*(int *)(obj_b + 0xc)))[5].fn(
      block_b,
      ((vtbl_entry *)(*(int *)(obj_b + 0xc)))[5].adj + obj_b);

  vtbl_slot_offset = 0x18; /* vtable offset for entry[3] (3 * 8 bytes) */

  /* Virtual call entry[3] on obj_a: extract delta into delta_a */
  ((vtbl_entry *)(*(int *)(obj_a + 0xc)))[3].fn(
      delta_a,
      ((vtbl_entry *)(*(int *)(obj_a + 0xc)))[3].adj + obj_a);

  /* Virtual call entry[3] on obj_b: extract delta into delta_b */
  vtbl_offset_ptr = (short *)(*(int *)(obj_b + 0xc) + vtbl_slot_offset);
  (**(code **)(vtbl_offset_ptr + 2))(delta_b, *vtbl_offset_ptr + obj_b);

  first_word_a = return_first_word_1045c514(block_b);
  first_word_b = return_first_word_1045c514(block_a);
  second_word = get_second_word_of_struct(delta_a);
  alloc_two_word_pair_1045bc2e(pair_result + 1, (0x260 - first_word_a) - first_word_b, second_word);

  first_word_a = return_first_word_1045c514(block_b);
  second_word = get_second_word_of_struct(delta_b);
  alloc_two_word_pair_1045bc2e(pair_result + 3, 0x260 - first_word_a, second_word);

  /* Write first 8 bytes of pair_result back via virtual call entry[2] on obj_a */
  {
    int vtbl_a = *(int *)(obj_a + 0xc);
    this_adj = *(short *)(vtbl_a + 0x10);
    copy_idx = 8;
    do {
      copy_idx -= 4;
      *(uint32_t *)(out_buf + copy_idx) = *(uint32_t *)((int)pair_result + copy_idx);
    } while (copy_idx != 0);
    ((vtbl_entry *)vtbl_a)[2].fn(obj_a + this_adj, out_buf);
  }
  free_heap_block_if_flagged_1045bc54(out_buf, 2);

  /* Write second 8 bytes of pair_result back via virtual call entry[2] on obj_b */
  {
    int vtbl_b = *(int *)(obj_b + 0xc);
    this_adj = *(short *)(vtbl_b + 0x10);
    copy_idx = 8;
    do {
      copy_idx -= 4;
      *(uint32_t *)(out_buf + copy_idx) = *(uint32_t *)((int)pair_result + copy_idx + 8);
    } while (copy_idx != 0);
    ((vtbl_entry *)vtbl_b)[2].fn(this_adj + obj_b, out_buf);
  }
  free_heap_block_if_flagged_1045bc54(out_buf, 2);

  free_heap_block_if_flagged_1045bc54(pair_result + 3, 2);
  free_heap_block_if_flagged_1045bc54(pair_result + 1, 2);
  free_heap_block_if_flagged_1045bc54(delta_b, 2);
  free_heap_block_if_flagged_1045bc54(delta_a, 2);
  free_heap_if_flagged_1045c402(block_b, 2);
  free_heap_if_flagged_1045c402(block_a, 2);
}
