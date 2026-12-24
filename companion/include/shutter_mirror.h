/* shutter_mirror.h - Companion Shutter/Mirror Prototypes
 * Consolidated from single-function .c files in companion/src/999_unassigned/.
 * VA range: 0x0CB000..0x0CD7FF (W3-S3a).
 */
#ifndef K10D_SHUTTER_MIRROR_H
#define K10D_SHUTTER_MIRROR_H

#include <stdint.h>

uint32_t sm_advance_state_machine_counter(void);
void sm_call_with_shifted_dat_bit(void);
uint32_t sm_check_and_set_flag_bit2(void);
uint32_t sm_check_buffer_overflow_and_update_flags(void);
uint32_t sm_check_condition_and_dispatch(void);
uint32_t sm_check_condition_flag(void);
void sm_check_flags_and_dispatch(void);
void sm_check_two_flag_conditions(void);
uint32_t sm_clear_and_set_status_flags(int param_1);
void sm_clear_bit1_of_dat_0003ce01(void);
void sm_clear_bit_and_toggle_flag(void);
void sm_clear_bits_and_shift_global(void);
void sm_clear_flag_and_call_helpers(void);
void sm_clear_flag_and_call_helpers_1(void);
uint32_t sm_clear_flag_and_dispatch(void);
void sm_clear_flag_bits_if_condition_met(void);
void sm_clear_flag_if_check_zero(void);
void sm_clear_flags_and_dispatch_status(void);
void sm_clear_status_flag_bits(void);
void sm_compare_four_byte_blocks(void);
uint32_t sm_compute_adjusted_offset(void);
uint sm_compute_adjusted_value(uint param_1);
void sm_compute_and_dispatch_adjusted_value(void);
uint32_t sm_compute_and_dispatch_flag(void);
uint sm_compute_and_store_adjusted_value(void);
void sm_compute_clamped_delta(void);
void sm_compute_clamped_level_and_scaled_byte(void);
ushort sm_compute_clamped_offset_value(void);
void sm_compute_index_with_offset(void);
void sm_compute_index_with_offset_1(void);
uint sm_compute_position_delta(uint param_1);
void sm_dispatch_on_status_byte(void);
bool sm_dispatch_state_change_request(int param_1);
void sm_dispatch_state_machine(void);
void sm_dispatch_state_machine_1(void);
uint32_t sm_dispatch_state_machine_2(int param_1);
int sm_dispatch_state_machine_step(int param_1);
int sm_dispatch_state_transition(void);
void sm_dispatch_state_transition_1(void);
uint32_t sm_dispatch_state_transition_2(void);
int sm_evaluate_state_flag_condition(void);
uint32_t sm_evaluate_state_flags_and_dispatch(void);
int sm_extract_shifted_nibble(void);
void sm_merge_mask_bits_and_notify(uint param_1,int param_2);
int sm_poll_event_and_dispatch(uint32_t param_1,int param_2);
void sm_poll_four_word_sequence(void);
void sm_process_final_state_step(void);
int sm_process_state_event(void);
void sm_process_state_flags_and_dispatch(void);
int sm_process_state_flags_and_dispatch_1(void);
int sm_process_state_machine_event(void);
void sm_process_state_transition(int param_1);
void sm_process_state_transition_flags(void);
void sm_process_transition_flags(void);
void sm_reset_state_and_call_helpers(void);
void sm_reset_two_word_state(void);
void sm_run_event_dispatch_loop(void);
void sm_run_gated_polling_loop(void);
uint sm_scale_by_fixed_point(int param_1);
uint32_t sm_select_state_by_flags(void);
void sm_set_status_flag_and_notify(int param_1);
void sm_update_buffer_state_flags(void);
void sm_update_byte_flags_and_counters(uint16_t param_1);
void sm_update_counter_and_flags(void);
void sm_update_flag_bits_based_on_param(int param_1);
void sm_update_state_counters(void);
int sm_update_state_counters_1(void);
void sm_update_state_flags(int param_1);
void sm_update_state_flags_and_counters(void);
void sm_update_state_flags_and_offset(uint16_t param_1);
int sm_update_state_flags_and_return_code(void);
uint32_t sm_update_state_machine_step(void);
void sm_update_status_flag_bits(void);
void sm_update_status_flag_bits_1(void);
void sm_update_status_flags(int param_1);
void sm_update_status_flags_and_dispatch(void);
void sm_write_hw_ports_and_update_flags(void);

#endif /* K10D_SHUTTER_MIRROR_H */
