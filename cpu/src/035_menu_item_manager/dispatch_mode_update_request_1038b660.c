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
  struct {   /* stock frame layout: SP-0x3c .. SP-0x34 (0x8 bytes) */
    uint32_t uStack_3c;  /* +0x00 */
    uint8_t local_38[4];  /* +0x04 */
  } _cfg_3c;
  struct {   /* stock frame layout: SP-0x34 .. SP-0x2c (0x8 bytes) */
    uint32_t uStack_34;  /* +0x00 */
    uint8_t local_30[4];  /* +0x04 */
  } _cfg_34;
  struct {   /* stock frame layout: SP-0x2c .. SP-0x24 (0x8 bytes) */
    uint32_t uStack_2c;  /* +0x00 */
    uint8_t local_28[4];  /* +0x04 */
  } _cfg_2c;
  struct {   /* stock frame layout: SP-0x24 .. SP-0x1c (0x8 bytes) */
    uint32_t uStack_24;  /* +0x00 */
    uint8_t local_20[4];  /* +0x04 */
  } _cfg_24;
  struct {   /* stock frame layout: SP-0x1c .. SP-0x14 (0x8 bytes) */
    uint32_t uStack_1c;  /* +0x00 */
    uint8_t local_18[4];  /* +0x04 */
  } _cfg_1c;
  struct {   /* stock frame layout: SP-0x14 .. SP-0x8 (0xc bytes) */
    uint32_t uStack_14;  /* +0x00 */
    uint8_t local_10[8];  /* +0x04 */
  } _cfg_14;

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
      *(uint32_t *)((int)&_cfg_3c.uStack_3c + next_offset) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = _cfg_3c.local_38;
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
      *(uint32_t *)((int)&_cfg_34.uStack_34 + next_offset) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = _cfg_34.local_30;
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
      *(uint32_t *)((int)&_cfg_2c.uStack_2c + next_offset) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = _cfg_2c.local_28;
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
      *(uint32_t *)((int)&_cfg_24.uStack_24 + next_offset) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = _cfg_24.local_20;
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
      *(uint32_t *)((int)&_cfg_1c.uStack_1c + next_offset) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = _cfg_1c.local_18;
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
      *(uint32_t *)((int)&_cfg_14.uStack_14 + next_offset) =
          *(uint32_t *)((int)auStack_4c + next_offset);
    } while (next_offset != 0);
    out_buf = _cfg_14.local_10;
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
