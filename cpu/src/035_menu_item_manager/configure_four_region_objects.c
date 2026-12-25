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
#include "gui_size.h"
#include "gui_point.h"
#include "gui_rect.h"
#include "lib911_fcmp.h"
#include "ui_screen_base.h"
#include "runtime_lib_ops.h"
#include "imaging_ctx_ops.h"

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
  byte flag_disabled;
  uint region_a_size;
  uint region_a_offset;
  uint region_b_size;
  uint region_b_offset;
  uint32_t *region_buf [9];
  uint32_t scratch_a [2];
  uint32_t scratch_c [2];

  region_buf[0] = src_region_b;
  handle_a = menu_item_register(register_id,0x3090013);
  handle_b = menu_item_register(register_id,0x3090014);
  handle_c = menu_item_register(register_id,0x3090015);
  (((vtbl_entry*)(*(int *)(handle_a + 0xc)))[1].fn)(*(short *)(*(int *)(handle_a + 0xc) + 8) + handle_a,0);
  (((vtbl_entry*)(*(int *)(handle_b + 0xc)))[1].fn)(*(short *)(*(int *)(handle_b + 0xc) + 8) + handle_b,0);
  (((vtbl_entry*)(*(int *)(handle_c + 0xc)))[1].fn)(*(short *)(*(int *)(handle_c + 0xc) + 8) + handle_c,0);
  pair_a = region_buf + 1;
  gui_size_new((GuiSize *)(void *)pair_a, 0, 0);
  pair_b = region_buf + 3;
  gui_size_new((GuiSize *)(void *)pair_b, 0, 0);
  pair_c = region_buf + 5;
  gui_point_new((GuiPoint *)(void *)pair_c, 0, 0);
  pair_d = region_buf + 7;
  gui_point_new((GuiPoint *)(void *)pair_d, 0, 0);
  flag_disabled = enable_flag == 0;
  if (!(bool)flag_disabled) {
    tmp_val = gui_size_get_width((const GuiSize *)(const void *)src_region_a);
    tmp_i = compute_log2_index(tmp_val);
    tmp_val = gui_size_get_height((const GuiSize *)(const void *)src_region_a);
    tmp_i2 = compute_log2_index(tmp_val);
    tmp_val2 = compare_version_fields(tmp_i,tmp_i2);
    if (lib911_fcmp(tmp_val2,0x3f800000) <= 0) {   /* stock: __cmpf vs 1.0f; bls */
      tmp_val = gui_size_get_height((const GuiSize *)(const void *)src_region_a);
      tmp_i = compute_log2_index(tmp_val);
      tmp_val2 = compute_float_division(tmp_i,0x3c088889);
      tmp_val = gui_size_get_width((const GuiSize *)(const void *)src_region_a);
      tmp_i = compute_log2_index(tmp_val);
      tmp_val = compare_version_fields(tmp_i,tmp_val2);
      tmp_i = count_leading_zeros(tmp_val);
      region_b_size = tmp_i + 1U & 0xfffffffe;
      region_a_offset = 0x78;
      region_a_size = 0x150;
    }
    else {
      tmp_val = gui_size_get_width((const GuiSize *)(const void *)src_region_a);
      tmp_i = compute_log2_index(tmp_val);
      tmp_val2 = compute_float_division(tmp_i,0x3c088889);
      region_b_size = 0x78;
      tmp_val = gui_size_get_height((const GuiSize *)(const void *)src_region_a);
      tmp_i = compute_log2_index(tmp_val);
      tmp_val = compare_version_fields(tmp_i,tmp_val2);
      tmp_i = count_leading_zeros(tmp_val);
      region_a_offset = tmp_i + 1U & 0xfffffffe;
      region_a_size = 0x1c8 - region_a_offset;
    }
    tmp_val = gui_point_get_x((const GuiPoint *)(const void *)(uintptr_t)(region_buf[0]));
    tmp_val = rt_negate_signed_integer(tmp_val);
    tmp_val = compare_version_fields(tmp_val,tmp_val2);
    tmp_i = count_leading_zeros(tmp_val);
    tmp_val = gui_point_get_y((const GuiPoint *)(const void *)(uintptr_t)(region_buf[0]));
    tmp_val = rt_negate_signed_integer(tmp_val);
    tmp_val = compare_version_fields(tmp_val,tmp_val2);
    tmp_i2 = count_leading_zeros(tmp_val);
    region_c_size = tmp_i + 0x21U & 0xfffffffe;
    region_c_offset = tmp_i2 + region_a_size + 1 & 0xfffffffe;
    tmp_val = gui_size_get_width((const GuiSize *)(const void *)src_region_c);
    tmp_i = compute_log2_index(tmp_val);
    tmp_val = compare_version_fields(tmp_i,tmp_val2);
    tmp_i = count_leading_zeros(tmp_val);
    tmp_val = gui_size_get_height((const GuiSize *)(const void *)src_region_c);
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
    gui_point_set_x((GuiPoint *)(void *)pair_c, 0x20);
    gui_point_set_y((GuiPoint *)(void *)pair_c, region_a_size);
    gui_size_set_width((GuiSize *)(void *)pair_a, region_b_size);
    gui_size_set_height((GuiSize *)(void *)pair_a, region_a_offset);
    gui_point_set_x((GuiPoint *)(void *)pair_d, region_c_size);
    gui_point_set_y((GuiPoint *)(void *)pair_d, region_c_offset);
    gui_size_set_width((GuiSize *)(void *)pair_b, region_b_offset);
    gui_size_set_height((GuiSize *)(void *)pair_b, tmp_val);
    imaging_ctx_call_helper_and_set_flag((int *)(handle_a),(uint16_t)(2));
    tmp_i2 = *(int *)(handle_a + 0xc);
    vtbl_adj = *(short *)(tmp_i2 + 0x10);
    scratch_a[1] = *(uint32_t *)(pair_c + 1);
    scratch_a[0] = *(uint32_t *)pair_c;
    (((vtbl_entry*)(tmp_i2))[2].fn)(vtbl_adj + handle_a,scratch_a);
    gui_point_delete((GuiPoint *)(void *)scratch_a, 2);
    scratch_c[1] = *(uint32_t *)(pair_a + 1);
    scratch_c[0] = *(uint32_t *)pair_a;
    gui_rect_set_size((GuiRect *)(void *)((handle_a)),(uint32_t *)(scratch_c));
    gui_size_delete((GuiSize *)(void *)scratch_c, 2);
    tmp_i2 = *(int *)(handle_b + 0xc);
    vtbl_adj = *(short *)(tmp_i2 + 0x10);
    scratch_a[1] = *(uint32_t *)(pair_c + 1);
    scratch_a[0] = *(uint32_t *)pair_c;
    (((vtbl_entry*)(tmp_i2))[2].fn)(vtbl_adj + handle_b,scratch_a);
    gui_point_delete((GuiPoint *)(void *)scratch_a, 2);
    scratch_c[1] = *(uint32_t *)(pair_a + 1);
    scratch_c[0] = *(uint32_t *)pair_a;
    gui_rect_set_size((GuiRect *)(void *)((handle_b)),(uint32_t *)(scratch_c));
    gui_size_delete((GuiSize *)(void *)scratch_c, 2);
    imaging_ctx_call_helper_and_set_flag((int *)(handle_c),(uint16_t)(4));
    tmp_i2 = *(int *)(handle_c + 0xc);
    vtbl_adj = *(short *)(tmp_i2 + 0x10);
    scratch_a[1] = *(uint32_t *)(pair_d + 1);
    scratch_a[0] = *(uint32_t *)pair_d;
    (((vtbl_entry*)(tmp_i2))[2].fn)(vtbl_adj + handle_c,scratch_a);
    gui_point_delete((GuiPoint *)(void *)scratch_a, 2);
    scratch_c[1] = *(uint32_t *)(pair_b + 1);
    scratch_c[0] = *(uint32_t *)pair_b;
    gui_rect_set_size((GuiRect *)(void *)((handle_c)),(uint32_t *)(scratch_c));
    gui_size_delete((GuiSize *)(void *)scratch_c, 2);
    (((vtbl_entry*)(*(int *)(handle_a + 0xc)))[1].fn)(*(short *)(*(int *)(handle_a + 0xc) + 8) + handle_a,1);
    (((vtbl_entry*)(*(int *)(handle_b + 0xc)))[1].fn)(*(short *)(*(int *)(handle_b + 0xc) + 8) + handle_b,1);
    (((vtbl_entry*)(*(int *)(handle_c + 0xc)))[1].fn)(*(short *)(*(int *)(handle_c + 0xc) + 8) + handle_c,1);
  }
  gui_point_delete((GuiPoint *)(void *)pair_d, 2);
  gui_point_delete((GuiPoint *)(void *)pair_c, 2);
  gui_size_delete((GuiSize *)(void *)pair_b, 2);
  gui_size_delete((GuiSize *)(void *)pair_a, 2);
  return;
}
