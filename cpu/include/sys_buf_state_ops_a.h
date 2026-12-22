#ifndef K10D_SYS_BUF_STATE_OPS_A_H
#define K10D_SYS_BUF_STATE_OPS_A_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SysBufStateOpsA (80 system buffer state helpers from 251_, VA 0x104e0340..0x104e1577)
 * Consolidated from 251_buffer_state_manager (80 functions).
 * VA range: 0x104e0340..0x104e1416.
 */

uint32_t * allocate_and_zero_struct_104e0340(uint32_t *param_1);
void copy_twenty_byte_struct(uint8_t *param_1,uint *param_2);
uint32_t get_object_field_at_offset_0x14(int param_1);
uint32_t get_field_at_offset_0x18(int param_1);
uint32_t FUN_104e048a(int param_1);
void FUN_104e04a8(uint32_t *param_1);
void delete_object_if_flagged_104e04de(uint32_t *param_1,uint param_2);
void deallocate_object_if_flagged_104e04fe(uint32_t *param_1,uint param_2);
cls_105b7d6c * cls_105bca40_new(cls_105bca40 *param_1);
void cls_105bca70_delete(uint32_t *param_1,uint param_2);
uint32_t FUN_104e0608(int param_1);
uint32_t FUN_104e0620(int param_1,uint32_t param_2);
void FUN_104e062a(int param_1);
uint32_t empty_stub_104e0640(uint32_t param_1);
uint32_t store_pair_and_invoke_virtual(int param_1,uint32_t param_2,uint32_t param_3);
uint32_t set_object_field_and_invoke_virtual_104e066a(int param_1,uint32_t param_2);
void process_pending_object_request(int param_1);
uint32_t select_and_call_handler_by_index(uint32_t param_1,int param_2, uint32_t);
uint32_t FUN_104e0726(int param_1);
int cls_105bce58_new(cls_105bce58 *param_1);
void cls_105bce58_delete(cls_105bce58 *param_1,uint param_2);
uint32_t FUN_104e07ca(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,uint32_t param_5 ,uint32_t param_6,uint32_t param_7);
uint32_t FUN_104e07f0(int param_1,uint32_t param_2);
void call_with_field_at_offset_0x18(int param_1);
void dispatch_slot_two_on_flag(cls_105bce58 *param_1);
uint32_t initialize_object_if_null(cls_105bce58 *param_1);
bool reset_state_if_active(cls_105bce58 *param_1);
void call_helper_with_four_and_zero(cls_105bce58 *param_1);
void call_helper_with_args_5_0(cls_105bce58 *param_1);
void call_helper_with_arg_six(cls_105bce58 *param_1,uint32_t param_2);
void call_helper_with_constant_seven(cls_105bce58 *param_1,uint32_t param_2);
void call_helper_with_fixed_args_104e08b6(cls_105bce58 *param_1);
void call_helper_with_args_nine_zero(cls_105bce58 *param_1);
uint32_t dispatch_event_via_vtable_104e08ce(int param_1);
void init_two_pointers_via_helper(void *param_1,uint8_t param_2);
bool dispatch_state_handler(int *param_1, int param_2, uint32_t param_x2);
bool set_flag_if_param_is_two(uint32_t *param_1,int param_2);
uint32_t dispatch_state_command_104e0a14(int *param_1,int param_2);
uint32_t dispatch_state_command_104e0a68(int *param_1,uint32_t param_2);
uint32_t dispatch_state_command_104e0ac6(int *param_1,int param_2);
void invoke_virtual_on_nested_object(void *param_1);
uint32_t init_struct_and_call_helpers(int param_1);
uint32_t invoke_virtual_method_and_branch(void *param_1);
uint32_t invoke_callback_at_offset_0x18(void *param_1);
uint32_t call_helper_on_field_0x28_104e0bfc(int param_1);
void invoke_virtual_then_call_helper_104e0c0e(void *param_1);
void call_subroutine_on_field_0x28(void *param_1);
void store_vtable_and_free_if_flagged_104e0c4e(uint32_t *param_1,uint param_2);
void store_vtable_and_free_if_flagged_104e0c6e(uint32_t *param_1,uint param_2);
int cls_105bd140_new(cls_105bd140 *param_1);
void cls_105bd140_delete(cls_105bd140 *param_1,uint param_2);
void FUN_104e0d3a(uint32_t *param_1,uint32_t param_2,uint32_t param_3);
void FUN_104e0d42(int param_1,uint32_t param_2,uint32_t param_3);
void build_and_send_packet(uint32_t *param_1);
void zero_struct_fields_104e0e38(int param_1);
void FUN_104e0e6c(int param_1,uint32_t param_2);
void FUN_104e0e74(int param_1,uint32_t param_2);
void FUN_104e0e7e(int param_1,uint32_t param_2);
void dispatch_event_to_object_104e0e92(int param_1);
void invoke_virtual_slot_two_on_two_objects_104e0fd8(int param_1);
void virtual_delete_object(uint32_t *param_1,uint param_2);
void set_vtable_and_free_if_flagged(uint32_t *param_1,uint param_2);
int cls_105bd454_new(cls_105bd454 *param_1);
void cls_105bd454_delete(cls_105bd454 *param_1,uint param_2);
uint32_t init_object_with_status_check(cls_105bd454 *param_1);
int cls_105bd6c8_new(cls_105bd6c8 *param_1);
void cls_105bd6c8_delete(cls_105bd6c8 *param_1,uint param_2);
uint32_t init_object_with_two_ids_104e1178(cls_105bd6c8 *param_1);
void cls_105bd93c_new(cls_105bd93c *param_1);
void cls_105bd93c_delete(int param_1,uint param_2);
uint32_t invoke_virtual_method_on_object_104e1232(int *param_1,uint32_t param_2);
void alloc_and_zero_small_struct_104e125e(uint32_t *param_1);
uint32_t FUN_104e1294(uint32_t *param_1,uint param_2,uint param_3,uint32_t param_4,uint8_t param_5);
uint32_t copy_bytes_if_flag_set(int param_1,void *param_2,int param_3,int param_4);
uint32_t copy_buffer_if_enabled(int param_1,void *param_2,int param_3,int param_4);
uint32_t bounded_byte_copy(uint *param_1,void *param_2,int param_3,int param_4);
uint32_t copy_bytes_if_capacity_ok(uint *param_1,void *param_2,int param_3,int param_4);
int call_indirect_and_return_double_plus_one(int param_1,void *param_2,int param_3,int param_4);
uint invoke_virtual_method_and_return_flag(int param_1,void *param_2,int param_3,int param_4);
uint32_t copy_row_blocks_to_buffer(uint *param_1,int param_2,int param_3,int param_4,int param_5);

#endif /* K10D_SYS_BUF_STATE_OPS_A_H */
