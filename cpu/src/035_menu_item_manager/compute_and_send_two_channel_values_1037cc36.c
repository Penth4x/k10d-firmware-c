/* @k10d compute_and_send_two_channel_values_1037cc36 @ 0x1037cc36
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Extracts two values from objects, computes derived metrics, and sends 8-byte payloads
 *   to both.
 * summary:
 *   The function retrieves two object pointers via menu_item_register. It invokes virtual
 *   methods on these objects to populate local buffers, then uses
 *   return_first_word_1045c514 and get_second_word_of_struct to calculate values stored in
 *   auStack_2c. It constructs two 8-byte messages from these calculated values and sends
 *   them via virtual calls (slot 2) on the original objects. Finally, it releases the local
 *   resources using free_heap_block_if_flagged_1045bc54 and free_heap_if_flagged_1045c402.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void compute_and_send_two_channel_values_1037cc36(cls_10558c04 *menu_ctx)

{
  short this_adj;
  short *vtbl_slot3;
  int reg_r9_obj;
  int reg_r11_obj;
  int pair_a;
  int pair_b;
  uint32_t second_word;
  int copy_idx;
  int copy_idx2;
  uint32_t uVar7;
  uintptr_t sp;
  int iStack_54;
  uint8_t local_50 [8];
  uint32_t auStack_48 [2];
  uint32_t auStack_40 [2];
  uint8_t auStack_38 [8];
  uint8_t auStack_30 [4];
  uint32_t auStack_2c [9];

  reg_r9_obj  = menu_item_register((int)menu_ctx);
  reg_r11_obj = menu_item_register((int)menu_ctx);

  /* vtable slot 5 on r9 object: fill auStack_48 buffer */
  (((vtbl_entry *)(*(int *)(reg_r9_obj + 0xc)))[5].fn)
    (auStack_48, ((vtbl_entry *)(*(int *)(reg_r9_obj + 0xc)))[5].adj + reg_r9_obj);

  /* vtable slot 5 on r11 object: fill auStack_40 buffer */
  (((vtbl_entry *)(*(int *)(reg_r11_obj + 0xc)))[5].fn)
    (auStack_40, ((vtbl_entry *)(*(int *)(reg_r11_obj + 0xc)))[5].adj + reg_r11_obj);

  iStack_54 = 0x18;

  /* vtable slot 3 on r9 object: fill auStack_38 buffer */
  (((vtbl_entry *)(*(int *)(reg_r9_obj + 0xc)))[3].fn)
    (auStack_38, ((vtbl_entry *)(*(int *)(reg_r9_obj + 0xc)))[3].adj + reg_r9_obj);

  /* vtable slot 3 on r11 object (via +0x18 offset): fill auStack_30 buffer */
  vtbl_slot3 = (short *)(*(int *)(reg_r11_obj + 0xc) + iStack_54);
  (**(code **)(vtbl_slot3 + 2))(auStack_30, *vtbl_slot3 + reg_r11_obj);

  pair_a = return_first_word_1045c514(auStack_40);
  pair_b = return_first_word_1045c514(auStack_48);
  second_word = get_second_word_of_struct(auStack_38);
  alloc_two_word_pair_1045bc2e(auStack_2c + 1, (0x260 - pair_a) - pair_b, second_word);

  pair_a = return_first_word_1045c514(auStack_40);
  second_word = get_second_word_of_struct(auStack_30);
  alloc_two_word_pair_1045bc2e(auStack_2c + 3, 0x260 - pair_a, second_word);

  /* Copy first 8 bytes of auStack_2c into local_50, dispatch via vtable slot 2 on r9 */
  reg_r9_obj = *(int *)(reg_r9_obj + 0xc);
  this_adj = *(short *)(reg_r9_obj + 0x10);
  copy_idx = 8;
  do {
    copy_idx2 = copy_idx - 4;
    *(uint32_t *)(local_50 + copy_idx2) = *(uint32_t *)((int)auStack_2c + copy_idx);
    copy_idx = copy_idx2;
  } while (copy_idx2 != 0);
  (((vtbl_entry *)(reg_r9_obj))[2].fn)(reg_r9_obj - this_adj, local_50);
  free_heap_block_if_flagged_1045bc54(local_50, 2);

  /* Copy second 8 bytes of auStack_2c into local_50, dispatch via vtable slot 2 on r11 */
  reg_r11_obj = *(int *)(reg_r11_obj + 0xc);
  this_adj = *(short *)(reg_r11_obj + 0x10);
  copy_idx = 8;
  do {
    copy_idx2 = copy_idx - 4;
    *(uint32_t *)(local_50 + copy_idx2) = *(uint32_t *)((int)auStack_2c + copy_idx + 8);
    copy_idx = copy_idx2;
  } while (copy_idx2 != 0);
  (((vtbl_entry *)(reg_r11_obj))[2].fn)(reg_r11_obj - this_adj, local_50);
  free_heap_block_if_flagged_1045bc54(local_50, 2);

  free_heap_block_if_flagged_1045bc54(auStack_2c + 3, 2);
  free_heap_block_if_flagged_1045bc54(auStack_2c + 1, 2);
  free_heap_block_if_flagged_1045bc54(auStack_30, 2);
  free_heap_block_if_flagged_1045bc54(auStack_38, 2);
  free_heap_if_flagged_1045c402(auStack_40, 2);
  free_heap_if_flagged_1045c402(auStack_48, 2);
  return;
}
