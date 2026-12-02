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

void compute_and_send_two_value_pairs_1037f606(cls_10558da4 *menu_mgr)

{
  short this_adj;
  short *vtbl_b;
  int copy_idx;
  int copy_idx2;
  int obj_a;
  int obj_b;
  int tmp_val;
  int tmp_val2;
  uint32_t second_word;
  uint8_t copy_buf[8];
  uint32_t buf_a[2];
  uint32_t buf_b[2];
  uint8_t buf_a2[8];
  uint8_t buf_b2[4];
  uint32_t pair_buf[9];
  int offset_0x18;

  obj_a = menu_item_register((int)menu_mgr);
  obj_b = menu_item_register((int)menu_mgr);

  /* Virtual call slot 5 on obj_a: fill buf_a */
  (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[5].fn)(
      buf_a, ((vtbl_entry *)(*(int *)(obj_a + 0xc)))[5].adj + obj_a);

  /* Virtual call slot 5 on obj_b: fill buf_b */
  (((vtbl_entry *)(*(int *)(obj_b + 0xc)))[5].fn)(
      buf_b, ((vtbl_entry *)(*(int *)(obj_b + 0xc)))[5].adj + obj_b);

  offset_0x18 = 0x18;

  /* Virtual call slot 3 on obj_a: fill buf_a2 */
  (((vtbl_entry *)(*(int *)(obj_a + 0xc)))[3].fn)(
      buf_a2, ((vtbl_entry *)(*(int *)(obj_a + 0xc)))[3].adj + obj_a);

  /* Virtual call slot 3 on obj_b (via offset 0x18): fill buf_b2 */
  vtbl_b = (short *)(*(int *)(obj_b + 0xc) + offset_0x18);
  (**(code **)(vtbl_b + 2))(buf_b2, *vtbl_b + obj_b);

  tmp_val = return_first_word_1045c514(buf_b);
  tmp_val2 = return_first_word_1045c514(buf_a);
  second_word = get_second_word_of_struct(buf_a2);
  alloc_two_word_pair_1045bc2e(&pair_buf[1], (0x260 - tmp_val) - tmp_val2, second_word);

  tmp_val = return_first_word_1045c514(buf_b);
  second_word = get_second_word_of_struct(buf_b2);
  alloc_two_word_pair_1045bc2e(&pair_buf[3], 0x260 - tmp_val, second_word);

  /* Copy first 4 words of pair_buf into copy_buf, then virtual call slot 2 on obj_a */
  {
    int vtbl_a = *(int *)(obj_a + 0xc);
    this_adj = *(short *)(vtbl_a + 0x10);
    copy_idx = 8;
    do {
      copy_idx2 = copy_idx - 4;
      *(uint32_t *)(copy_buf + copy_idx2) = pair_buf[copy_idx2];
      copy_idx = copy_idx2;
    } while (copy_idx2 != 0);
    (((vtbl_entry *)(vtbl_a))[2].fn)(obj_a + this_adj, copy_buf);
  }
  free_heap_block_if_flagged_1045bc54(copy_buf, 2);

  /* Copy next 4 words of pair_buf into copy_buf, then virtual call slot 2 on obj_b */
  {
    int vtbl_b2 = *(int *)(obj_b + 0xc);
    this_adj = *(short *)(vtbl_b2 + 0x10);
    copy_idx = 8;
    do {
      copy_idx2 = copy_idx - 4;
      *(uint32_t *)(copy_buf + copy_idx2) = pair_buf[copy_idx2 + 2];
      copy_idx = copy_idx2;
    } while (copy_idx2 != 0);
    (((vtbl_entry *)(vtbl_b2))[2].fn)(obj_b + this_adj, copy_buf);
  }
  free_heap_block_if_flagged_1045bc54(copy_buf, 2);

  free_heap_block_if_flagged_1045bc54(&pair_buf[3], 2);
  free_heap_block_if_flagged_1045bc54(&pair_buf[1], 2);
  free_heap_block_if_flagged_1045bc54(buf_b2, 2);
  free_heap_block_if_flagged_1045bc54(buf_a2, 2);
  free_heap_if_flagged_1045c402(buf_b, 2);
  free_heap_if_flagged_1045c402(buf_a, 2);
}
