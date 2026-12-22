/* @k10d poll_sensor_status_change @ 0x103723c0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 033_sr_menu_handler (unit names are model-proposed)
 * purpose:
 *   Polls a sensor status object for changes and triggers a callback when a specific state
 *   transition is detected.
 * summary:
 *   The function enters a loop that checks a status flag (param_1+0x14) and calls
 *   read_field_at_offset_eight_1036ba06 to query the current state. It retrieves status
 *   bits via init_sram_block_and_store_param and maps them to an index (0-3). It compares
 *   the current status words (at param_1+0x7c) against the initial values. If a change is
 *   detected and specific conditions are met (via read_struct_field_at_index_104c2890 and
 *   cm_read_byte_at_offset_104c2842), it calls dispatch_object_state_change_10372604. If that
 *   call succeeds, it invokes a virtual method (reset_object_fields_and_call_base) and
 *   returns 1. Otherwise, it calls dispatch_three_params_and_return_offset and returns 0.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "config_mgr_ops.h"
#include "sensor_pipe_cmd_ops.h"

int poll_sensor_status_change(cls_105b9458 *sensor_obj)

{
  ushort initial_status_lo;
  ushort initial_status_hi;
  bool state_change_dispatched;
  bool sram_block_initialized;
  int status_index;
  uint sram_status_bits;
  void *status_record;
  char record_byte_3;
  bool state_change_ok;
  uint dispatch_result;
  ushort current_status_lo;
  ushort current_status_hi;

  initial_status_lo = *(ushort *)(*(uint32_t *)((int)sensor_obj + 0x7c) + 4);
  initial_status_hi = *(ushort *)(*(uint32_t *)((int)sensor_obj + 0x7c) + 6);
  dispatch_result = 0;
  state_change_dispatched = false;
  sram_block_initialized = false;
  do {
    if ((*(uint8_t *)((int)sensor_obj + 0x14) != 0) ||
        (status_index = read_field_at_offset_eight_1036ba06(sensor_obj, 0xc), status_index != 1))
      break;
    sram_block_initialized = true;
    sram_status_bits = init_sram_block_and_store_param(sensor_obj);
    dispatch_result = 0;
    status_index = -1;
    if ((sram_status_bits & 4) == 0) {
      if ((sram_status_bits & 8) == 0)
        goto LAB_10372420;
      status_index = 3;
    }
    else {
      status_index = 2;
LAB_10372420:
      if (status_index == -1)
        break;
    }
    dispatch_event_and_return_offset(&sensor_obj->base_10557c88, (char *)((int)sensor_obj + 0x7c), status_index);
    status_record = (void *)*(uint32_t *)((int)sensor_obj + 0x7c);
    if (status_record == 0)
      break;
    current_status_lo = *(ushort *)((int)status_record + 4);
    current_status_hi = *(ushort *)((int)status_record + 6);
    if (((current_status_lo == initial_status_lo) && (current_status_hi == initial_status_hi)) &&
        (!state_change_dispatched))
      goto LAB_103724ba;
    status_index = read_struct_field_at_index_104c2890(status_record, 0x28);
    if (((status_index == 1) &&
         (status_index = read_struct_field_at_index_104c2890(
             (void *)*(uint32_t *)((int)sensor_obj + 0x7c), 0x29),
          status_index == 1)) &&
        (record_byte_3 = cm_read_byte_at_offset_104c2842(
             (void *)*(uint32_t *)((int)sensor_obj + 0x7c), 3),
         record_byte_3 != '\0')) {
      state_change_dispatched = true;
      state_change_ok = dispatch_object_state_change_10372604(sensor_obj, 1);
      dispatch_result = (uint)state_change_ok;
      if (dispatch_result != 0) {
        state_change_dispatched = false;
        break;
      }
    }
  } while ((current_status_lo != initial_status_lo) || (current_status_hi != initial_status_hi));
  if (state_change_dispatched) {
    reset_object_fields_and_call_base((cls_105b9458 *)((int)sensor_obj + 0x80));
  }
LAB_103724ba:
  if ((dispatch_result == 0) && sram_block_initialized) {
    dispatch_three_params_and_return_offset(sensor_obj, initial_status_lo, initial_status_hi);
  }
  return dispatch_result;
}
