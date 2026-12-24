/* settings_companion.h - Companion Settings Prototypes
 * Consolidated from 77 single-function .c files in companion/src/999_unassigned/.
 * VA range: 0x0F2000..0x0F4FFF (excluding lens_eeprom).
 */
#ifndef K10D_SETTINGS_COMPANION_H
#define K10D_SETTINGS_COMPANION_H

#include <stdint.h>

void run_sequenced_state_initialization(void);
void update_status_flags_and_counters_a(void);
void dispatch_on_flag_zero_b(void);
void clear_flag_bits_if_condition_met_b(void);
uint32_t compute_clamped_index_b(int param_1);
uint add_byte_offset_by_mode(uint param_1,int param_2);
uint add_signed_offset_by_mode(uint param_1,int param_2);
uint8_t check_and_update_status_flags(void);
void check_timer_state_flags(void);
void clamp_and_store_two_shorts(int param_1);
void clamp_and_store_two_values(int param_1);
void clamp_and_store_two_values_1(int param_1);
int clamp_index_with_overflow_flag(uint param_1);
uint clamp_value_and_set_flag(uint param_1);
int clamp_value_to_range(int param_1);
int clamp_value_with_flags(int param_1);
void clear_and_mask_state_flags(void);
void clear_bit_and_set_flag(void);
void clear_byte_range_at_0x3c390(void);
void clear_flag_bits_if_condition_met(void);
void clear_flag_if_value_4_or_5(void);
void clear_status_flag_bytes(void);
void compute_and_apply_state_params(void);
int compute_clamped_index(uint param_1);
void compute_state_and_update_flags(void);
void configure_two_parameter_state(int param_1,int param_2);
void copy_byte_to_two_globals(void);
void copy_byte_to_two_globals_1(void);
void copy_dat_0003c46c_to_0003c46b(void);
void copy_dat_values_by_mode(void);
void copy_two_shorts_to_globals(int param_1);
void copy_word_to_two_bytes(void);
int dispatch_based_on_flag(int param_1);
uint32_t dispatch_on_flag_zero(uint32_t param_1);
uint32_t dispatch_state_update_by_param(int param_1);
void initialize_512_entry_table(void);
void map_key_state_to_flag(void);
signed char poll_input_and_fill_buffer(byte param_1,uint8_t param_2,volatile uint8_t *param_3,short param_4);
signed char poll_keypad_with_retry(byte param_1,uint8_t param_2);
void process_pending_event_flags(void);
int read_short_from_table(int param_1);
int read_short_from_table_1(int param_1);
int read_short_from_table_2(int param_1);
int read_short_from_table_3(int param_1);
int read_short_from_table_4(int param_1);
void reset_state_flags_and_call_initializers(void);
void run_sequenced_delayed_initialization(void);
void select_and_apply_nibble_pattern(void);
void select_and_store_mode_value(void);
void select_and_store_result(void);
void select_and_store_value(void);
uint32_t select_status_code_by_flags(uint32_t param_1);
uint32_t select_status_code_by_param(int param_1);
uint32_t select_value_by_param_and_flag(int param_1);
signed char send_two_byte_command_with_payload(uint param_1,short param_2,volatile uint8_t *param_3,short param_4);
void set_state_flag_0x40(void);
void set_three_word_pattern(int param_1,uint32_t param_2);
void swap_three_short_values(int param_1);
void toggle_flag_bit_3(void);
void update_flag_bit_from_byte(void);
void update_flag_byte_bits(void);
void update_state_flag_based_on_mode(void);
void update_state_flag_based_on_mode_1(void);
void update_state_flags(void);
void update_state_flags_and_counters(void);
void update_state_variables_on_mode_change(void);
void update_status_flag_bits(void);
void update_status_flags(void);
void update_status_flags_1(void);
uint8_t wait_and_write_byte(uint8_t param_1);
void write_conditional_byte_to_0x89(void);
void write_halfword_to_array(int param_1,uint16_t param_2);
void write_ram_config_bytes(void);
void write_three_words_to_buffer(int param_1);
void write_three_words_to_struct(int param_1);
void write_two_halfwords_to_array(int param_1);
void write_two_words_to_param_offset(int param_1);

#endif /* K10D_SETTINGS_COMPANION_H */
