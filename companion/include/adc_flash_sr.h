/* adc_flash_sr.h - Companion ADC/Flash/SR Prototypes
 * Consolidated from single-function .c files in companion/src/999_unassigned/.
 * VA range: 0x0D8000..0x0DBFFF (W3-S4a).
 */
#ifndef K10D_ADC_FLASH_SR_H
#define K10D_ADC_FLASH_SR_H

#include <stdint.h>

void afs_wait_and_configure_io_pair(void);
int afs_clamp_and_compute_half_sum(short param_1,short param_2,short param_3);
void afs_switch_dispatch_and_write_nibbles(void);
void afs_init_state_and_write_nibbles_4(void);
void afs_init_state_and_write_nibbles_5(void);
void afs_check_flag_and_build_status_word(void);
void afs_set_ram_flags_and_update_bits(void);
void afs_configure_regs_and_transform_blocks(void);
void afs_write_masked_field_and_call(void);
void afs_dispatch_transition_and_clear_flag(void);
void afs_process_status_and_clear_flag(void);
uint32_t afs_clear_flag_and_set_status_bits(void);
void afs_dispatch_status_and_write_nibbles(void);
void afs_poll_average_and_transform_blocks(void);
void afs_update_pid_loops_and_store(void);
void afs_init_state_and_write_nibbles(void);
void afs_read_ps_and_dispatch_on_flag(void);
void afs_exchange_ps_bytes(void);
void afs_toggle_ram_bit_and_dispatch(void);
void afs_init_state_and_exchange_ps(void);
void afs_init_state_and_write_nibbles_2(void);
void afs_init_state_and_write_nibbles_3(void);
uint16_t afs_accumulate_range_masked_values(short param_1,int param_2,short param_3,short param_4,ushort param_5,short param_6);
uint afs_average_four_reads(void);
void afs_build_control_word_and_wait(void);
void afs_build_status_word_and_dispatch(void);
void afs_call_e31d6_with_masked_dat(void);
void afs_call_if_flag_0x12_set(void);
uint32_t afs_check_flag_and_call_helper(void);
void afs_check_state_and_call_subroutine(void);
void afs_clamp_and_load_table_value(void);
int afs_clamp_value_to_range(int param_1,int param_2,int param_3);
uint32_t afs_clear_bit7_and_call_helper(void);
void afs_clear_byte_array_if_flag_unset(void);
uint32_t afs_clear_flag_and_reset_state(void);
void afs_clear_seven_byte_block(void);
void afs_clear_six_word_globals(void);
void afs_clear_state_block(void);
void afs_clear_state_flags_and_dispatch(void);
void afs_clear_tenth_global_words(void);
int afs_compute_16_byte_deltas(short param_1);
void afs_compute_16_sample_histograms(int param_1,int param_2,short param_3);
int afs_compute_clamped_offset_value(short param_1);
void afs_compute_offset_from_state_flags(int param_1);
uint32_t afs_compute_signed_half_sum(uint param_1,int param_2);
ushort afs_compute_timing_parameters(short param_1);
short afs_compute_weighted_average(int param_1,int param_2,int param_3,int param_4);
void afs_configure_seven_control_registers(void);
void afs_configure_state_and_dispatch(void);
uint afs_count_valid_entries_in_array(int param_1,short param_2,int param_3);
uint afs_dispatch_command_by_index(uint32_t param_1);
void afs_dispatch_event_by_code(void);
void afs_dispatch_mode_transition(void);
void afs_dispatch_mode_transition_sequence(void);
void afs_dispatch_on_byte_value(void);
void afs_dispatch_sequential_subroutines(void);
void afs_dispatch_state_transition(void);
ushort afs_find_max_active_bit_value(int param_1,int param_2);
ushort afs_find_min_valid_byte(int param_1);
void afs_initialize_interrupt_context(void);
void afs_initialize_system_state(void);
void afs_initialize_three_byte_state(void);
void afs_load_and_copy_16_word_table(void);
void afs_map_byte_to_three_level_code(void);
uint32_t afs_poll_until_flag_or_timeout(void);
void afs_process_camera_state_flags(void);
void afs_process_key_event(void);
void afs_process_two_buffer_sequence(int param_1,int param_2);
signed char afs_read_and_classify_two_samples(void);
void afs_repeat_two_byte_sequence_ten_times(void);
void afs_reset_and_update_status_flags(void);
uint32_t afs_return_r7_passthrough(uint32_t param_x0, uint32_t param_x1, uint32_t param_x2, uint32_t param_x3);
void afs_rotate_low_nibble_of_dat_0003c217(void);
void afs_rotate_low_nibble_of_dat_0003c217_1(void);
void afs_select_entry_by_threshold(int param_1);
uint16_t afs_select_top_three_values(int param_1,int param_2,int param_3);
uint32_t afs_set_flag_and_call_helper(void);
uint32_t afs_set_flag_and_call_helper_1(void);
void afs_set_flag_bit3_clear_counter(void);
void afs_set_flag_bits_and_clear_counters(void);
void afs_set_low_seven_bits_of_0x400(void);
void afs_set_ram_flag_bits(void);
void afs_shift_and_call_two_routines(void);
void afs_store_four_bytes_to_dat_block(uint8_t param_1,uint8_t param_2,uint8_t param_3,uint8_t param_4,
                 short param_5);
bool afs_toggle_bit7_and_check_state(void);
void afs_toggle_bit_18_in_dat_00000061(void);
void afs_toggle_ram0_bit1_with_calls(void);
byte afs_update_state_flag_and_dispatch(void);
void afs_update_status_flags_and_value(void);
void afs_update_two_axis_pid_loops(void);
void afs_wait_and_set_status_flags(void);
void afs_wait_and_set_status_flags_1(void);
void afs_wait_and_set_status_flags_2(void);
void afs_wait_and_set_status_flags_3(void);
void afs_wait_and_set_status_flags_4(void);
void afs_wait_and_set_status_flags_5(void);
void afs_wait_and_toggle_status_flags(void);
void afs_wait_for_flag_and_set_bits(void);
void afs_wait_for_two_flags_and_clear_bit(void);
void afs_write_initial_state_to_dat_block(void);
void afs_write_two_nibble_values(void);

#endif /* K10D_ADC_FLASH_SR_H */
