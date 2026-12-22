#ifndef K10D_SETTINGS_CORE_OPS_F_H
#define K10D_SETTINGS_CORE_OPS_F_H

#include "frv_intrinsics.h"
#include "structs.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SettingsCoreOpsF (68 core settings helpers from 167_, VA 0x1047a61a..0x1047bc36)
 * Consolidated from 167_settings_manager (68 functions).
 * VA range: 0x1047a61a..0x1047bc36.
 */

uint32_t invoke_callback_at_offset_4(int param_1, uint32_t param_x1);
uint32_t call_two_helpers_and_combine(int param_1,uint32_t param_2);
uint32_t allocate_and_init_buffer_1047a664(int param_1);
bool FUN_1047a6a2(uint32_t param_1,int param_2);
void call_helper_with_second_field_1047a6ac(int param_1, uint32_t param_x1);
void call_helper_with_second_field_1047a6be(int param_1, uint32_t param_x1, uint32_t param_x2);
uint32_t allocate_200k_heap_block(void);
void release_heap_block_1047a6ec(uint32_t param_1,void *param_2);
void alloc_zeroed_word_1047a70a(uint32_t *param_1);
void free_heap_block_if_flagged_1047a726(void *param_1,uint param_2);
uint32_t get_or_create_singleton_object_1047a73e(void);
uint32_t init_object_with_two_members(void *param_1);
void invoke_virtual_slot_3_on_two_members_1047a836(cls_105aa710 *param_1);
void release_two_child_objects_1047a872(cls_105aa710 *param_1);
uint32_t empty_virtual_slot5_1047a8da(uint32_t param_1);
cls_1059e380 * cls_105aa710_new(cls_105aa710 *param_1);
void cls_105aa710_delete(cls_105aa710 *param_1,uint param_2);
uint FUN_1047a950(uint param_1,uint param_2);
uint32_t * cls_105aa8bc_new(uint32_t *param_1);
void cls_105aa8bc_delete(cls_105aa8bc *param_1, uint param_2);
bool initialize_object_from_source_1047aae8(void *param_1,uint32_t *param_2);
uint32_t call_subroutine_on_offset_field_1047ab9e(int param_1);
uint32_t empty_stub_1047abb4(uint32_t param_1);
uint32_t dispatch_command_by_type_1047abb6(int param_1,int param_2,void *param_3);
void allocate_and_init_event_struct_1047ac40(int param_1,uint32_t param_2,uint32_t param_3);
void allocate_and_init_struct_with_params_1047ac7c(int param_1,uint32_t param_2,uint32_t param_3);
void allocate_and_init_struct_with_params_1047acb8(int param_1,uint32_t param_2,uint32_t param_3);
void init_struct_with_params_1047acf4(int param_1,uint32_t param_2,uint32_t param_3);
void allocate_and_init_struct_1047ad30(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5);
void allocate_and_fill_struct_1047ad78(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5);
void allocate_and_fill_struct_1047adc0(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5,uint32_t param_6);
void allocate_and_init_struct_with_params_1047ae12(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5);
void allocate_and_init_struct_with_params_1047ae5a(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void allocate_and_init_struct_1047ae98(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void allocate_and_init_struct_with_params_1047aed6(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void init_struct_with_flag_and_param(int param_1,uint32_t param_2);
void init_struct_with_timeout(int param_1,uint32_t param_2);
void init_struct_with_offset_and_flag(int param_1,uint32_t param_2);
void check_flag_and_copy_or_queue(int param_1,int *param_2,uint32_t param_3,int param_4);
void allocate_and_init_struct_with_params_1047b074(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5);
void allocate_and_init_struct_1047b0be(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void allocate_and_init_struct_1047b0fc(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4,
                 uint32_t param_5);
void init_struct_with_params_1047b146(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void allocate_and_init_struct_1047b184(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void init_struct_with_fixed_size(int param_1,uint32_t param_2,uint32_t param_3,uint32_t param_4);
void copy_block_and_dispatch_or_queue(int param_1,int *param_2,uint32_t param_3,int param_4);
void dispatch_event_handler(void *param_1,void *param_2);
void build_and_send_status_packet_1047b38a(int param_1);
void clear_flag_if_two_checks_pass_1047b49a(int param_1);
void process_event_queue_entry_1047b4d8(int param_1);
void clear_field_if_two_checks_pass_1047b55e(int param_1);
void copy_four_bytes_and_check_state(int param_1, uint32_t);
void clear_field_if_two_checks_pass_1047b606(int param_1);
void clear_field_if_two_checks_pass_1047b648(int param_1);
void clear_flag_if_two_checks_pass_1047b68e(int param_1);
void clear_field_if_two_checks_pass_1047b6d2(int param_1);
void clear_flag_if_two_checks_pass_1047b716(int param_1);
void process_object_state_transition_1047b754(int param_1);
void submit_request_and_handle_result(int param_1);
void register_object_with_callback(int param_1);
void process_object_event_1047b918(int param_1);
void process_object_state_change_1047b99e(int param_1, uint32_t, uint32_t);
void clear_field_on_two_checks(int param_1);
void copy_and_init_struct_block(int param_1);
void init_object_with_flag_and_zero(void *param_1);
void clear_offset_if_predicate_true(void *param_1);
void clear_flag_if_check_passes(int param_1);
void FUN_1047bc36(int param_1);

#endif /* K10D_SETTINGS_CORE_OPS_F_H */
