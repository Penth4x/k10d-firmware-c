/* @k10d initialize_object_with_timeout @ 0x103679ac
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 009_mode_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_105579a8 * initialize_object_with_timeout(cls_105579a8 *obj)

{
  int query_result;
  uint32_t singleton_ptr;
  int state_flag;

  state_flag = 5;
  query_result = query_state_and_flag_range(&obj->base_10557c88, &state_flag);
  if (query_result == 0) {
    if (state_flag == 1) {
      init_object_with_state_three_1036822e((void *)(uint32_t)obj);
    }
    else {
      obj->field_0x9c = 0;
      set_flag_pair_from_ram(obj);
      write_timer_params_to_object(obj);
      init_object_with_three_params_10367c9e(obj);
      ((vtbl_entry *)(obj->field_0x0))[8].fn(
          (int)obj + (int)((vtbl_entry *)(obj->field_0x0))[8].adj);
      init_struct_with_three_calls((cls_10558da4 *)obj);
      write_second_field_via_helper_1036c486(obj, 180000);
      write_second_field_of_struct(obj, 0);
    }
  }
  else {
    singleton_ptr = get_or_create_singleton_object_1036c796();
    obj = (cls_105579a8 *)read_array_element_bounded((uint32_t *)singleton_ptr, 1);
  }
  return obj;
}
