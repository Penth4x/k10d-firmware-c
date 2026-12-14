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
  uint32_t stk_frame[7];   /* frame slots Ghidra left untyped (stack0xffffffe4..) */
  short this_adj;
  int iVar2;
  int iVar3;
  int copy_count;
  /* stock frame: a two-word pair, then 8 scratch bytes the copy loop fills through the pair's second
   * word (+4, +8) -- one buffer, so the layout cannot depend on how fcc places separate locals */
  uint32_t frame_buf[4];

  alloc_two_word_pair_1045bc2e(frame_buf, 0, 0);

  switch (cmd_index) {
  case 0:
    iVar2 = read_first_word_1045bd4c(src_word_ptr);
    iVar2 = iVar2 + 0x22;
    iVar3 = get_second_word_of_struct(src_word_ptr);
    iVar3 = iVar3 + 0x16;
    break;
  case 1:
    iVar2 = read_first_word_1045bd4c(src_word_ptr);
    iVar2 = iVar2 + 0x36;
    iVar3 = get_second_word_of_struct(src_word_ptr);
    iVar3 = iVar3 + 0x16;
    break;
  case 2:
    iVar2 = read_first_word_1045bd4c(src_word_ptr);
    iVar2 = iVar2 + 0x4a;
    iVar3 = get_second_word_of_struct(src_word_ptr);
    iVar3 = iVar3 + 0x16;
    break;
  case 3:
    iVar2 = read_first_word_1045bd4c(src_word_ptr);
    iVar3 = get_second_word_of_struct(src_word_ptr);
    iVar3 = iVar3 + 0x2a;
    iVar2 = iVar2 + 0xe;
    break;
  case 4:
    iVar2 = read_first_word_1045bd4c(src_word_ptr);
    iVar2 = iVar2 + 0x22;
    iVar3 = get_second_word_of_struct(src_word_ptr);
    iVar3 = iVar3 + 0x2a;
    break;
  case 5:
    iVar2 = read_first_word_1045bd4c(src_word_ptr);
    iVar2 = iVar2 + 0x36;
    iVar3 = get_second_word_of_struct(src_word_ptr);
    iVar3 = iVar3 + 0x2a;
    break;
  case 6:
    iVar2 = read_first_word_1045bd4c(src_word_ptr);
    iVar2 = iVar2 + 0x4a;
    iVar3 = get_second_word_of_struct(src_word_ptr);
    iVar3 = iVar3 + 0x2a;
    break;
  case 7:
    iVar2 = read_first_word_1045bd4c(src_word_ptr);
    iVar2 = iVar2 + 0x5e;
    iVar3 = get_second_word_of_struct(src_word_ptr);
    iVar3 = iVar3 + 0x2a;
    break;
  case 8:
    iVar2 = read_first_word_1045bd4c(src_word_ptr);
    iVar2 = iVar2 + 0x22;
    iVar3 = get_second_word_of_struct(src_word_ptr);
    iVar3 = iVar3 + 0x3e;
    break;
  case 9:
    iVar2 = read_first_word_1045bd4c(src_word_ptr);
    iVar2 = iVar2 + 0x36;
    iVar3 = get_second_word_of_struct(src_word_ptr);
    iVar3 = iVar3 + 0x3e;
    break;
  case 10:
    iVar2 = read_first_word_1045bd4c(src_word_ptr);
    iVar2 = iVar2 + 0x4a;
    iVar3 = get_second_word_of_struct(src_word_ptr);
    iVar3 = iVar3 + 0x3e;
    break;
  default:
    (((vtbl_entry*)(*(int *)(obj_ptr + 0xc)))[1].fn)
              (*(short *)(*(int *)(obj_ptr + 0xc) + 8) + obj_ptr,0);
    goto LAB_1038bc60;
  }
  store_two_words_to_memory(frame_buf,iVar2,iVar3);
  (((vtbl_entry*)(*(int *)(obj_ptr + 0xc)))[29].fn)
            (((vtbl_entry*)(*(int *)(obj_ptr + 0xc)))[29].adj + obj_ptr,dst_base);
  iVar3 = *(int *)(obj_ptr + 0xc);
  this_adj = *(short *)(iVar3 + 0x10);
  iVar2 = 8;
  do {
    copy_count = iVar2 + -4;
    *(uint32_t *)((int)&frame_buf[1] + iVar2) = *(uint32_t *)((uint8_t *)frame_buf + iVar2 - 4);   /* stock: fp-16 pair -> fp-8 */
    iVar2 = copy_count;
  } while (copy_count != 0);
  (((vtbl_entry*)(iVar3))[2].fn)(this_adj + obj_ptr,(uint8_t *)&frame_buf[2]);
  free_heap_block_if_flagged_1045bc54((uint8_t *)&frame_buf[2],2);
LAB_1038bc60:
  free_heap_block_if_flagged_1045bc54(frame_buf,2);
  return;
}
