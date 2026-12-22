/* @k10d poll_and_confirm_state_change @ 0x103672a2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 008_mode_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "sensor_pipe_cmd_ops.h"

int poll_and_confirm_state_change(cls_105b9458 *mode_obj)

{
  ushort saved_field_4;
  ushort saved_field_6;
  bool confirmed;
  bool sram_initialized;
  uint sram_result;
  uint event_param;
  int field_check;
  uint cur_field_4;
  uint cur_field_6;
  void *current_entry;
  bool update_result;
  uint32_t return_offset;
  uint32_t entry_ptr;

  entry_ptr = *(uint32_t *)((int)mode_obj + 0x68);
  saved_field_4 = *(ushort *)(entry_ptr + 4);
  saved_field_6 = *(ushort *)(entry_ptr + 6);
  confirmed = false;
  return_offset = 0;
  sram_initialized = false;
  do {
    if ((*(char *)((int)mode_obj + 0x14) != '\0') ||
        (field_check = read_field_at_offset_eight_1036ba06(mode_obj, 3), field_check != 1))
      break;
    sram_initialized = true;
    sram_result = init_sram_block_and_store_param(mode_obj);
    if ((sram_result & 1) == 0) {
      if ((sram_result & 2) == 0) {
        event_param = 0xffffffff;
      }
      else {
        event_param = 1;
      }
    }
    else {
      event_param = 0;
    }
    dispatch_event_and_return_offset(&mode_obj->base_10557c88, (char *)((int)mode_obj + 0x68), event_param);
    current_entry = *(void **)((int)mode_obj + 0x68);
    if (current_entry == 0)
      break;
    cur_field_4 = *(ushort *)((int)current_entry + 4);
    cur_field_6 = *(ushort *)((int)current_entry + 6);
    if (((cur_field_4 == saved_field_4) && (cur_field_6 == saved_field_6)) && (!confirmed))
      goto LAB_1036738c;
    field_check = read_struct_field_at_index_104c2890(current_entry, 0x28);
    if ((field_check == 1) &&
        (field_check = read_struct_field_at_index_104c2890(*(void **)((int)mode_obj + 0x68), 0x29),
         field_check == 1)) {
      confirmed = true;
      reset_object_fields_and_call_base((cls_105b9458 *)((int)mode_obj + 0x6c));
      update_result = dispatch_mode_state_update_10367558(mode_obj);
      return_offset = (uint)update_result;
      if (return_offset != 0) {
        confirmed = false;
        break;
      }
    }
  } while ((cur_field_4 != saved_field_4) || (cur_field_6 != saved_field_6));
  if (confirmed) {
    reset_object_fields_and_call_base((cls_105b9458 *)((int)mode_obj + 0x6c));
  }
LAB_1036738c:
  if ((return_offset == 0) && (sram_initialized)) {
    dispatch_three_params_and_return_offset(mode_obj, saved_field_4, saved_field_6);
  }
  return return_offset;
}
