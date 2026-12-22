/* @k10d poll_for_matching_event_103724dc @ 0x103724dc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * unit: 033_sr_menu_handler (unit names are model-proposed)
 * purpose:
 *   Loops until a specific event ID is detected, processing intermediate state changes and
 *   confirming the match.
 * summary:
 *   The function enters a do-while loop that checks a status flag (param_1+0x14) and calls
 *   dispatch_event_and_return_field. It retrieves a state value via
 *   init_sram_block_and_store_param, maps it to an index (0-3), and calls
 *   dispatch_event_and_return_offset. It then compares two 16-bit values from a pointer at
 *   param_1+0x7c against initial values. If they differ, it calls
 *   read_struct_field_at_index_104c2890 and cm_read_byte_at_offset_104c2842 to potentially
 *   trigger a state change via dispatch_object_state_change_10372604. The loop continues
 *   until the values match or a break condition is met. Finally, it may call
 *   reset_object_fields_and_call_base and dispatch_three_params_and_return_offset.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "config_mgr_ops.h"
#include "sensor_pipe_cmd_ops.h"

int poll_for_matching_event_103724dc(cls_105b9458 *obj)

{
  ushort cur_field_4;
  ushort cur_field_6;
  bool confirmed_match;
  bool dispatch_succeeded;
  int dispatch_mode;
  uint sram_state;
  void *event_ptr;
  char byte_val;
  bool state_change_ok;
  uint saved_field_4;
  uint saved_field_6;
  uint state_change_result;
  
  saved_field_4 = (uint)*(ushort *)(*(int *)((int)obj + 0x7c) + 4);
  saved_field_6 = (uint)*(ushort *)(*(int *)((int)obj + 0x7c) + 6);
  state_change_result = 0;
  confirmed_match = false;
  dispatch_succeeded = false;
  do {
    if ((*(char *)((int)obj + 0x14) != '\0') ||
        (dispatch_mode = dispatch_event_and_return_field(obj, 0xc), dispatch_mode != 1))
      break;
    dispatch_succeeded = true;
    sram_state = init_sram_block_and_store_param(obj);
    state_change_result = 0;
    dispatch_mode = -1;
    if ((sram_state & 4) == 0) {
      if ((sram_state & 8) == 0) goto LAB_1037253c;
      dispatch_mode = 3;
    }
    else {
      dispatch_mode = 2;
LAB_1037253c:
      if (dispatch_mode == -1) break;
    }
    dispatch_event_and_return_offset(&obj->base_10557c88, (char *)((int)obj + 0x7c), dispatch_mode);
    event_ptr = *(void **)((int)obj + 0x7c);
    if (event_ptr == 0)
      break;
    cur_field_4 = *(ushort *)((int)event_ptr + 4);
    cur_field_6 = *(ushort *)((int)event_ptr + 6);
    if (((cur_field_4 == saved_field_4) && (cur_field_6 == saved_field_6)) && (!confirmed_match)) goto LAB_103725d6;
    dispatch_mode = read_struct_field_at_index_104c2890(event_ptr,0x28);
    if (((dispatch_mode == 1) && (dispatch_mode = read_struct_field_at_index_104c2890(*(void **)((int)obj + 0x7c),0x29), dispatch_mode == 1))
       && (byte_val = cm_read_byte_at_offset_104c2842(*(void **)((int)obj + 0x7c),3), byte_val != '\0')) {
      confirmed_match = true;
      state_change_ok = dispatch_object_state_change_10372604(obj, 1);
      state_change_result = (uint)state_change_ok;
      if (state_change_result != 0) {
        confirmed_match = false;
        break;
      }
    }
  } while ((cur_field_4 != saved_field_4) || (cur_field_6 != saved_field_6));
  if (confirmed_match) {
    reset_object_fields_and_call_base((cls_105b9458 *)((int)obj + 0x80));
  }
LAB_103725d6:
  if ((state_change_result == 0) && (dispatch_succeeded)) {
    dispatch_three_params_and_return_offset(obj, saved_field_4, saved_field_6);
  }
  return state_change_result;
}
