/* @k10d init_and_register_object_pair @ 0x1036b824
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 019_menu_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void init_and_register_object_pair(void)

{
  uint32_t stk_frame[9];   /* frame slots Ghidra left untyped (stack0xffffffdc..) */
  uint32_t *pair_buf;
  uint32_t first_word;
  uint32_t field_at_4;
  uint32_t *sram_block_ptr;
  int loop_offset;
  int loop_offset_next;
  uint8_t obj_slot[4];
  uint32_t pair_buf_storage[5];

  pair_buf = pair_buf_storage + 1;
  alloc_and_zero_two_words_1045c3bc(pair_buf);
  sram_block_ptr = (uint32_t *)get_or_init_sram_block_1052b6fc();
  init_object_with_two_ids_1052b824(obj_slot, sram_block_ptr);
  loop_offset = 8;
  do {
    loop_offset_next = loop_offset + -4;
    *(uint32_t *)((int)pair_buf_storage + loop_offset) =
        *(uint32_t *)(((uint8_t *)stk_frame + 0x0) + loop_offset);
    loop_offset = loop_offset_next;
  } while (loop_offset_next != 0);
  free_heap_if_flagged_1045c402(obj_slot, 2);
  first_word = return_first_word_1045c514(pair_buf);
  field_at_4 = read_struct_field_at_offset_4(pair_buf);
  write_two_words_to_memory((void *)0x80018058/*SDRAM*/, first_word, field_at_4);
  free_heap_if_flagged_1045c402(pair_buf, 2);
  return;
}
