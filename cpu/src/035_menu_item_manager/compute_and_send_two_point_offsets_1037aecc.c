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

void compute_and_send_two_point_offsets_1037aecc(cls_10558990 *obj)

{
  short vtbl_adj;
  short *vtbl_ptr;
  int sub_obj_a;
  int sub_obj_b;
  int word_a;
  int word_b;
  uint32_t second_word;
  int copy_idx;
  uint32_t pair_buf[9];
  uint32_t buf_a[2];
  uint32_t buf_b[2];
  uint8_t buf_a2[8];
  uint8_t buf_b2[4];
  uint8_t scratch[8];
  int vtbl_off_0x18;

  sub_obj_a = menu_item_register((int)obj);
  sub_obj_b = menu_item_register((int)obj);

  /* Virtual call: entry[5] on sub_obj_a, fills buf_a */
  (((vtbl_entry *)(*(int *)(sub_obj_a + 0xc)))[5].fn)
    (buf_a, ((vtbl_entry *)(*(int *)(sub_obj_a + 0xc)))[5].adj + sub_obj_a);

  /* Virtual call: entry[5] on sub_obj_b, fills buf_b */
  (((vtbl_entry *)(*(int *)(sub_obj_b + 0xc)))[5].fn)
    (buf_b, ((vtbl_entry *)(*(int *)(sub_obj_b + 0xc)))[5].adj + sub_obj_b);

  vtbl_off_0x18 = 0x18;

  /* Virtual call: entry[3] on sub_obj_a, fills buf_a2 */
  (((vtbl_entry *)(*(int *)(sub_obj_a + 0xc)))[3].fn)
    (buf_a2, ((vtbl_entry *)(*(int *)(sub_obj_a + 0xc)))[3].adj + sub_obj_a);

  /* Virtual call: entry[3] on sub_obj_b, fills buf_b2 */
  vtbl_ptr = (short *)(*(int *)(sub_obj_b + 0xc) + vtbl_off_0x18);
  (**(code **)(vtbl_ptr + 2))(buf_b2, *vtbl_ptr + sub_obj_b);

  word_a = return_first_word_1045c514(buf_b);
  word_b = return_first_word_1045c514(buf_a);
  second_word = get_second_word_of_struct(buf_a2);
  alloc_two_word_pair_1045bc2e(pair_buf + 1, (0x260 - word_a) - word_b, second_word);

  word_a = return_first_word_1045c514(buf_b);
  second_word = get_second_word_of_struct(buf_b2);
  alloc_two_word_pair_1045bc2e(pair_buf + 3, 0x260 - word_a, second_word);

  /* Copy pair_buf[0..1] into scratch, dispatch via entry[2] on sub_obj_a */
  sub_obj_a = *(int *)(sub_obj_a + 0xc);
  vtbl_adj = *(short *)(sub_obj_a + 0x10);
  copy_idx = 8;
  do {
    copy_idx -= 4;
    *(uint32_t *)(scratch + copy_idx) = *(uint32_t *)((int)pair_buf + copy_idx);
  } while (copy_idx != 0);
  (((vtbl_entry *)(sub_obj_a))[2].fn)(sub_obj_a + vtbl_adj, scratch);
  free_heap_block_if_flagged_1045bc54(scratch, 2);

  /* Copy pair_buf[2..3] into scratch, dispatch via entry[2] on sub_obj_b */
  sub_obj_b = *(int *)(sub_obj_b + 0xc);
  vtbl_adj = *(short *)(sub_obj_b + 0x10);
  copy_idx = 8;
  do {
    copy_idx -= 4;
    *(uint32_t *)(scratch + copy_idx) = *(uint32_t *)((int)pair_buf + copy_idx + 8);
  } while (copy_idx != 0);
  (((vtbl_entry *)(sub_obj_b))[2].fn)(sub_obj_b + vtbl_adj, scratch);
  free_heap_block_if_flagged_1045bc54(scratch, 2);

  /* Cleanup: free all allocated buffers */
  free_heap_block_if_flagged_1045bc54(pair_buf + 3, 2);
  free_heap_block_if_flagged_1045bc54(pair_buf + 1, 2);
  free_heap_block_if_flagged_1045bc54(buf_b2, 2);
  free_heap_block_if_flagged_1045bc54(buf_a2, 2);
  free_heap_if_flagged_1045c402(buf_b, 2);
  free_heap_if_flagged_1045c402(buf_a, 2);
}
