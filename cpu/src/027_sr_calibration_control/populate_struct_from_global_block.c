/* @k10d populate_struct_from_global_block @ 0x1036f82c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 027_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Copies numerous fields from a global data block at 0x80015d38 into a structure at
 *   param_1+0x80 via a series of setter calls.
 * summary:
 *   The function calls update_object_state_and_data on param_1, then uses
 *   read_struct_field_at_index_104c2890 to read many individual fields (indices 1-0x2c)
 *   from the global block at 0x80015d38. It passes these values to a series of setter
 *   functions (register_and_select_menu_items_1038929e through format_menu_item_string)
 *   that write to the structure located at param_1+0x80. It also reads a status word from
 *   param_1 via init_sram_block_and_store_param to conditionally call
 *   dispatch_event_and_return_offset. The pattern of reading many fields from a source and
 *   writing them to a destination struct suggests a configuration or state synchronization
 *   operation.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "calendar_date.h"
#include "config_mgr_ops.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void populate_struct_from_global_block(cls_10557f3c *obj)

{
  uint32_t field_val;
  uint32_t field_val2;
  uint32_t field_val3;
  uint status_word;
  int obj_base;
  int obj_base2;
  uint8_t *scratch_byte;
  uint8_t scratch_buf[4];
  uint16_t config_block[8];
  void *global_block_ptr;

  scratch_byte = scratch_buf;
  update_object_state_and_data((int)obj);
  obj_base = (int)obj + 0x80;
  if (DAT_800043a0/*SDRAM*/ == '\0') {
    field_val = 5;
  }
  else {
    field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0);
  }
  register_and_select_menu_items_1038929e(obj_base, field_val);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x14);
  field_val2 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x15);
  register_and_select_menu_items_1038936a(obj_base, field_val, field_val2);
  register_two_menu_items_103896ba(obj_base, _DAT_80015d3c/*SDRAM*/, _DAT_80015d3e/*SDRAM*/);
  invoke_virtual_method_on_object_10389746(obj_base, uRam80015d60);
  invoke_virtual_method_on_object_10389718(obj_base, sRam80015f0c != 0);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x1b);
  register_and_select_menu_items_10389b7a(obj_base, field_val);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0xb);
  field_val2 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0xc);
  format_and_render_menu_item_10389774(obj_base, (uint)field_val, (uint ***)field_val2);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x1f);
  field_val2 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x20);
  format_and_register_menu_item_103898da(obj_base, (uint)field_val, (void *)field_val2, (void *)__frv_reg_unset(7));
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0xd);
  field_val2 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0xe);
  format_and_log_buffer_state(obj_base, (uint)field_val, (void *)field_val2);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x12);
  register_and_select_menu_items_10389c46(obj_base, field_val);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x25);
  field_val2 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x24);
  register_and_set_menu_item_flag(obj_base, field_val, field_val2);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x17);
  field_val2 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x18);
  field_val3 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x19);
  register_and_select_menu_items_10389e9a(obj_base, field_val, field_val2, field_val3);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x21);
  field_val2 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x1a);
  register_and_configure_menu_item_1038a040(obj_base, field_val, field_val2);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x22);
  register_and_select_menu_items_1038a148(obj_base, field_val);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0xf);
  field_val2 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x10);
  field_val3 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x11);
  register_menu_item_with_status_1038a260(obj_base, field_val, field_val2, field_val3);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 7);
  field_val2 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 10);
  register_and_activate_menu_items_1038a3d0(obj_base, field_val, (void *)field_val2, (void *)__frv_reg_unset(7));
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 9);
  field_val2 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 8);
  format_two_menu_items(obj_base, (void *)field_val, (void *)field_val2, (void *)__frv_reg_unset(7));
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x25);
  field_val2 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x26);
  field_val3 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x27);
  register_menu_item_with_status_1038a88e(obj_base, field_val, field_val2, field_val3);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x1c);
  field_val2 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x1d);
  field_val3 = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x28);
  dispatch_exposure_mode_command(obj_base, field_val, field_val2, field_val3);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x13);
  format_and_register_menu_item_1038ac7e(obj_base, (void *)field_val, (uint32_t)__frv_reg_unset(6), (void *)__frv_reg_unset(7));
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 6);
  register_menu_item_with_label_1038ace0(obj_base, field_val, (void *)__frv_reg_unset(6), (void *)__frv_reg_unset(7));
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 1);
  register_and_select_menu_items_1038ad3c(obj_base, field_val);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 2);
  register_and_dispatch_menu_mode_1038b194(obj_base, field_val);
  field_val = init_sram_block_and_store_param(obj);
  dispatch_mode_state_change_1038adc6(obj_base, field_val);
  global_block_ptr = (void *)0x80015d38/*SDRAM*/;
  status_word = init_sram_block_and_store_param(obj);
  if ((status_word & 1) == 0) {
    if ((status_word & 2) != 0) {
      dispatch_event_and_return_offset(&obj->base_10557c88, &global_block_ptr, 1);
    }
  }
  else {
    dispatch_event_and_return_offset(&obj->base_10557c88, &global_block_ptr, 0);
  }
  obj_base2 = (int)obj + 0x80;
  field_val = cm_FUN_104c285c((int)(global_block_ptr), (int)(2));
  field_val2 = cm_FUN_104c286c((int)(global_block_ptr), (int)(2));
  field_val3 = init_sram_block_and_store_param(obj);
  register_and_select_menu_items_1038af1c(obj_base2, field_val, field_val2, field_val3);
  field_val = read_struct_field_at_index_104c2890(global_block_ptr, 5);
  register_and_select_menu_item_1038b0c8(obj_base2, field_val);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 4);
  register_and_dispatch_menu_mode_1038b278(obj_base2, field_val);
  obj_base = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0x2c);
  FUN_104c289e((int)(config_block), (int)(0x80015d38/*SDRAM*/));
  status_word = get_setting_0xa3_with_refresh((int *)0x800158d4/*SDRAM*/);
  field_val = get_setting_0xa4_with_refresh((int *)0x800158d4/*SDRAM*/);
  scratch_byte[3] = (char)field_val;
  format_menu_item_string(obj_base2, obj_base, config_block, status_word, scratch_byte[3]);
  calendar_date_delete(config_block, 2);
  field_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 3);
  dispatch_mode_change_request_1038b35c(obj_base2, field_val);
  return;
}
