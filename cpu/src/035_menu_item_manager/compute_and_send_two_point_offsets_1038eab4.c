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

void compute_and_send_two_point_offsets_1038eab4(cls_1055a090 *menu_obj)

{
  short this_adj;
  short *vtbl_base;
  int reg_ret1;
  int reg_ret2;
  int tmp_b;
  uint32_t second_word;
  int copy_idx;
  int next_idx;
  uint32_t vtbl_slot_offset;
  uint8_t send_buf[8];
  uint32_t buf_a[2];
  uint32_t buf_b[2];
  uint8_t buf_c[8];
  uint8_t buf_d[4];
  uint32_t pair_buf[9];

  reg_ret1 = menu_item_register((int)menu_obj);
  reg_ret2 = menu_item_register((int)menu_obj);
  (((vtbl_entry *)(*(int *)(reg_ret1 + 0xc)))[5].fn)
    (buf_a, ((vtbl_entry *)(*(int *)(reg_ret1 + 0xc)))[5].adj + reg_ret1);
  (((vtbl_entry *)(*(int *)(reg_ret2 + 0xc)))[5].fn)
    (buf_b, ((vtbl_entry *)(*(int *)(reg_ret2 + 0xc)))[5].adj + reg_ret2);
  vtbl_slot_offset = 0x18;
  (((vtbl_entry *)(*(int *)(reg_ret1 + 0xc)))[3].fn)
    (buf_c, ((vtbl_entry *)(*(int *)(reg_ret1 + 0xc)))[3].adj + reg_ret1);
  vtbl_base = (short *)(*(int *)(reg_ret2 + 0xc) + vtbl_slot_offset);
  (**(code **)(vtbl_base + 2))(buf_d, *vtbl_base + reg_ret2);
  tmp_b = return_first_word_1045c514(buf_b);
  second_word = get_second_word_of_struct(buf_c);
  alloc_two_word_pair_1045bc2e(pair_buf + 1, (0x260 - tmp_b) - return_first_word_1045c514(buf_a), second_word);
  tmp_b = return_first_word_1045c514(buf_b);
  second_word = get_second_word_of_struct(buf_d);
  alloc_two_word_pair_1045bc2e(pair_buf + 3, 0x260 - tmp_b, second_word);
  tmp_b = *(int *)(reg_ret1 + 0xc);
  this_adj = *(short *)(tmp_b + 0x10);
  copy_idx = 8;
  do {
    next_idx = copy_idx - 4;
    *(uint32_t *)(send_buf + next_idx) = *(uint32_t *)((int)pair_buf + copy_idx);
    copy_idx = next_idx;
  } while (copy_idx != 0);
  (((vtbl_entry *)(tmp_b))[2].fn)(reg_ret1 + this_adj, send_buf);
  free_heap_block_if_flagged_1045bc54(send_buf, 2);
  tmp_b = *(int *)(reg_ret2 + 0xc);
  this_adj = *(short *)(tmp_b + 0x10);
  copy_idx = 8;
  do {
    next_idx = copy_idx - 4;
    *(uint32_t *)(send_buf + next_idx) = *(uint32_t *)((int)pair_buf + copy_idx + 8);
    copy_idx = next_idx;
  } while (copy_idx != 0);
  (((vtbl_entry *)(tmp_b))[2].fn)(this_adj + reg_ret2, send_buf);
  free_heap_block_if_flagged_1045bc54(send_buf, 2);
  free_heap_block_if_flagged_1045bc54(pair_buf + 3, 2);
  free_heap_block_if_flagged_1045bc54(pair_buf + 1, 2);
  free_heap_block_if_flagged_1045bc54(buf_d, 2);
  free_heap_block_if_flagged_1045bc54(buf_c, 2);
  free_heap_if_flagged_1045c402(buf_b, 2);
  free_heap_if_flagged_1045c402(buf_a, 2);
  return;
}
