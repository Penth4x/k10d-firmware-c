/* @k10d dispatch_mode_state_update_103719ce @ 0x103719ce
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 032_sr_fl_capture_settings (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "ui_screen_base.h"

void dispatch_mode_state_update_103719ce(cls_10558104 *mode_obj, uint32_t unused_param_2, uint32_t unused_param_3, void *handler_arg)

{
  uint8_t *sub_obj_ptr;
  uint8_t flag_buf[8];
  uint32_t mode_field;
  uint16_t menu_id_lo;
  uint16_t menu_id_hi;
  uint8_t state_byte;
  int flag_result;
  int threshold_result;
  bool flag_cleared;
  bool threshold_ok;

  sub_obj_ptr = (uint8_t *)&mode_obj->field_0x20;

  state_byte = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)sub_obj_ptr);
  if (state_byte != 0) {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)sub_obj_ptr, 1);
  }

  switch (mode_obj->field_0x4c) {
  case 0:
    read_two_shorts_from_param2_10372684(mode_obj, &mode_obj->field_0x80);
    register_and_configure_six_menu_items(sub_obj_ptr, *(int *)(mode_obj->field_0x7c + 8));
    menu_id_lo = *(uint16_t *)(mode_obj->field_0x7c + 4);
    menu_id_hi = *(uint16_t *)(mode_obj->field_0x7c + 6);
    goto register_three_and_epilogue;
  case 1:
    read_two_shorts_from_param2_10372684(mode_obj, &mode_obj->field_0x80);
    register_and_activate_menu_items_10403552(sub_obj_ptr, 0);
    register_and_configure_six_menu_items(sub_obj_ptr, *(int *)(mode_obj->field_0x7c + 8));
    menu_id_lo = *(uint16_t *)(mode_obj->field_0x7c + 4);
    menu_id_hi = *(uint16_t *)(mode_obj->field_0x7c + 6);
register_three_and_epilogue:
    register_three_menu_items_10404a44(sub_obj_ptr, menu_id_lo, menu_id_hi);
    goto epilogue;
  case 2:
    read_two_shorts_from_param2_10372684(mode_obj, &mode_obj->field_0x80);
    register_and_activate_menu_items_10403552(sub_obj_ptr, 1);
    register_and_configure_six_menu_items(sub_obj_ptr, *(int *)(mode_obj->field_0x7c + 8));
    dispatch_mode_specific_handler_1040508a((int)sub_obj_ptr, 0xc, *(void **)&mode_obj->field_0x6c, handler_arg);
    dispatch_mode_specific_handler_1040508a((int)sub_obj_ptr, 0xd, (char *)mode_obj->field_0x70, handler_arg);
    dispatch_mode_specific_handler_1040508a((int)sub_obj_ptr, 0xe, *(void **)&mode_obj->field_0x74, handler_arg);
    dispatch_mode_specific_handler_1040508a((int)sub_obj_ptr, 0xf, (char *)mode_obj->field_0x78, handler_arg);
    forward_eight_bytes_to_subobject((void *)mode_obj);
    goto epilogue;
  case 3:
    register_and_activate_menu_items_10403552(sub_obj_ptr, 2);
    forward_eight_bytes_to_subobject((void *)mode_obj);
    mode_field = *(uint32_t *)&mode_obj->field_0x54;
    flag_buf[3] = 1;
    flag_buf[7] = 1;
    break;
  case 4:
    register_and_activate_menu_items_10403552(sub_obj_ptr, 3);
    register_and_configure_six_menu_items(sub_obj_ptr, *(int *)(mode_obj->field_0x7c + 8));
    goto epilogue;
  case 5:
    mode_field = *(uint32_t *)&mode_obj->field_0x58;
    flag_buf[3] = 0;
    flag_buf[7] = 0;
    register_four_menu_items_10404378((int)sub_obj_ptr, mode_field, 0, 0, flag_buf[3], flag_buf[7]);
    flag_result = check_mode_flag_cleared((int)mode_obj);
    flag_cleared = (flag_result == 0);
    threshold_result = check_mode_parameter_threshold((int)mode_obj);
    threshold_ok = (threshold_result == 0);
    if (*(int *)&mode_obj->field_0x54 == 2 &&
        (flag_result = read_field_at_offset_0x4a8((void *)mode_obj), flag_result != 0)) {
      flag_cleared = false;
      threshold_ok = false;
    }
    mode_field = *(uint32_t *)&mode_obj->field_0x54;
    flag_buf[3] = flag_cleared;
    flag_buf[7] = threshold_ok;
    break;
  case 6:
    if (*(int *)&mode_obj->field_0x54 == 0) {
      register_and_select_menu_item_10404afc((int)sub_obj_ptr, (uint)(byte)mode_obj->field_0x64);
    }
    else if (*(int *)&mode_obj->field_0x54 == 1) {
      register_and_select_menu_item_10404bc8((int)sub_obj_ptr, (uint)(byte)mode_obj->field_0x65);
    }
    flag_result = check_mode_flag_cleared((int)mode_obj);
    threshold_result = check_mode_parameter_threshold((int)mode_obj);
    mode_field = *(uint32_t *)&mode_obj->field_0x54;
    flag_buf[3] = (flag_result == 0);
    flag_buf[7] = (threshold_result == 0);
    break;
  case 7:
    read_two_shorts_from_param2_10372684(mode_obj, &mode_obj->field_0x294);
    switch (*(uint32_t *)&mode_obj->field_0x54) {
    case 2:
      register_and_select_menu_items_10404c94((int)sub_obj_ptr, (uint)(byte)mode_obj->field_0x66);
      break;
    case 3:
      dispatch_five_mode_variants((int)sub_obj_ptr, (uint)(byte)mode_obj->field_0x67);
      break;
    case 4:
      invoke_virtual_slot_on_two_objects_10405502((int)sub_obj_ptr, (uint)(byte)mode_obj->field_0x68);
      break;
    case 5:
      dispatch_seven_virtual_cases((int)sub_obj_ptr, (uint)(byte)mode_obj->field_0x69);
      break;
    case 6:
      dispatch_mode_parameter_update_10405aa8((int)sub_obj_ptr, (uint)(byte)mode_obj->field_0x6a);
      break;
    case 7:
      dispatch_mode_parameter_update_10405fc2((int)sub_obj_ptr, (uint)(byte)mode_obj->field_0x6b);
    }
    flag_result = check_mode_flag_cleared((int)mode_obj);
    threshold_result = check_mode_parameter_threshold((int)mode_obj);
    mode_field = *(uint32_t *)&mode_obj->field_0x54;
    flag_buf[3] = (flag_result == 0);
    flag_buf[7] = (threshold_result == 0);
    break;
  default:
    goto epilogue;
  }
  register_four_menu_items_10404378((int)&mode_obj->field_0x20, mode_field, 1, 1, flag_buf[3], flag_buf[7]);
epilogue:
  state_byte = ui_screen_get_active_byte((UiScreenBase *)(uintptr_t)(int)sub_obj_ptr);
  if (state_byte != 0) {
    ui_screen_dispatch_state_update((UiScreenBase *)(uintptr_t)(int)sub_obj_ptr, 0);
  }
  return;
}
