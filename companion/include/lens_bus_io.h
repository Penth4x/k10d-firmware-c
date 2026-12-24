/* lens_bus_io.h - Companion Lens Bus IO Prototypes
 * Consolidated from 44 single-function .c files in companion/src/999_unassigned/.
 * VA range: 0x0EE000..0x0EFFFF.
 * Bit-banged Port 0/1/4/5/A protocol + PPG/FRT helpers.
 */
#ifndef K10D_LENS_BUS_IO_H
#define K10D_LENS_BUS_IO_H

#include <stdint.h>

void adjust_value_by_flag_bits(void);
void blink_status_flags(void);
void copy_two_globals_and_set_flag(void);
void decrement_timer_and_update_state(void);
void increment_and_clear_flag(void);
void increment_counter_and_toggle_flags(void);
void increment_counter_and_update_registers(void);
void initialize_state_flags_and_counters(void);
uint32_t lbus_check_exit_condition(uint param_1);
void lbus_dispatch_on_state_flag(void);
void lbus_fn_ef82(void);
void lbus_poll_and_dispatch_a(void);
void lbus_poll_and_dispatch_b(void);
void lbus_toggle_bit_flags_and_wait(void);
void lbus_toggle_bit_wait_flag_a(void);
void lbus_toggle_bit_wait_flag_b(void);
void lbus_toggle_bit_wait_flag_c(void);
void lbus_toggle_bit_wait_flag_d(void);
void lbus_toggle_bit_wait_flag_e(void);
void lbus_toggle_bit_wait_flag_f(void);
void lbus_toggle_status_bits_flags_a(void);
void lbus_toggle_status_bits_flags_b(void);
void lbus_toggle_status_bits_flags_c(void);
void lbus_toggle_status_bits_flags_d(void);
void lbus_toggle_status_bits_flags_e(void);
void lbus_toggle_status_bits_flags_f(void);
void lbus_toggle_status_bits_flags_g(void);
void lbus_update_state_and_wait(void);
void lbus_update_timer_state_flags(void);
uint32_t poll_status_flag_with_timeout(void);
void process_state_machine(void);
uint32_t run_gated_state_loop(void);
void set_flag_from_byte_state(uint16_t *param_1);
void set_flag_if_conditions_met(ushort *param_1);
void toggle_bit_7_and_wait(void);
void toggle_status_flags_based_on_read(void);
void toggle_status_flags_with_delays(void);
void toggle_two_register_states(void);
void wait_for_bit2_toggle(void);
void wait_for_bit4_toggle(void);
void wait_for_bit_toggle(void);
void wait_for_bit_toggle_sequence(void);
void wait_for_flag_transition(void);
void wait_for_status_flag(void);

#endif /* K10D_LENS_BUS_IO_H */
