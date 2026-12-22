#ifndef K10D_SRAM_PARAM_MANAGER_OPS_H
#define K10D_SRAM_PARAM_MANAGER_OPS_H

#include "frv_intrinsics.h"

#include <stdbool.h>
#include <stdint.h>

/*
 * SramParamManagerOps (134 flat C SRAM parameter manager helpers).
 * Consolidated from cpu/src/001_sram_param_manager/. Clears the entire directory.
 */

int sram_FUN_100f04fc(void);
int sram_FUN_100f065e(int param_1,uint32_t param_2);
uint32_t sram_FUN_100f06b2(int param_1,int param_2,uint param_3);
bool sram_FUN_100f06d6(uint32_t param_1);
uint32_t sram_FUN_100f06f6(int param_1,int param_2,uint param_3);
void sram_FUN_100f0742(void);
void sram_FUN_100f074e(uint16_t *param_1);
void sram_FUN_100f0770(uint16_t *param_1,uint16_t param_2);
uint32_t sram_FUN_100f078c(volatile ushort *param_1,ushort param_2);
uint16_t sram_FUN_100f07dc(void);
uint32_t sram_calculate_exposure_time_us(uint16_t *param_1);
void sram_call_four_init_helpers(void);
void sram_call_function_pointer_and_delay(int handler_flag);
void sram_call_handler_with_two_state_toggles(uint32_t handler_arg);
void sram_call_helper_with_0x80(void);
void sram_call_helper_with_256(void);
uint32_t sram_call_helper_with_zero_arg_100f19a0(void);
uint32_t sram_call_subroutine_twelve_times(void);
void sram_call_two_helpers_with_one(void);
void sram_call_two_init_helpers_100f1800(void);
void sram_call_two_init_helpers_100f180e(void);
void sram_call_two_init_helpers_100f181c(void);
void sram_call_two_init_helpers_100f182a(void);
void sram_call_two_init_helpers_100f1838(void);
void sram_call_two_init_routines_100f1846(void);
uint32_t sram_check_and_apply_param_if_idle(uint32_t event_id, uint32_t unused_param, uint32_t fill_word);
uint32_t sram_check_and_clear_error_flags(int clear_flag);
uint32_t sram_check_and_init_state_flag(void);
uint32_t sram_check_and_init_subsystem(void);
bool sram_check_bit0_of_dat_800482f0(void);
bool sram_check_bit3_after_call(void);
bool sram_check_bit6_after_call(void);
uint32_t sram_check_five_conditions(void);
uint32_t sram_check_sram_block_magic(int param_1);
uint32_t sram_check_status_bit_condition(uint status_mask);
uint32_t sram_check_status_flag_once(void);
bool sram_check_status_is_zero_100f0b4e(void);
uint32_t sram_check_status_then_get_value(void);
uint32_t sram_check_then_fetch_value(void);
uint32_t sram_check_two_calls_for_error(void);
uint32_t sram_check_two_conditions_sequentially(void);
uint32_t sram_check_two_status_flags(uint flag_mask);
void sram_clear_two_bitmasks(ushort mask_a, ushort mask_b);
void sram_copy_1096_bytes_to_sram(void);
void sram_copy_128_bytes(int param_1,int param_2);
void sram_disp_cfg_40080000(void);
void sram_dispatch_aligned_or_copy(uint param_1);
void sram_dispatch_event_with_retry(uint event_code, uint reg_value);
void sram_dispatch_nine_bit_flags(uint flags);
void sram_empty_stub_100f0086(void);
uint32_t sram_empty_stub_100f0f1a(uint32_t param_1);
void sram_fill_buffer_with_repeated_word(uint dest_addr);
void sram_fill_four_word_array(uint32_t *dest);
void sram_find_first_divisor_threshold(void);
uint32_t sram_get_sram_field_at_offset_0x20(void);
uint32_t sram_get_sram_field_at_offset_0x24(void);
uint32_t sram_get_value_from_struct_by_index(int index);
void sram_infinite_loop_100f031c(void);
void sram_infinite_loop_100f1cb0(void);
void sram_init_p67_base_and_vectors(void);
uint32_t sram_init_state_and_wait_for_ready(void);
uint32_t sram_init_subsystem_and_enter_loop(void);
void sram_initialize_6b000000_block(void);
void sram_initialize_control_block(uint32_t param_1);
void sram_initialize_four_config_blocks(void);
void sram_initialize_four_dat_globals(void);
void sram_initialize_peripheral_register_block(void);
void sram_initialize_subsystem_modules(void);
void sram_invoke_function_pointer(uint32_t unused);
uint32_t sram_loop_call_helper_with_offset(uint start_index, uint count, int base_offset, uint *out_ptr);
int sram_poll_status_and_dispatch(ushort *state_out);
uint32_t sram_poll_status_until_bit5_set(void);
uint32_t sram_poll_status_until_bit_set(void);
uint32_t sram_poll_status_with_retry_100f142a(void);
uint32_t sram_poll_status_word_twice(void);
uint8_t sram_read_byte_at_offset_0x2f(void);
uint16_t sram_read_word_at_dat_offset_100f1f66(void);
uint16_t sram_read_word_at_dat_offset_100f1f90(void);
uint16_t sram_read_word_at_dat_offset_100f1f9e(void);
uint16_t sram_read_word_at_dat_offset_100f1fc8(void);
uint32_t sram_retry_acquire_resource_0x209(void);
uint32_t sram_retry_acquire_resource_0x31a(void);
uint32_t sram_retry_single_operation_with_status_check(void);
uint32_t sram_run_nine_step_init_sequence(void);
uint32_t sram_run_sequential_init_checks(void);
void sram_select_divisor_for_limit(int limit);
void sram_set_bit1_in_dat_800482d4_100f1d98(byte flag);
void sram_set_bit1_in_dat_800482d4_100f1eec(int set_flag);
void sram_set_bit_2_in_dat_800482d4_100f1d40(ushort bit2_enable);
void sram_set_bit_2_in_dat_800482d4_100f1ec6(int set_bit);
void sram_set_bit_in_dat_800482d4_100f1d5e(byte bit_value);
void sram_set_bit_in_dat_800482d4_100f1dce(ushort bit0);
void sram_set_bit_in_dat_800482d4_100f1eaa(byte flag_value);
void sram_set_bits_1_to_3_of_byte(byte param_1);
void sram_set_error_flag_and_halt(int ack_count);
void sram_set_flag_and_call_helper_100f09ba(void);
void sram_set_flag_and_halt(int ack_count);
void sram_set_flag_from_state_bit(void);
void sram_set_high_byte_of_word(short high_byte);
void sram_set_low_nibble_of_byte(byte low_nibble);
void sram_set_status_code_based_on_checks(int enable_status_check);
void sram_set_two_register_bits(ushort mask_a, ushort mask_b);
void sram_store_halfword_at_dat_offset(uint16_t value);
uint32_t sram_store_two_values_from_helper(void);
void sram_store_value_at_dat_800482d4_offset_0x34(uint16_t value);
void sram_store_value_at_dat_offset_100f1f2e(uint16_t value);
void sram_store_value_at_dat_offset_100f1f4a(uint16_t value);
void sram_store_value_at_dat_offset_100f1f58(uint16_t event_code);
void sram_store_value_at_dat_offset_8(uint32_t value);
void sram_store_word_at_dat_offset_100f1f82(uint16_t value);
void sram_store_word_at_dat_offset_100f1fba(uint16_t value);
bool sram_test_bit_10_of_dat_800482d4(void);
bool sram_test_bit_13_of_dat_800482d4(void);
bool sram_test_bit_16_of_status_word(void);
bool sram_test_bit_1_of_dat_800482d4(void);
bool sram_test_bit_1_of_dat_800482d4_2c(void);
bool sram_test_bit_in_dat_800482d4(void);
void sram_toggle_two_subsystems_on_param(int enable);
void sram_update_16bit_counter_field(void);
uint32_t sram_validate_index_against_limit(uint start_index, uint count, int base_offset, uint *out_ptr);
uint32_t sram_wait_for_bit16_clear(void);
uint32_t sram_wait_for_event_0x61a_once(uint32_t store_value);
uint32_t sram_wait_for_event_and_acknowledge(int event_id);
uint32_t sram_wait_for_event_then_cleanup(void);
uint32_t sram_wait_for_event_with_retry(uint32_t event_value);
uint32_t sram_wait_for_flag_with_timeout_100f0e2c(void);
uint32_t sram_write_buffer_in_chunks_100f0a94(int param_1,int param_2);
void sram_write_byte_and_call_helper_100f098c(void);
void sram_write_byte_and_call_helper_100f09a6(void);
void sram_write_byte_to_dat_50000106(void);
void sram_write_e0_to_50000106_and_call_helper(void);
void sram_write_initial_config_values(void);
void sram_write_three_config_bytes_and_call_helper(void);
void sram_write_three_mmio_registers_100f039a(void);

#endif /* K10D_SRAM_PARAM_MANAGER_OPS_H */