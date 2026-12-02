/* @k10d dispatch_mode_update_request_1038b660 @ 0x1038b660
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_mode_update_request_1038b660(uint32_t mode_obj_base, int menu_item, uint32_t *word_pair_src, uint32_t mode_index)

{
  short this_adj;
  int first_word;
  int second_word;
  int vtbl_base;
  int next_offset;
  uint8_t *out_buf;
  uint32_t *pair_buf;
  uint32_t auStack_4c[3];
  uint8_t local_40[4];
  uint32_t uStack_3c;
  uint8_t local_38[4];
  uint32_t uStack_34;
  uint8_t local_30[4];
  uint32_t uStack_2c;
  uint8_t local_28[4];
  uint32_t uStack_24;
  uint8_t local_20[4];
  uint32_t uStack_1c;
  uint8_t local_18[4];
  uint32_t uStack_14;
  uint8_t local_10[8];

  pair_buf = auStack_4c + 1;
  auStack_4c[0] = mode_index;
  alloc_two_word_pair_1045bc2e(pair_buf, 0, 0);
  switch (auStack_4c[0]) {
  case 0:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 6);
    first_word = read_first_word_1045bd4c(word_pair_src);
    second_word = get_second_word_of_struct(word_pair_src);
    store_two_words_to_memory(pair_buf, first_word + 0x36, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    next_offset = 8;
    do {
      next_offset -= 4;
      *(uint32_t *)((int)auStack_4c + next_offset + 8) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = local_40;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  case 1:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 6);
    first_word = read_first_word_1045bd4c(word_pair_src);
    second_word = get_second_word_of_struct(word_pair_src);
    store_two_words_to_memory(pair_buf, first_word + 0x42, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    next_offset = 8;
    do {
      next_offset -= 4;
      *(uint32_t *)((int)&uStack_3c + next_offset) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = local_38;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  case 2:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 6);
    first_word = read_first_word_1045bd4c(word_pair_src);
    second_word = get_second_word_of_struct(word_pair_src);
    store_two_words_to_memory(pair_buf, first_word + 0x4e, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    next_offset = 8;
    do {
      next_offset -= 4;
      *(uint32_t *)((int)&uStack_34 + next_offset) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = local_30;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  case 3:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 2);
    first_word = read_first_word_1045bd4c(word_pair_src);
    second_word = get_second_word_of_struct(word_pair_src);
    store_two_words_to_memory(pair_buf, first_word + 0x5a, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    next_offset = 8;
    do {
      next_offset -= 4;
      *(uint32_t *)((int)&uStack_2c + next_offset) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = local_28;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  case 4:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 6);
    first_word = read_first_word_1045bd4c(word_pair_src);
    second_word = get_second_word_of_struct(word_pair_src);
    store_two_words_to_memory(pair_buf, first_word + 0x66, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    next_offset = 8;
    do {
      next_offset -= 4;
      *(uint32_t *)((int)&uStack_24 + next_offset) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = local_20;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  case 5:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 6);
    first_word = read_first_word_1045bd4c(word_pair_src);
    second_word = get_second_word_of_struct(word_pair_src);
    store_two_words_to_memory(pair_buf, first_word + 0x72, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    next_offset = 8;
    do {
      next_offset -= 4;
      *(uint32_t *)((int)&uStack_1c + next_offset) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = local_18;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  case 6:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].fn(
        ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[29].adj + menu_item, 6);
    first_word = read_first_word_1045bd4c(word_pair_src);
    second_word = get_second_word_of_struct(word_pair_src);
    store_two_words_to_memory(pair_buf, first_word + 0x7e, second_word + 0x18);
    vtbl_base = *(int *)(menu_item + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    next_offset = 8;
    do {
      next_offset -= 4;
      *(uint32_t *)((int)&uStack_14 + next_offset) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = local_10;
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + menu_item, out_buf);
    break;
  default:
    ((vtbl_entry *)(*(int *)(menu_item + 0xc)))[1].fn(
        *(short *)(*(int *)(menu_item + 0xc) + 8) + menu_item, 0);
    goto LAB_1038ba0c;
  }
  free_heap_block_if_flagged_1045bc54(out_buf, 2);
LAB_1038ba0c:
  free_heap_block_if_flagged_1045bc54(pair_buf, 2);
  return;
}
