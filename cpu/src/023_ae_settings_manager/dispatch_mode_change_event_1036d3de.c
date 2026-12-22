/* @k10d dispatch_mode_change_event_1036d3de @ 0x1036d3de
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 023_ae_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"

/* WARNING: Instruction at (ram,0x1036d3f2) overlaps instruction at (ram,0x1036d3f0)
    */

uint32_t dispatch_mode_change_event_1036d3de(cls_10557d80 *obj, uint32_t event_id)

{
  short this_adj;
  bool cond_ok;
  char first_byte;
  int *target_ptr;
  uint8_t payload_byte;
  int dispatch_result;
  char second_byte;
  uint32_t proc_result;
  cls_10557d80 *sub_obj;

  switch (event_id) {
  case 0:
    sub_obj = (cls_10557d80 *)((int)obj + 0x1c);
    cond_ok = compare_bytes_at_offsets_1051e580((int)sub_obj);
    if (!cond_ok) {
      return 1;
    }
    first_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
    dispatch_result = dispatch_event_with_buffer_lock(obj, 7, sub_obj);
    if (dispatch_result != 1) {
      return 0;
    }
    second_byte = read_byte_at_offset_0x4c_1051e83a((int)sub_obj);
    if (second_byte == '\0') {
      second_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      if (first_byte == second_byte) {
        return 1;
      }
      target_ptr = (int *)obj->field_0x70;
      dispatch_result = *target_ptr;
      this_adj = *(short *)(dispatch_result + 0xc0);
      payload_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      ((vtbl_entry *)(dispatch_result))[24].fn((int)target_ptr + (int)this_adj, payload_byte);
LAB_1036d62c:
      release_object_field_0x70(obj);
      return 1;
    }
    break;
  case 1:
    sub_obj = (cls_10557d80 *)((int)obj + 0x1c);
    cond_ok = check_byte_range_condition_1051e592((int)sub_obj);
    if (!cond_ok) {
      return 1;
    }
    first_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
    dispatch_result = dispatch_event_with_buffer_lock(obj, 8, sub_obj);
    if (dispatch_result != 1) {
      return 0;
    }
    second_byte = read_byte_at_offset_0x4c_1051e83a((int)sub_obj);
    if (second_byte == '\0') {
      second_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      if (first_byte == second_byte) {
        return 1;
      }
      target_ptr = (int *)obj->field_0x70;
      dispatch_result = *target_ptr;
      this_adj = *(short *)(dispatch_result + 0xc0);
      payload_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      ((vtbl_entry *)(dispatch_result))[24].fn((int)target_ptr + (int)this_adj, payload_byte);
      goto LAB_1036d62c;
    }
    break;
  case 2:
    sub_obj = (cls_10557d80 *)((int)obj + 0x1c);
    cond_ok = check_byte_at_offset_five_1051e668((int)sub_obj);
    if (!cond_ok) {
      return 1;
    }
    first_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
    dispatch_result = dispatch_event_with_buffer_lock(obj, 9, sub_obj);
    if (dispatch_result != 1) {
      return 0;
    }
    second_byte = read_byte_at_offset_0x4c_1051e83a((int)sub_obj);
    if (second_byte == '\0') {
      second_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      if (first_byte == second_byte) {
        return 1;
      }
      target_ptr = (int *)obj->field_0x70;
      dispatch_result = *target_ptr;
      this_adj = *(short *)(dispatch_result + 0xc0);
      payload_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      ((vtbl_entry *)(dispatch_result))[24].fn((int)target_ptr + (int)this_adj, payload_byte);
      goto LAB_1036d62c;
    }
    break;
  case 3:
    sub_obj = (cls_10557d80 *)((int)obj + 0x1c);
    cond_ok = check_byte_increment_1051e676((int)sub_obj);
    if (!cond_ok) {
      return 1;
    }
    first_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
    dispatch_result = dispatch_event_with_buffer_lock(obj, 10, sub_obj);
    if (dispatch_result != 1) {
      return 0;
    }
    second_byte = read_byte_at_offset_0x4c_1051e83a((int)sub_obj);
    if (second_byte == '\0') {
      second_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      if (first_byte == second_byte) {
        return 1;
      }
      target_ptr = (int *)obj->field_0x70;
      dispatch_result = *target_ptr;
      this_adj = *(short *)(dispatch_result + 0xc0);
      payload_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      ((vtbl_entry *)(dispatch_result))[24].fn((int)target_ptr + (int)this_adj, payload_byte);
      goto LAB_1036d62c;
    }
    break;
  case 4:
    dispatch_result = dispatch_event_with_buffer_lock(obj, 0xb, (cls_10557d80 *)((int)obj + 0x1c));
    if (dispatch_result != 1) {
      return 0;
    }
    second_byte = read_byte_at_offset_0x4c_1051e83a((int)obj + 0x1c);
    goto joined_r0x1036d67c;
  case 5:
    dispatch_result = dispatch_event_with_buffer_lock(obj, 0xc, (cls_10557d80 *)((int)obj + 0x1c));
    if (dispatch_result != 1) {
      return 0;
    }
    second_byte = read_byte_at_offset_0x4c_1051e83a((int)obj + 0x1c);
joined_r0x1036d67c:
    if (second_byte == '\0') {
      return 1;
    }
    break;
  default:
    return 1;
  }
  proc_result = process_buffered_data_entries_1036d692(obj);
  return proc_result;
}
