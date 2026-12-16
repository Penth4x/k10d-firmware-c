/* @k10d process_state_0x3030009 @ 0x10365ae8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 005_shooting_mode_init (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t process_state_0x3030009(void *obj)

{
  uint mode_field;
  int event_code;
  uint32_t sram_val;
  uint32_t dispatch_param;
  uint32_t dispatch_result;
  cls_105576e0 *state_obj = (cls_105576e0 *)obj;

  if (state_obj->field_0x68 == 0x3030009) {
    write_second_field_of_struct(obj, 0);
    set_object_flag_and_init_state(obj);
    init_struct_with_size_and_register(obj);
    state_obj->field_0x6c = 0x2e;
    *(uint8_t *)((int)obj + 0xe0) = 1;
    while (event_code = register_and_activate_event((cls_105579a8 *)obj), event_code == 0xb) {
      sram_val = get_sram_field_at_offset_0x3c((uint32_t)(obj));
      register_menu_item_with_limit(0x80018060/*SDRAM*/, sram_val);
    }
    *(uint8_t *)((int)obj + 0xe0) = 0;
    if (event_code == 1) {
      register_menu_item_with_limit(0x80018060/*SDRAM*/, 100);
    }
    else if (event_code == 2) {
      event_code = 1;
    }
    check_kernel_call_success_10459fea(0x3e8);
    set_field_and_call_helper_10365e18((void *)obj);
    write_second_field_of_struct(obj, 1);
    if (event_code == 1) {
      invoke_virtual_slot_two_on_four_objects_1036b766();
      dispatch_result = 0;
      event_code = dispatch_event_and_return_offset((cls_10557c88_hdr *)(void *)obj, &dispatch_result, 0xffffffff);
      if (event_code == 1) {
        sram_val = get_or_create_singleton_object_1036c796();
        dispatch_param = 2;
      }
      else {
        sram_val = get_or_create_singleton_object_1036c796();
        dispatch_param = 1;
      }
    }
    else {
      sram_val = get_or_create_singleton_object_1036c796();
      dispatch_param = 1;
    }
    sram_val = read_array_element_bounded((uint32_t *)sram_val, dispatch_param);
    mode_field = state_obj->field_0x6c;
    dispatch_param = _DAT_105bb5f4/*ROM*/;
    if (mode_field != 3) {
      if (mode_field < 4) {
        if ((mode_field != 0) && (mode_field != 1)) {
          return sram_val;
        }
      }
      else if ((mode_field != 7) && (mode_field != 10)) {
        if (mode_field != 0x29) {
          return sram_val;
        }
        if (DAT_800043a1/*SDRAM*/ != '\0') {
          dispatch_param = _DAT_105bb5f8/*ROM*/;
        }
      }
    }
    forward_param_to_global_offset(obj, dispatch_param);
  }
  else {
    sram_val = get_or_create_singleton_object_1036c796();
    sram_val = read_array_element_bounded((uint32_t *)sram_val, 2);
  }
  return sram_val;
}
