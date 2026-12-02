/* @k10d allocate_and_register_object_array @ 0x1038bd04
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * unit: 035_menu_item_manager (unit names are model-proposed)
 * purpose:
 *   Allocates a series of child objects with specific dimensions and registers them into a
 *   parent container.
 * summary:
 *   The function initializes a base object via iterate_range_and_call_match, then allocates
 *   multiple child objects (IDs 0x3110000-0x311001d) using app_obj_factory. It configures
 *   their sizes using call_helper_and_set_flag_104b7726 and
 *   call_helper_and_set_flag_104b7744, and registers all allocated objects into the parent
 *   structure using iterate_and_remove_list_entry before finalizing with
 *   set_object_field_at_offset_0x10.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

void allocate_and_register_object_array(cls_10559b1c *mgr, uint32_t unused_param_2, void *alloc_width, void *alloc_height)

{
  short sub_offset;
  int field_a;
  int field_b;
  int copy_idx;
  void *base_obj;
  void *template_obj;
  void *item_02;
  void *item_03;
  void *item_04;
  void *item_05;
  void *item_06;
  void *item_07;
  void *item_08;
  void *item_09;
  void *item_0a;
  void *item_0b;
  void *item_0c;
  void *item_0d;
  void *item_0e;
  void *item_0f;
  void *item_10;
  void *item_11;
  void *item_12;
  void *item_13;
  void *item_14;
  void *item_15;
  void *item_16;
  void *item_17;
  void *item_18;
  void *item_19;
  void *item_1a;
  void *item_1b;
  void *item_1c;
  void *item_1d;
  void *reg_width;
  void *reg_height;
  uint32_t vtbl_out;
  uint32_t pair_buf[5];
  uint32_t copy_buf[2];

  iterate_range_and_call_match((char *)mgr->field_0x24, (uint *)0x10560260, alloc_width, alloc_height);

  base_obj = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110000, (void *)0, (void *)0);
  template_obj = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110001, (void *)0, (void *)0);

  /* vtable entry[5] call: 1st arg = template_obj - 24 (see FINDINGS), 2nd arg = template_obj + adj */
  ((vtbl_entry *)(*(int *)((int)template_obj + 0xc)))[5].fn(
      &vtbl_out,
      (int)((vtbl_entry *)(*(int *)((int)template_obj + 0xc)))[5].adj + (int)template_obj);

  field_a = return_first_word_1045c514(&vtbl_out);
  field_b = read_struct_field_at_offset_4(&vtbl_out);

  alloc_two_word_pair_1045bc2e(pair_buf + 1, (0x240U - field_a >> 1) + 0x20, (0x1b0U - field_b >> 1) + 0x18);

  /* copy 4 words from pair_buf[1..4] into copy_buf[0..3] */
  sub_offset = *(short *)((int)template_obj + 0x10);
  copy_idx = 8;
  do {
    copy_idx -= 4;
    *(uint32_t *)((int)copy_buf + copy_idx) = *(uint32_t *)((int)pair_buf + copy_idx + 4);
  } while (copy_idx != 0);

  /* vtable entry[2] call on template_obj */
  ((vtbl_entry *)(*(int *)((int)template_obj + 0xc)))[2].fn(
      (int)sub_offset + (int)template_obj, copy_buf);

  free_heap_block_if_flagged_1045bc54(copy_buf, 2);

  item_02 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110002, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_02, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_02, 0x90, 1);

  item_03 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110003, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_03, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_03, 0x90, 1);

  item_04 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110004, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_04, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_04, 0x90, 1);

  item_05 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110005, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_05, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_05, 0x90, 1);

  item_06 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110006, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_06, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_06, 0x90, 1);

  item_07 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110007, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_07, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_07, 0x90, 1);

  item_08 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110008, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_08, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_08, 0x90, 1);

  item_09 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110009, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_09, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_09, 0x90, 1);

  item_0a = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x311000a, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_0a, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_0a, 0x90, 1);

  item_0b = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x311000b, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_0b, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_0b, 0x90, 1);

  item_0c = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x311000c, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_0c, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_0c, 0x90, 1);

  item_0d = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x311000d, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_0d, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_0d, 0x90, 1);

  item_0e = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x311000e, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_0e, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_0e, 0x90, 1);

  item_0f = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x311000f, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_0f, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_0f, 0x90, 1);

  item_10 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110010, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_10, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_10, 0x90, 1);

  item_11 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110011, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_11, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_11, 0x90, 1);

  item_12 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110012, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_12, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_12, 0x90, 1);

  item_13 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110013, (void *)0x20, (void *)0x78);
  call_helper_and_set_flag_104b7726(item_13, 0x240, 1);
  call_helper_and_set_flag_104b7744(item_13, 0x90, 1);

  item_14 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110014, (void *)0x20, (void *)0x90);
  call_helper_and_set_flag_104b7726(item_14, 0x240, 1);

  item_15 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110015, (void *)0x20, (void *)0x90);
  call_helper_and_set_flag_104b7726(item_15, 0x240, 1);

  item_16 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110016, (void *)0x20, (void *)0x90);
  call_helper_and_set_flag_104b7726(item_16, 0x240, 1);

  item_17 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110017, (void *)0x20, (void *)0x90);
  call_helper_and_set_flag_104b7726(item_17, 0x240, 1);

  item_18 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110018, (void *)0, (void *)0);

  item_19 = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x3110019, (void *)0x1b8, (void *)0x198);
  item_1a = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x311001a, (void *)0x200, (void *)0x198);
  item_1b = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x311001b, (void *)0x20, (void *)0x198);
  item_1c = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x311001c, (void *)0x80, (void *)0x198);
  item_1d = (void *)app_obj_factory((int *)mgr->field_0x24, (void *)0x311001d, alloc_width, alloc_height);

  reg_width = (void *)0x50;
  reg_height = (void *)0xf0;

  iterate_and_remove_list_entry(base_obj, template_obj, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_02, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_03, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_04, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_05, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_06, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_07, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_08, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_09, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_0a, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_0b, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_0c, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_0d, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_0e, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_0f, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_10, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_11, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_12, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_13, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_14, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_15, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_16, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_17, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_18, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_19, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_1a, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_1b, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_1c, reg_width, reg_height);
  iterate_and_remove_list_entry(base_obj, item_1d, reg_width, reg_height);

  set_object_field_at_offset_0x10(mgr, base_obj);
  free_heap_block_if_flagged_1045bc54(pair_buf + 1, 2);
  free_heap_if_flagged_1045c402(&vtbl_out, 2);
}
