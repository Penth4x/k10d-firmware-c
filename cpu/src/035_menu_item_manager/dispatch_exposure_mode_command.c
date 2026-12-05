/* @k10d dispatch_exposure_mode_command @ 0x1038a9de
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Sends a mode-specific command to a companion chip via a virtual interface based on
 *   exposure parameters.
 * summary:
 *   Retrieves four object pointers from param_1 using menu_item_register. Calls virtual
 *   slot 2 on the first object, then calls virtual slot 1 on all four objects with argument
 *   0. Depending on param_4 and param_2 (which maps to values 0-10 or special codes), it
 *   calls virtual slot 1 with argument 1 on specific objects and invokes
 *   compute_indexed_pair_offsets with a mapped index. Finally, calls
 *   free_heap_block_if_flagged_1045bc54 to clean up the stack buffer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void dispatch_exposure_mode_command(int obj_base, int mode_code, int sub_mode, int cmd_flag)

{
  int item_a;
  int item_b;
  int item_c;
  int item_d;
  uint32_t mapped_index;
  uint32_t *scratch_word;
  uint8_t scratch_buf[4];
  uint32_t pair_buf[4];

  scratch_word = (uint32_t *)scratch_buf;

  item_a = menu_item_register(obj_base,0x310003c);
  item_b = menu_item_register(obj_base,0x310003d);
  item_c = menu_item_register(obj_base,0x310003e);
  item_d = menu_item_register(obj_base,0x310003f);

  /* Virtual slot 3 (offset 0x18) on item_a: pass pair_buf as 1st arg, this-adjusted ptr as 2nd */
  ((vtbl_entry *)(*(int *)(item_a + 0xc)))[3].fn(
      pair_buf,
      ((vtbl_entry *)(*(int *)(item_a + 0xc)))[3].adj + item_a);

  /* Virtual slot 1 (offset 0x08) on each item: this-adjusted ptr, arg 0 */
  ((vtbl_entry *)(*(int *)(item_a + 0xc)))[1].fn(
      *(short *)(*(int *)(item_a + 0xc) + 8) + item_a, 0);
  ((vtbl_entry *)(*(int *)(item_b + 0xc)))[1].fn(
      *(short *)(*(int *)(item_b + 0xc) + 8) + item_b, 0);
  ((vtbl_entry *)(*(int *)(item_c + 0xc)))[1].fn(
      *(short *)(*(int *)(item_c + 0xc) + 8) + item_c, 0);
  ((vtbl_entry *)(*(int *)(item_d + 0xc)))[1].fn(
      *(short *)(*(int *)(item_d + 0xc) + 8) + item_d, 0);

  if (cmd_flag == 1) {
    if ((sub_mode == 3) || (sub_mode == 2) || (sub_mode == 1)) {
      ((vtbl_entry *)(*(int *)(item_a + 0xc)))[1].fn(
          *(short *)(*(int *)(item_a + 0xc) + 8) + item_a, 1);
      ((vtbl_entry *)(*(int *)(item_c + 0xc)))[1].fn(
          *(short *)(*(int *)(item_c + 0xc) + 8) + item_c, 1);
      *scratch_word = 7;
      compute_indexed_pair_offsets(obj_base, item_d, pair_buf, 5, *scratch_word);
      ((vtbl_entry *)(*(int *)(item_d + 0xc)))[1].fn(
          *(short *)(*(int *)(item_d + 0xc) + 8) + item_d, 1);
    }
    else if (mode_code == 0xfffe) {
      ((vtbl_entry *)(*(int *)(item_a + 0xc)))[1].fn(
          *(short *)(*(int *)(item_a + 0xc) + 8) + item_a, 1);
      ((vtbl_entry *)(*(int *)(item_c + 0xc)))[1].fn(
          *(short *)(*(int *)(item_c + 0xc) + 8) + item_c, 1);
      *scratch_word = 7;
      compute_indexed_pair_offsets(obj_base, item_d, pair_buf, 5, *scratch_word);
      ((vtbl_entry *)(*(int *)(item_d + 0xc)))[1].fn(
          *(short *)(*(int *)(item_d + 0xc) + 8) + item_d, 1);
    }
    else if (mode_code == 0xffff) {
      ((vtbl_entry *)(*(int *)(item_a + 0xc)))[1].fn(
          *(short *)(*(int *)(item_a + 0xc) + 8) + item_a, 1);
      ((vtbl_entry *)(*(int *)(item_b + 0xc)))[1].fn(
          *(short *)(*(int *)(item_b + 0xc) + 8) + item_b, 1);
    }
    else if ((0 < mode_code) && (mode_code < 0xc)) {
      /* Map mode_code 1..11 to index 0..10 (default 5 for code 6) */
      mapped_index = 5;
      if (mode_code == 1) {
        mapped_index = 0;
      }
      else if (mode_code == 2) {
        mapped_index = 1;
      }
      else if (mode_code == 3) {
        mapped_index = 2;
      }
      else if (mode_code == 4) {
        mapped_index = 3;
      }
      else if (mode_code == 5) {
        mapped_index = 4;
      }
      else if (mode_code == 6) {
        mapped_index = 5;
      }
      else if (mode_code == 7) {
        mapped_index = 6;
      }
      else if (mode_code == 8) {
        mapped_index = 7;
      }
      else if (mode_code == 9) {
        mapped_index = 8;
      }
      else if (mode_code == 10) {
        mapped_index = 9;
      }
      else if (mode_code == 0xb) {
        mapped_index = 10;
      }
      ((vtbl_entry *)(*(int *)(item_a + 0xc)))[1].fn(
          *(short *)(*(int *)(item_a + 0xc) + 8) + item_a, 1);
      ((vtbl_entry *)(*(int *)(item_c + 0xc)))[1].fn(
          *(short *)(*(int *)(item_c + 0xc) + 8) + item_c, 1);
      *scratch_word = 4;
      compute_indexed_pair_offsets(obj_base, item_d, pair_buf, mapped_index, *scratch_word);
      ((vtbl_entry *)(*(int *)(item_d + 0xc)))[1].fn(
          *(short *)(*(int *)(item_d + 0xc) + 8) + item_d, 1);
    }
  }

  free_heap_block_if_flagged_1045bc54(pair_buf, 2);
  return;
}
