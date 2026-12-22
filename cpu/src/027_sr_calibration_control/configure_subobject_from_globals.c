/* @k10d configure_subobject_from_globals @ 0x1036f49e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 027_sr_calibration_control (unit names are model-proposed)
 * purpose:
 *   Computes a flag from global state and a field in the input object, then sets a series
 *   of parameters on a sub-object at offset 0x30.
 * summary:
 *   The function determines a boolean flag based on global variables (DAT_800043a0,
 *   DAT_80015f14, _DAT_80015d1c) and a byte at offset 0xb9 in the input object. It then
 *   calls a sequence of setter functions (apply_mode_state_to_object_group through
 *   log_buffer_allocation_result) on a sub-object at offset 0x30, passing values derived
 *   from global memory locations and helper calls (read_struct_field_at_index_104c2890). It
 *   concludes by calling update_object_state_and_data on the input object.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void configure_subobject_from_globals(cls_10557f3c *obj)

{
  bool flag_set;
  uint32_t flag_val;
  uint32_t second_field;
  int subobj_ptr;

  flag_set = false;
  if ((DAT_800043a0/*SDRAM*/ == '\0') || (DAT_80015f14/*SDRAM*/ == '\0')) {
LAB_1036f4e2:
    if (!flag_set) {
      flag_val = 1;
      goto LAB_1036f4ec;
    }
  }
  else {
    if (_DAT_80015d1c/*SDRAM*/ == 2) {
      flag_set = true;
      goto LAB_1036f4e2;
    }
    if (obj->field_0xb9 != '\0') goto LAB_1036f4e2;
  }
  flag_val = 0;
LAB_1036f4ec:
  apply_mode_state_to_object_group((int)obj + 0x30, flag_val);
  subobj_ptr = (int)obj + 0x30;
  flag_val = init_sram_block_and_store_param(obj);
  register_and_select_menu_items_1038deb2(subobj_ptr, flag_val);
  store_two_values_and_copy(subobj_ptr, _DAT_80015d3c/*SDRAM*/, _DAT_80015d3e/*SDRAM*/);
  if (DAT_800043a0/*SDRAM*/ == '\0') {
    flag_val = 5;
  }
  else {
    flag_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0);
  }
  register_and_select_menu_item_1038e066(subobj_ptr, flag_val);
  invoke_virtual_slot_two_1038e170(subobj_ptr, uRam80015d60);
  dispatch_virtual_call_on_object_1038e19e(subobj_ptr, sRam80015f0c != 0);
  flag_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0xb);
  second_field = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0xc);
  format_and_log_error_code(subobj_ptr, (uint)flag_val, (uint ***)second_field);
  flag_val = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0xd);
  second_field = read_struct_field_at_index_104c2890((void *)0x80015d38/*SDRAM*/, 0xe);
  log_buffer_allocation_result(subobj_ptr, (uint)flag_val, (void *)second_field);
  update_object_state_and_data((int)obj);
  return;
}
