/* @k10d configure_four_region_objects @ 0x103830de
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Initializes four local region objects and, when enabled, computes and writes their
 *   offsets and sizes from two source parameters.
 * summary:
 *   The function retrieves three object handles via menu_item_register and invokes a
 *   virtual method on each. It initializes four local structures (apuStack_3c) using
 *   alloc_two_word_pair_1045c3dc and alloc_two_word_pair_1045bc2e. If param_2 is non-zero,
 *   it calculates region offsets and sizes from param_3 and param_5 using helper functions
 *   (compute_log2_index, compare_version_fields, etc.) and writes these values into the
 *   structures via store_word_to_pointer_1045bd48, write_field_at_offset_four_1045bd50,
 *   store_value_to_pointer_1045c510, and write_field_at_offset_four_1045c518. It then
 *   triggers virtual calls on the three handles and cleans up the local objects.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "lib911_fcmp.h"

void configure_four_region_objects(int register_id,int enable_flag,uint32_t *src_region_a,uint32_t *src_region_b,
                 uint32_t *src_region_c)

{
  short vtbl_adj;
  uint32_t **pair_a;
  uint32_t **pair_b;
  int handle_a;
  int handle_b;
  int handle_c;
  uint32_t **pair_c;
  uint32_t **pair_d;
  uint tmp_val;
  int tmp_i;
  int tmp_i2;
  uint32_t tmp_val2;
  uint region_c_offset;
  uint region_c_size;
  int loop_idx;
  uintptr_t sp;
  byte flag_zero;
  byte flag_disabled;
  uint region_a_size;
  uint region_a_offset;
  uint region_b_size;
  uint region_b_offset;
  uint32_t *region_buf [9];
  uint8_t scratch_a [4];
  uint32_t scratch_b;
  uint8_t scratch_c [8];

  region_buf[0] = src_region_b;
  handle_a = menu_item_register(register_id,0x3090013);
  handle_b = menu_item_register(register_id,0x3090014);
  handle_c = menu_item_register(register_id,0x3090015);
  (((vtbl_entry*)(*(int *)(handle_a + 0xc)))[1].fn)(*(short *)(*(int *)(handle_a + 0xc) + 8) + handle_a,0);
  (((vtbl_entry*)(*(int *)(handle_b + 0xc)))[1].fn)(*(short *)(*(int *)(handle_b + 0xc) + 8) + handle_b,0);
  (((vtbl_entry*)(*(int *)(handle_c + 0xc)))[1].fn)(*(short *)(*(int *)(handle_c + 0xc) + 8) + handle_c,0);
  pair_a = region_buf + 1;
  alloc_two_word_pair_1045c3dc(pair_a,0,0);
  pair_b = region_buf + 3;
  alloc_two_word_pair_1045c3dc(pair_b,0,0);
  pair_c = region_buf + 5;
  alloc_two_word_pair_1045bc2e(pair_c,0,0);
  pair_d = region_buf + 7;
  alloc_two_word_pair_1045bc2e(pair_d,0,0);
  flag_zero = 0;
  flag_disabled = enable_flag == 0;
  if (!(bool)flag_disabled) {
    tmp_val = return_first_word_1045c514(src_region_a);
    tmp_i = compute_log2_index(tmp_val);
    tmp_val = read_struct_field_at_offset_4(src_region_a);
    tmp_i2 = compute_log2_index(tmp_val);
    tmp_val2 = compare_version_fields(tmp_i,tmp_i2);
    if (lib911_fcmp(tmp_val2,0x3f800000) <= 0) {   /* stock: __cmpf vs 1.0f; bls */
      tmp_val = read_struct_field_at_offset_4(src_region_a);
      tmp_i = compute_log2_index(tmp_val);
      tmp_val2 = compute_float_division(tmp_i,0x3c088889);
      tmp_val = return_first_word_1045c514(src_region_a);
      tmp_i = compute_log2_index(tmp_val);
      tmp_val = compare_version_fields(tmp_i,tmp_val2);
      tmp_i = count_leading_zeros(tmp_val);
      region_b_size = tmp_i + 1U & 0xfffffffe;
      region_a_offset = 0x78;
      region_a_size = 0x150;
    }
    else {
      tmp_val = return_first_word_1045c514(src_region_a);
      tmp_i = compute_log2_index(tmp_val);
      tmp_val2 = compute_float_division(tmp_i,0x3c088889);
      region_b_size = 0x78;
      tmp_val = read_struct_field_at_offset_4(src_region_a);
      tmp_i = compute_log2_index(tmp_val);
      tmp_val = compare_version_fields(tmp_i,tmp_val2);
      tmp_i = count_leading_zeros(tmp_val);
      region_a_offset = tmp_i + 1U & 0xfffffffe;
      region_a_size = 0x1c8 - region_a_offset;
    }
    tmp_val = read_first_word_1045bd4c(region_buf[0]);
    tmp_val = negate_signed_integer(tmp_val);
    tmp_val = compare_version_fields(tmp_val,tmp_val2);
    tmp_i = count_leading_zeros(tmp_val);
    tmp_val = get_second_word_of_struct(region_buf[0]);
    tmp_val = negate_signed_integer(tmp_val);
    tmp_val = compare_version_fields(tmp_val,tmp_val2);
    tmp_i2 = count_leading_zeros(tmp_val);
    region_c_size = tmp_i + 0x21U & 0xfffffffe;
    region_c_offset = tmp_i2 + region_a_size + 1 & 0xfffffffe;
    tmp_val = return_first_word_1045c514(src_region_c);
    tmp_i = compute_log2_index(tmp_val);
    tmp_val = compare_version_fields(tmp_i,tmp_val2);
    tmp_i = count_leading_zeros(tmp_val);
    tmp_val = read_struct_field_at_offset_4(src_region_c);
    tmp_i2 = compute_log2_index(tmp_val);
    tmp_val = compare_version_fields(tmp_i2,tmp_val2);
    tmp_i2 = count_leading_zeros(tmp_val);
    region_b_offset = tmp_i + 1U & 0xfffffffe;
    tmp_val = tmp_i2 + 1U & 0xfffffffe;
    if ((region_b_size + 0x20 < region_c_size + region_b_offset) &&
       (region_c_size = ((region_b_size + 0x20) - (region_c_size + region_b_offset)) + region_c_size, region_c_size < 0x20)) {
      region_b_offset = region_b_size;
    }
    if ((region_a_size + region_a_offset < region_c_offset + tmp_val) &&
       (region_c_offset = ((region_a_size + region_a_offset) - (region_c_offset + tmp_val)) + region_c_offset, region_c_offset < region_a_size)) {
      tmp_val = region_a_offset;
    }
    store_word_to_pointer_1045bd48(pair_c,0x20);
    write_field_at_offset_four_1045bd50(pair_c,region_a_size);
    store_value_to_pointer_1045c510(pair_a,region_b_size);
    write_field_at_offset_four_1045c518(pair_a,region_a_offset);
    store_word_to_pointer_1045bd48(pair_d,region_c_size);
    write_field_at_offset_four_1045bd50(pair_d,region_c_offset);
    store_value_to_pointer_1045c510(pair_b,region_b_offset);
    write_field_at_offset_four_1045c518(pair_b,tmp_val);
    call_helper_and_set_flag_104cf6c8((int *)(handle_a),(uint16_t)(2));
    tmp_i2 = *(int *)(handle_a + 0xc);
    vtbl_adj = *(short *)(tmp_i2 + 0x10);
    loop_idx = 8;
    do {
      loop_idx = loop_idx + -4;
      *(uint32_t *)((int)region_buf + loop_idx + 0x20) =
           *(uint32_t *)((int)region_buf + loop_idx + 0x10);
    } while (loop_idx != 0);
    (((vtbl_entry*)(tmp_i2))[2].fn)(vtbl_adj + handle_a,scratch_a);
    free_heap_block_if_flagged_1045bc54(scratch_a,2);
    loop_idx = 8;
    do {
      tmp_i2 = loop_idx + -4;
      *(uint32_t *)((int)&scratch_b + loop_idx) = *(uint32_t *)((int)region_buf + loop_idx);
      loop_idx = tmp_i2;
    } while (tmp_i2 != 0);
    dispatch_two_word_event((uint32_t *)(handle_a),(uint32_t *)(scratch_c));
    free_heap_if_flagged_1045c402(scratch_c,2);
    tmp_i2 = *(int *)(handle_b + 0xc);
    vtbl_adj = *(short *)(tmp_i2 + 0x10);
    loop_idx = 8;
    do {
      loop_idx = loop_idx + -4;
      *(uint32_t *)((int)region_buf + loop_idx + 0x20) =
           *(uint32_t *)((int)region_buf + loop_idx + 0x10);
    } while (loop_idx != 0);
    (((vtbl_entry*)(tmp_i2))[2].fn)(vtbl_adj + handle_b,scratch_a);
    free_heap_block_if_flagged_1045bc54(scratch_a,2);
    loop_idx = 8;
    do {
      tmp_i2 = loop_idx + -4;
      *(uint32_t *)((int)&scratch_b + loop_idx) = *(uint32_t *)((int)region_buf + loop_idx);
      loop_idx = tmp_i2;
    } while (tmp_i2 != 0);
    dispatch_two_word_event((uint32_t *)(handle_b),(uint32_t *)(scratch_c));
    free_heap_if_flagged_1045c402(scratch_c,2);
    call_helper_and_set_flag_104cf6c8((int *)(handle_c),(uint16_t)(4));
    tmp_i2 = *(int *)(handle_c + 0xc);
    vtbl_adj = *(short *)(tmp_i2 + 0x10);
    loop_idx = 8;
    do {
      loop_idx = loop_idx + -4;
      *(uint32_t *)((int)region_buf + loop_idx + 0x20) =
           *(uint32_t *)((int)region_buf + loop_idx + 0x18);
    } while (loop_idx != 0);
    (((vtbl_entry*)(tmp_i2))[2].fn)(vtbl_adj + handle_c,scratch_a);
    free_heap_block_if_flagged_1045bc54(scratch_a,2);
    loop_idx = 8;
    do {
      tmp_i2 = loop_idx + -4;
      *(uint32_t *)((int)&scratch_b + loop_idx) = *(uint32_t *)((int)region_buf + loop_idx + 8);
      loop_idx = tmp_i2;
    } while (tmp_i2 != 0);
    dispatch_two_word_event((uint32_t *)(handle_c),(uint32_t *)(scratch_c));
    free_heap_if_flagged_1045c402(scratch_c,2);
    (((vtbl_entry*)(*(int *)(handle_a + 0xc)))[1].fn)(*(short *)(*(int *)(handle_a + 0xc) + 8) + handle_a,1);
    (((vtbl_entry*)(*(int *)(handle_b + 0xc)))[1].fn)(*(short *)(*(int *)(handle_b + 0xc) + 8) + handle_b,1);
    (((vtbl_entry*)(*(int *)(handle_c + 0xc)))[1].fn)(*(short *)(*(int *)(handle_c + 0xc) + 8) + handle_c,1);
  }
  free_heap_block_if_flagged_1045bc54(pair_d,2);
  free_heap_block_if_flagged_1045bc54(pair_c,2);
  free_heap_if_flagged_1045c402(pair_b,2);
  free_heap_if_flagged_1045c402(pair_a,2);
  return;
}
