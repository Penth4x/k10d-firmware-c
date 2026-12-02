/* @k10d compute_indexed_pair_offsets @ 0x1038ba1e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Computes two integer offsets from a base pointer using a 0-10 index and passes them to
 *   a virtual method.
 * summary:
 *   The function initializes a local structure via alloc_two_word_pair_1045bc2e. It uses a
 *   switch on param_4 (0-10) to calculate two integer offsets (iVar2, iVar3) by adding
 *   specific constants to the results of read_first_word_1045bd4c and
 *   get_second_word_of_struct called on param_3. These offsets are passed to
 *   store_two_words_to_memory. Subsequently, a virtual method (slot 0x14/8 = 2) is invoked
 *   on an object derived from param_2, passing a local buffer. Finally,
 *   free_heap_block_if_flagged_1045bc54 is called to clean up the local structures. The
 *   specific offset patterns suggest layout calculations, but the exact subsystem is not
 *   definitively identified from the provided callees.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void compute_indexed_pair_offsets(uint32_t unused_arg, int obj_ptr, uint32_t *src_word_ptr,
                                  uint32_t cmd_index, uint32_t dst_base)

{
  short this_adj;
  int offset_a;
  int offset_b;
  int copy_count;
  uint32_t pair_buf_lo;
  uint32_t pair_buf_hi;
  uint8_t scratch_buf[8];

  alloc_two_word_pair_1045bc2e(&pair_buf_lo, 0, 0);

  switch (cmd_index) {
  case 0:
    offset_a = read_first_word_1045bd4c(src_word_ptr) + 0x22;
    offset_b = get_second_word_of_struct(src_word_ptr) + 0x16;
    break;
  case 1:
    offset_a = read_first_word_1045bd4c(src_word_ptr) + 0x36;
    offset_b = get_second_word_of_struct(src_word_ptr) + 0x16;
    break;
  case 2:
    offset_a = read_first_word_1045bd4c(src_word_ptr) + 0x4a;
    offset_b = get_second_word_of_struct(src_word_ptr) + 0x16;
    break;
  case 3:
    offset_a = read_first_word_1045bd4c(src_word_ptr) + 0xe;
    offset_b = get_second_word_of_struct(src_word_ptr) + 0x2a;
    break;
  case 4:
    offset_a = read_first_word_1045bd4c(src_word_ptr) + 0x22;
    offset_b = get_second_word_of_struct(src_word_ptr) + 0x2a;
    break;
  case 5:
    offset_a = read_first_word_1045bd4c(src_word_ptr) + 0x36;
    offset_b = get_second_word_of_struct(src_word_ptr) + 0x2a;
    break;
  case 6:
    offset_a = read_first_word_1045bd4c(src_word_ptr) + 0x4a;
    offset_b = get_second_word_of_struct(src_word_ptr) + 0x2a;
    break;
  case 7:
    offset_a = read_first_word_1045bd4c(src_word_ptr) + 0x5e;
    offset_b = get_second_word_of_struct(src_word_ptr) + 0x2a;
    break;
  case 8:
    offset_a = read_first_word_1045bd4c(src_word_ptr) + 0x22;
    offset_b = get_second_word_of_struct(src_word_ptr) + 0x2a;
    break;
  case 9:
    offset_a = read_first_word_1045bd4c(src_word_ptr) + 0x36;
    offset_b = get_second_word_of_struct(src_word_ptr) + 0x2a;
    break;
  case 10:
    offset_a = read_first_word_1045bd4c(src_word_ptr) + 0x4a;
    offset_b = get_second_word_of_struct(src_word_ptr) + 0x2a;
    break;
  default:
    ((vtbl_entry *)(*(int *)(obj_ptr + 0xc)))[1].fn(
        *(short *)(*(int *)(obj_ptr + 0xc) + 8) + obj_ptr, 0);
    goto free_pair_buf;
  }

  store_two_words_to_memory(&pair_buf_lo, offset_a, offset_b);

  ((vtbl_entry *)(*(int *)(obj_ptr + 0xc)))[29].fn(
      ((vtbl_entry *)(*(int *)(obj_ptr + 0xc)))[29].adj + obj_ptr, dst_base);

  {
    int vtbl_base = *(int *)(obj_ptr + 0xc);
    this_adj = *(short *)(vtbl_base + 0x10);
    copy_count = 8;
    do {
      copy_count -= 4;
      *(uint32_t *)((int)&pair_buf_hi + copy_count) =
          *(uint32_t *)(&stack0xffffffe4 + copy_count);
    } while (copy_count != 0);
    ((vtbl_entry *)(vtbl_base))[2].fn(this_adj + obj_ptr, scratch_buf);
  }

  free_heap_block_if_flagged_1045bc54(scratch_buf, 2);

free_pair_buf:
  free_heap_block_if_flagged_1045bc54(&pair_buf_lo, 2);
}
