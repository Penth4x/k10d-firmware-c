/* @k10d dispatch_event_by_type_103642ca @ 0x103642ca
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 003_ae_mode_state_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ae_settings_calc_driver.h"

uint32_t dispatch_event_by_type_103642ca(cls_105575b0 *obj, uint32_t event_type)
{
  short this_adj;
  bool guard_ok;
  char first_byte;
  int *target_obj;
  uint8_t second_byte;
  int dispatch_result;
  char state_byte;
  uint32_t proc_result;
  void *sub_obj;
  int vtbl_base;

  switch (event_type) {
  case 0:
    sub_obj = (void *)&obj->field_0x1c;
    guard_ok = compare_bytes_at_offsets_1051e580((int)sub_obj);
    if (!guard_ok) {
      return 1;
    }
    first_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
    dispatch_result = dispatch_event_with_buffer_lock(obj, 7, sub_obj);
    if (dispatch_result != 1) {
      return 0;
    }
    state_byte = read_byte_at_offset_0x4c_1051e83a((int)sub_obj);
    if (state_byte == '\0') {
      second_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      if (first_byte == second_byte) {
        return 1;
      }
      target_obj = (int *)(obj->field_0x70);
      vtbl_base = *target_obj;
      this_adj = *(short *)(vtbl_base + 0xc0);
      second_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      ((vtbl_entry *)(vtbl_base))[24].fn((int)target_obj + (int)this_adj, second_byte);
LAB_10364518:
      release_object_at_offset_0x70(obj);
      return 1;
    }
    break;
  case 1:
    sub_obj = (void *)&obj->field_0x1c;
    guard_ok = check_byte_range_condition_1051e592((int)sub_obj);
    if (!guard_ok) {
      return 1;
    }
    first_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
    dispatch_result = dispatch_event_with_buffer_lock(obj, 8, sub_obj);
    if (dispatch_result != 1) {
      return 0;
    }
    state_byte = read_byte_at_offset_0x4c_1051e83a((int)sub_obj);
    if (state_byte == '\0') {
      second_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      if (first_byte == second_byte) {
        return 1;
      }
      target_obj = (int *)(obj->field_0x70);
      vtbl_base = *target_obj;
      this_adj = *(short *)(vtbl_base + 0xc0);
      second_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      ((vtbl_entry *)(vtbl_base))[24].fn((int)target_obj + (int)this_adj, second_byte);
      goto LAB_10364518;
    }
    break;
  case 2:
    sub_obj = (void *)&obj->field_0x1c;
    guard_ok = check_byte_at_offset_five_1051e668((int)sub_obj);
    if (!guard_ok) {
      return 1;
    }
    first_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
    dispatch_result = dispatch_event_with_buffer_lock(obj, 9, sub_obj);
    if (dispatch_result != 1) {
      return 0;
    }
    state_byte = read_byte_at_offset_0x4c_1051e83a((int)sub_obj);
    if (state_byte == '\0') {
      second_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      if (first_byte == second_byte) {
        return 1;
      }
      target_obj = (int *)(obj->field_0x70);
      vtbl_base = *target_obj;
      this_adj = *(short *)(vtbl_base + 0xc0);
      second_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      ((vtbl_entry *)(vtbl_base))[24].fn((int)target_obj + (int)this_adj, second_byte);
      goto LAB_10364518;
    }
    break;
  case 3:
    sub_obj = (void *)&obj->field_0x1c;
    guard_ok = check_byte_increment_1051e676((int)sub_obj);
    if (!guard_ok) {
      return 1;
    }
    first_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
    dispatch_result = dispatch_event_with_buffer_lock(obj, 10, sub_obj);
    if (dispatch_result != 1) {
      return 0;
    }
    state_byte = read_byte_at_offset_0x4c_1051e83a((int)sub_obj);
    if (state_byte == '\0') {
      second_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      if (first_byte == second_byte) {
        return 1;
      }
      target_obj = (int *)(obj->field_0x70);
      vtbl_base = *target_obj;
      this_adj = *(short *)(vtbl_base + 0xc0);
      second_byte = read_byte_at_offset_five_1051e50e((int)sub_obj);
      ((vtbl_entry *)(vtbl_base))[24].fn((int)target_obj + (int)this_adj, second_byte);
      goto LAB_10364518;
    }
    break;
  case 4:
    sub_obj = (void *)&obj->field_0x1c;
    dispatch_result = dispatch_event_with_buffer_lock(obj, 0xb, sub_obj);
    if (dispatch_result != 1) {
      return 0;
    }
    state_byte = read_byte_at_offset_0x4c_1051e83a((int)sub_obj);
    goto joined_r0x10364568;
  case 5:
    sub_obj = (void *)&obj->field_0x1c;
    dispatch_result = dispatch_event_with_buffer_lock(obj, 0xc, sub_obj);
    if (dispatch_result != 1) {
      return 0;
    }
    state_byte = read_byte_at_offset_0x4c_1051e83a((int)sub_obj);
joined_r0x10364568:
    if (state_byte == '\0') {
      return 1;
    }
    break;
  default:
    return 1;
  }
  proc_result = process_sensor_readout_buffer_1036457e(obj);
  return proc_result;
}
