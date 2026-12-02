/* @k10d dispatch_mode_change_event_1036c884 @ 0x1036c884
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 020_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

uint32_t dispatch_mode_change_event_1036c884(cls_10557d80 *obj, int *event_args)

{
  int transition_result;
  uint32_t singleton;
  uint32_t array_index;
  void *target_ptr;

  obj->field_0x18 = (uint32_t)(obj);
  sync_object_state_via_virtual_call((void *)(uint32_t)obj);
  transition_result = *event_args;
  if (((transition_result == 1) || (transition_result == 2)) || (transition_result != 4))
    goto LAB_1036cae4;
  if (obj->field_0x244 != 0) {
    if (obj->field_0x244 != 1)
      goto LAB_1036cae4;
    switch (event_args[1]) {
    case 0xc:
    case 0x11:
    case 0x18:
      obj->field_0x244 = 0;
      call_helper_on_struct_field_1036c46c();
      target_ptr = (void *)(uint32_t)obj->field_0x70;
      goto LAB_1036ca22;
    case 0xd:
      obj->field_0x244 = 0;
      if (obj->field_0x6c == 2) {
LAB_1036caac:
        release_object_field_0x70(obj);
        goto LAB_1036cae4;
      }
      obj->field_0x6c = 2;
      set_setting_0x71((int *)(0x800158d4), 2);
      transition_result = process_object_state_transition_1036d23a(obj);
      break;
    case 0xe:
      obj->field_0x244 = 0;
      if (obj->field_0x6c == 1)
        goto LAB_1036caac;
      obj->field_0x6c = 1;
      set_setting_0x71((int *)(0x800158d4), 1);
      transition_result = process_object_state_transition_1036d23a(obj);
      break;
    default:
      goto LAB_1036cae4;
    case 0x10:
      obj->field_0x244 = 0;
      if (obj->field_0x6c == 0)
        goto LAB_1036caac;
      obj->field_0x6c = 0;
      set_setting_0x71((int *)(0x800158d4), 0);
      transition_result = process_object_state_transition_1036d23a(obj);
    }
    goto joined_r0x1036ca92;
  }
  switch (event_args[1]) {
  case 5:
  case 9:
  case 0x11:
  case 0x27:
    singleton = get_or_create_singleton_object_1036c796();
    array_index = 2;
    goto LAB_1036cad8;
  case 6:
  case 7:
  case 8:
  case 10:
  case 0xb:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x15:
  case 0x16:
  case 0x17:
  case 0x1a:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
  case 0x20:
  case 0x21:
  case 0x22:
  case 0x23:
  case 0x24:
    goto LAB_1036cae4;
  case 0xc:
    obj->field_0x15 = 1;
    goto LAB_1036cae4;
  case 0xd:
    transition_result = dispatch_mode_change_event_1036d3de(obj, 3);
    break;
  case 0xe:
    transition_result = dispatch_mode_change_event_1036d3de(obj, 2);
    break;
  case 0xf:
    transition_result = dispatch_mode_change_event_1036d3de(obj, 1);
    break;
  case 0x10:
    transition_result = dispatch_mode_change_event_1036d3de(obj, 0);
    break;
  case 0x18:
    obj->field_0x244 = 1;
    call_helper_on_struct_field_1036c46c();
    target_ptr = &obj->field_0x21c;
LAB_1036ca22:
    call_helper_on_struct_field_1036c41a(obj, target_ptr, 1);
    goto LAB_1036cae4;
  case 0x19:
    singleton = get_or_create_singleton_object_1036c796();
    array_index = 7;
    goto LAB_1036cad8;
  case 0x25:
    transition_result = dispatch_mode_change_event_1036d3de(obj, 5);
    break;
  case 0x26:
    transition_result = dispatch_mode_change_event_1036d3de(obj, 4);
    break;
  case 0x28:
    singleton = get_or_create_singleton_object_1036c796();
    array_index = 0xc;
    goto LAB_1036cad8;
  default:
    goto LAB_1036cae4;
  }
joined_r0x1036ca92:
  if (transition_result == 0) {
    singleton = get_or_create_singleton_object_1036c796();
    array_index = 1;
LAB_1036cad8:
    singleton = read_array_element_bounded((uint32_t *)singleton, array_index);
    obj->field_0x18 = singleton;
  }
LAB_1036cae4:
  if (obj->field_0x244 == 0) {
    if (obj->field_0x15 != 0) {
      forward_param_to_global_offset(obj, _DAT_105bb5ac);
    }
  }
  else {
    obj->field_0x14 = 0;
    obj->field_0x15 = 0;
  }
  return obj->field_0x18;
}
