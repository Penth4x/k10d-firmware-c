/* @k10d poll_subsystem_state_change @ 0x103673b0
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * unit: 008_mode_settings_manager (unit names are model-proposed)
 * purpose:
 *   Polls a subsystem state until it matches a target value, handling intermediate state
 *   transitions and cleanup.
 * summary:
 *   The function enters a loop that checks a status flag via
 *   dispatch_event_and_return_field and reads a state value via
 *   init_sram_block_and_store_param. It compares the current state (stored at param_1+0x68)
 *   against a target state captured at entry. If the state differs, it attempts to
 *   transition the state using read_struct_field_at_index_104c2890 and calls
 *   dispatch_mode_state_update_10367558 to check for completion or error. It calls
 *   dispatch_event_and_return_offset to update the state pointer and
 *   reset_object_fields_and_call_base for cleanup. Finally, if the target state was
 *   reached, it calls dispatch_three_params_and_return_offset with the target values.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "sensor_pipe_cmd_ops.h"

int poll_subsystem_state_change(cls_105b9458 *mode_obj)

{
  ushort current_state_lo;
  ushort current_state_hi;
  bool transition_done;
  bool sram_init_done;
  uint target_state_lo;
  uint target_state_hi;
  int field_result;
  uint sram_init_flags;
  uint32_t state_offset;
  void *state_ptr;
  bool update_result;
  uint32_t error_code;

  /* state descriptor pointer lives at +0x68 (inside the struct pad, no named field) */
  target_state_lo = (uint)*(ushort *)(*(int *)((int)mode_obj + 0x68) + 4);
  target_state_hi = (uint)*(ushort *)(*(int *)((int)mode_obj + 0x68) + 6);
  transition_done = false;
  error_code = 0;
  sram_init_done = false;
  do {
    if ((*(char *)((int)mode_obj + 0x14) != '\0') ||
        (field_result = dispatch_event_and_return_field(mode_obj, 3), field_result != 1))
      break;
    sram_init_done = true;
    sram_init_flags = init_sram_block_and_store_param(mode_obj);
    if ((sram_init_flags & 1) == 0) {
      if ((sram_init_flags & 2) == 0) {
        state_offset = 0xffffffff;
      }
      else {
        state_offset = 1;
      }
    }
    else {
      state_offset = 0;
    }
    dispatch_event_and_return_offset(&mode_obj->base_10557c88, (char *)((int)mode_obj + 0x68), state_offset);
    state_ptr = *(void **)((int)mode_obj + 0x68);
    if (state_ptr == 0) break;
    current_state_lo = *(ushort *)((int)state_ptr + 4);
    current_state_hi = *(ushort *)((int)state_ptr + 6);
    if (((current_state_lo == target_state_lo) && (current_state_hi == target_state_hi)) &&
        (!transition_done))
      goto LAB_1036749a;
    field_result = read_struct_field_at_index_104c2890(state_ptr, 0x28);
    if ((field_result == 1) &&
        (field_result = read_struct_field_at_index_104c2890(*(void **)((int)mode_obj + 0x68), 0x29),
         field_result == 1)) {
      transition_done = true;
      reset_object_fields_and_call_base((cls_105b9458 *)((int)mode_obj + 0x6c));
      update_result = dispatch_mode_state_update_10367558(mode_obj);
      error_code = (uint)update_result;
      if (error_code != 0) {
        transition_done = false;
        break;
      }
    }
  } while ((current_state_lo != target_state_lo) || (current_state_hi != target_state_hi));
  if (transition_done) {
    reset_object_fields_and_call_base((cls_105b9458 *)((int)mode_obj + 0x6c));
  }
LAB_1036749a:
  if ((error_code == 0) && sram_init_done) {
    dispatch_three_params_and_return_offset(mode_obj, target_state_lo, target_state_hi);
  }
  return error_code;
}
