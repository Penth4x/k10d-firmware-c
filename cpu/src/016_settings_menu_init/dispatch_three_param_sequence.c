/* @k10d dispatch_three_param_sequence @ 0x1036aa4e
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 016_settings_menu_init (unit names are model-proposed)
 * purpose:
 *   Checks a state flag and conditionally calls a helper three times with incrementing
 *   indices, then invokes a virtual method and cleanup routines.
 * summary:
 *   The function first calls query_state_and_flag_range; if it returns 0, it checks
 *   check_and_send_status_packet_1036ac68. If the result is 1, it calls
 *   retry_operation_five_times_1036ad5e three times with indices 0, 1, and 2, passing fixed
 *   SDRAM pointers (0x80015af0, 0x800158dc) and other constants. If the result is 2, it
 *   calls write_four_values_and_interval and init_object_with_three_params_1036aec2. In
 *   both cases, it performs a virtual call via vtable offset 0x44, then calls
 *   init_object_with_offset_field_1036add0, write_second_field_via_helper_1036c486 (with
 *   arg 180000), and write_second_field_of_struct. On error or after success, it calls
 *   get_or_create_singleton_object_1036c796 and read_array_element_bounded to return a
 *   pointer.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"

cls_10557ba8 * dispatch_three_param_sequence(cls_10557ba8 *obj)

{
  int status;
  uint32_t singleton_ptr;
  uint32_t array_index;
  uint32_t *pair_buf;
  uint8_t pair_buf_raw[8];

  pair_buf = (uint32_t *)pair_buf_raw;
  status = query_state_and_flag_range(&obj->base_10557c88, (uint32_t *)0x0);
  if (status == 0) {
    status = check_and_send_status_packet_1036ac68(obj);
    if (status == 1) {
      pair_buf[0] = 0x80015af0;
      pair_buf[1] = 0x800158dc;
      status = retry_operation_five_times_1036ad5e((int)obj, 0,
                (void *)0x80018058, 0x80015d04, pair_buf[0], pair_buf[1]);
      if (status == 0) {
        pair_buf[0] = 0x80015af0;
        pair_buf[1] = 0x800158dc;
        status = retry_operation_five_times_1036ad5e((int)obj, 1,
                  (void *)0x80018058, 0x80015d04, pair_buf[0], pair_buf[1]);
        if (status == 0) {
          pair_buf[0] = 0x80015af0;
          pair_buf[1] = 0x800158dc;
          status = retry_operation_five_times_1036ad5e((int)obj, 2,
                    (void *)0x80018058, 0x80015d04, pair_buf[0], pair_buf[1]);
          if (status == 0) {
            singleton_ptr = get_or_create_singleton_object_1036c796();
            array_index = 2;
            goto LAB_1036aad8;
          }
        }
      }
    }
    else if (status == 2) {
      write_four_values_and_interval(obj);
      init_object_with_three_params_1036aec2(obj);
    }
    /* vtable entry 8: signed 16-bit this-adjustment + function pointer */
    ((vtbl_entry *)obj->field_0x0)[8].fn(
      (int)obj + (int)((vtbl_entry *)obj->field_0x0)[8].adj);
    init_object_with_offset_field_1036add0((cls_105595a8 *)obj);
    write_second_field_via_helper_1036c486(obj, 180000);
    write_second_field_of_struct(obj, 0);
  }
  else {
    singleton_ptr = get_or_create_singleton_object_1036c796();
    array_index = 1;
LAB_1036aad8:
    obj = (cls_10557ba8 *)read_array_element_bounded((void *)singleton_ptr, array_index);
  }
  return obj;
}
