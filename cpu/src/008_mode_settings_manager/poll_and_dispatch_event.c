/* @k10d poll_and_dispatch_event @ 0x10367192
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * unit: 008_mode_settings_manager (unit names are model-proposed)
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "state_struct_utils_229.h"
#include "sensor_pipe_cmd_ops.h"

int poll_and_dispatch_event(cls_105b9458 *ctx)

{
  ushort id_lo;
  ushort id_hi;
  bool sram_initialized;
  uint sram_result;
  void *event;
  bool lo_match;
  uint32_t dispatch_param;
  uint match_lo;
  uint event_id_hi;
  uint match_hi;
  int event_ptr;
  uint pending_offset;

  event_ptr = *(int *)((int)ctx + 0x68);
  id_lo = *(ushort *)(event_ptr + 4);
  id_hi = *(ushort *)(event_ptr + 6);
  if ((*(int *)(event_ptr + 8) == 0) || (match_lo = 0, match_hi = 0, *(int *)(event_ptr + 8) == 1)) {
    match_lo = (uint)id_hi;
    match_hi = (uint)id_lo;
  }
  pending_offset = 0;
  sram_initialized = false;
  while ((*(char *)((int)ctx + 0x14) == '\0' && (event_ptr = read_field_at_offset_eight_1036ba06(ctx,3), event_ptr == 1))
        ) {
    sram_result = init_sram_block_and_store_param(ctx);
    sram_initialized = true;
    if ((sram_result & 1) == 0) {
      if ((sram_result & 2) == 0) {
        dispatch_param = 0xffffffff;
      }
      else {
        dispatch_param = 1;
      }
    }
    else {
      dispatch_param = 0;
    }
    dispatch_event_and_return_offset(&ctx->base_10557c88,(char *)((int)ctx + 0x68),dispatch_param);
    event = *(void **)((int)ctx + 0x68);
    if (event == 0) break;
    sram_result = (uint)*(ushort *)((int)event + 4);
    if ((((match_hi != 0) || (event_id_hi = (uint)*(ushort *)((int)event + 6), match_lo != 0)) &&
        (lo_match = sram_result == match_hi, event_id_hi = match_lo, sram_result = match_hi, lo_match)) &&
       (*(ushort *)((int)event + 6) == match_lo)) break;
    event_ptr = read_struct_field_at_index_104c2890(event,0x28);
    match_lo = event_id_hi;
    match_hi = sram_result;
    if ((event_ptr == 1) && (event_ptr = read_struct_field_at_index_104c2890(*(void **)((int)ctx + 0x68),0x29), event_ptr == 1))
    {
      reset_object_fields_and_call_base((cls_105b9458 *)((int)ctx + 0x6c));
      lo_match = dispatch_mode_state_update_10367558(ctx);
      pending_offset = (uint)lo_match;
      if (pending_offset != 0) {
        return pending_offset;
      }
    }
  }
  if (pending_offset != 0) {
    return pending_offset;
  }
  reset_object_fields_and_call_base((cls_105b9458 *)((int)ctx + 0x6c));
  if (!sram_initialized) {
    return 0;
  }
  dispatch_three_params_and_return_offset(ctx,(uint)id_lo,(uint)id_hi);
  return 0;
}
