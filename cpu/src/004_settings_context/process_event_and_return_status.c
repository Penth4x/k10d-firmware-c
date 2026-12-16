/* @k10d process_event_and_return_status @ 0x103659f2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 004_settings_context (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t process_event_and_return_status(cls_105576e0 *event_obj)

{
  bool dispatch_flag;
  int event_id;
  uint32_t array_index;
  uint32_t array_base;
  int dispatch_result;

  dispatch_flag = false;
  array_base = 0xffffffff;
  event_id = event_obj->field_0x68;
  if (event_obj->field_0x80 == '\0') {
    if (event_id != 0x305001c) goto LAB_10365a46;
  }
  else {
    if (event_id == 0x305000e) {
      array_base = event_obj->field_0x78;
LAB_10365a38:
      dispatch_flag = true;
LAB_10365a46:
      dispatch_flag = !dispatch_flag;
    }
    else {
      if (event_id == 0x305000f) {
        array_base = event_obj->field_0x7c;
        goto LAB_10365a38;
      }
      if (event_id == 0x3050010) goto LAB_10365a38;
      dispatch_flag = true;
    }
    if (dispatch_flag) {
      array_base = get_or_create_singleton_object_1036c796();
      array_index = 2;
      goto LAB_10365ad8;
    }
  }
  write_second_field_of_struct(event_obj, 0);
  init_object_with_two_ids_10365d30(event_obj);
  event_id = process_buffer_and_return_field(event_obj, array_base);
  check_kernel_call_success_10459fea(0x3e8);
  set_field_and_call_helper_10365e18((void *)event_obj);
  write_second_field_of_struct(event_obj, 1);
  if (event_id == 1) {
    invoke_virtual_slot_two_on_four_objects_1036b766();
    dispatch_result = 0;
    event_id = dispatch_event_and_return_offset(&event_obj->base_10557c88, &dispatch_result, 0xffffffff);
    if (event_id == 1) {
      array_base = get_or_create_singleton_object_1036c796();
      array_index = 2;
    }
    else {
      array_base = get_or_create_singleton_object_1036c796();
      array_index = 1;
    }
  }
  else {
    array_base = get_or_create_singleton_object_1036c796();
    array_index = 1;
  }
LAB_10365ad8:
  array_base = read_array_element_bounded((void *)array_base, array_index);
  return array_base;
}
