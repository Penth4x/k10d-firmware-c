#ifndef K10D_EVENT_FLAG_SYNC_OPS_H
#define K10D_EVENT_FLAG_SYNC_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * EventFlagSyncOps (19 flat C event flag sync helpers).
 * Consolidated from cpu/src/106_event_flag_sync/. Clears the entire directory.
 * Zero vtables, zero inheritance, zero cpu/gen refs.
 */

void efs_call_helper_with_offset_and_flag_104279d4(int param_1);
void efs_call_helper_with_zero_flag_104279f0(int param_1);
void efs_call_helper_with_zeroed_stack_arg(int param_1);
uint32_t efs_call_two_helpers_and_return_10427b54(uint32_t param_1,uint32_t param_2);
void efs_call_two_unnamed_helpers_10427a84(uint32_t param_1, uint32_t param_x1);
uint32_t efs_check_and_clear_event_flag(void *param_1);
uint efs_check_flag_at_offset_eight(int param_1);
uint32_t efs_check_flag_in_struct_field(int param_1);
void efs_dispatch_virtual_slot_two_and_set_flag(int param_1,uint32_t param_2);
uint32_t efs_empty_stub_10427c6e(uint32_t param_1);
uint32_t efs_empty_stub_10427c70(uint32_t param_1);
uint32_t efs_empty_stub_10427c72(uint32_t param_1);
uint32_t efs_empty_stub_10427c74(uint32_t param_1);
void efs_init_object_with_id_and_flag(uint32_t *param_1,uint32_t param_2);
void efs_init_object_with_two_ids_10427bba(void *param_1);
void efs_invoke_virtual_slots_3_and_4(int param_1);
void efs_set_flag_at_offset_eight_10427ba8(void *param_1);
void efs_set_flag_at_offset_eight_10427c02(void *param_1);
void efs_write_four_bytes_to_param_offset(int param_1);

#endif /* K10D_EVENT_FLAG_SYNC_OPS_H */