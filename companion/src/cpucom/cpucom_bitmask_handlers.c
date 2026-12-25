/* cpucom_bitmask_handlers.c - Companion CPUCOM Bitmask Event Handlers (TBL_000fc7b8 + TBL_000fc7f8)
 * Consolidated from 25 handlers (16 from TBL_000fc7b8, 9 from TBL_000fc7f8).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "cpucom_companion.h"

/* @k10d no_flag @ 0x000efa86
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void no_flag(void)
{
  decrement_timer_and_update_state();
  return;
}

/* @k10d evt_3c339_set_bit_1_and_5_in_three_flags @ 0x000f1030
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c339_set_bit_1_and_5_in_three_flags(void)
{
  if ((IO8(0x3c339) & 1) != 0) {
    afs_set_bit_1_and_5_in_three_flags();
    IO8(0x3c339) = IO8(0x3c339) & 0xfe;
    cc_toggle_bit_and_dispatch_aj();
  }
  return;
}

/* @k10d evt_3c339_b2_dispatch_subcall @ 0x000f1056
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c339_b2_dispatch_subcall(void)
{
  if ((IO8(0x3c339) & 2) != 0) {
    afs_dispatch_three_subcalls((int)IO16(0x3c81a),(int)IO16(0x3c81c),(int)IO16(0x3c81e));
    IO8(0x3c339) = IO8(0x3c339) & 0xfd;
    cc_call_single_argument_function_2();
  }
  return;
}

/* @k10d evt_3c339_b3_dispatch_three_subcalls @ 0x000f1094
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c339_b3_dispatch_three_subcalls(void)
{
  if ((IO8(0x3c339) & 4) != 0) {
    afs_dispatch_three_subcalls(0,0,0);
    IO8(0x3c339) = IO8(0x3c339) & 0xfb;
    cc_toggle_bit_and_dispatch_ak();
  }
  return;
}

/* @k10d evt_3c339_b4_call_single_argument_function @ 0x000f10c0
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c339_b4_call_single_argument_function(void)
{
  if ((IO8(0x3c339) & 8) != 0) {
    afs_update_bitmask_and_notify();
    IO8(0x3c339) = IO8(0x3c339) & 0xf7;
    cc_call_single_argument_function_3();
  }
  return;
}

/* @k10d evt_3c339_run_two_phase_loop @ 0x000f10e6
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c339_run_two_phase_loop(void)
{
  if ((IO8(0x3c339) & 0x10) != 0) {
    cc_run_two_phase_loop();
    IO8(0x3c339) = IO8(0x3c339) & 0xef;
    cc_toggle_bit_and_dispatch_al();
  }
  return;
}

/* @k10d evt_3c339_execute_sequential_delay_loops @ 0x000f110c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c339_execute_sequential_delay_loops(void)
{
  if ((IO8(0x3c339) & 0x20) != 0) {
    cc_execute_sequential_delay_loops();
    IO8(0x3c339) = IO8(0x3c339) & 0xdf;
    cc_toggle_bit_and_dispatch_am();
  }
  return;
}

/* @k10d evt_3c339_set_bit7_and_notify @ 0x000f1132
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c339_set_bit7_and_notify(void)
{
  if ((IO8(0x3c339) & 0x40) != 0) {
    afs_set_bit7_and_notify();
    IO8(0x3c339) = IO8(0x3c339) & 0xbf;
    cc_toggle_bit_and_dispatch_an();
  }
  return;
}

/* @k10d evt_3c339_clear_bit7_and_notify @ 0x000f1158
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c339_clear_bit7_and_notify(void)
{
  if ((IO8(0x3c339) & 0x80) != 0) {
    afs_clear_bit7_and_notify();
    IO8(0x3c339) = IO8(0x3c339) & 0x7f;
    cc_call_single_argument_helper();
  }
  return;
}

/* @k10d evt_3c338_iterate_over_counted_items @ 0x000f117e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c338_iterate_over_counted_items(void)
{
  if ((BITS8(0x3c338).b0 != 0)) {
    cc_iterate_over_counted_items();
    IO8(0x3c338) = IO8(0x3c338) & 0xfe;
    cc_toggle_bit_and_dispatch_ao();
  }
  return;
}

/* @k10d evt_3c338_b1_iterate_counted_items @ 0x000f119e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c338_b1_iterate_counted_items(void)
{
  if ((BITS8(0x3c338).b1 != 0)) {
    cc_afs_step_position_with_table();
    IO8(0x3c338) = IO8(0x3c338) & 0xfd;
    cc_toggle_bit_and_dispatch_ap();
  }
  return;
}

/* @k10d evt_3c338_b2_dispatch_pair_subcalls @ 0x000f11be
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c338_b2_dispatch_pair_subcalls(void)
{
  if ((BITS8(0x3c338).b2 != 0)) {
    cc_afs_step_position_clear_state();
    IO8(0x3c338) = IO8(0x3c338) & 0xfb;
    cc_toggle_bit_and_dispatch_aq();
  }
  return;
}

/* @k10d evt_3c338_clear_state_block @ 0x000f11de
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c338_clear_state_block(void)
{
  if ((BITS8(0x3c338).b3 != 0)) {
    afs_clear_state_block();
    IO8(0x3c338) = IO8(0x3c338) & 0xf7;
    cc_toggle_bit_and_dispatch_ar();
  }
  return;
}

/* @k10d evt_3c338_b4_clear_six_word_globals @ 0x000f11fe
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c338_b4_clear_six_word_globals(void)
{
  if ((BITS8(0x3c338).b4 != 0)) {
    afs_clear_six_word_globals();
    IO8(0x3c338) = IO8(0x3c338) & 0xef;
    cc_toggle_bit_and_dispatch_as();
  }
  return;
}

/* @k10d evt_3c338_b5_compute_position_deltas @ 0x000f121e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c338_b5_compute_position_deltas(void)
{
  int iVar1;
  
  if ((BITS8(0x3c338).b5 != 0)) {
    iVar1 = 0;
    do {
      cc_wait_for_mode_flag_and_toggle(1);
      afs_compute_position_deltas();
      write_two_words_to_param_offset(iVar1);
      iVar1 = (int)(short)((short)iVar1 + 1);
    } while (iVar1 < 0x400);
    IO8(0x3c338) = IO8(0x3c338) & 0xdf;
    cc_toggle_bit_and_dispatch_at();
  }
  return;
}

/* @k10d evt_3c338_b6_dispatch_triple_subcalls @ 0x000f125c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c338_b6_dispatch_triple_subcalls(void)
{
  if ((BITS8(0x3c338).b6 != 0)) {
    cc_afs_run_pid_loop();
    IO8(0x3c338) = IO8(0x3c338) & 0xbf;
    cc_toggle_bit_and_dispatch_au();
  }
  return;
}

/* @k10d evt_3c33d_compute_position_deltas @ 0x000f129c
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c33d_compute_position_deltas(void)
{
  if ((IO8(0x3c33d) & 1) != 0) {
    afs_compute_position_deltas();
    IO8(0x3c33d) = IO8(0x3c33d) & 0xfe;
    cc_call_d5afc_with_0xd0();
  }
  return;
}

/* @k10d evt_3c33d_b5_compute_position_deltas @ 0x000f12c2
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c33d_b5_compute_position_deltas(void)
{
  if ((IO8(0x3c33d) & 2) != 0) {
    afs_update_pid_loops_and_store();
    IO8(0x3c33d) = IO8(0x3c33d) & 0xfd;
    cc_toggle_bit_and_dispatch_bg();
  }
  return;
}

/* @k10d evt_3c33d_clamp_accumulated_values @ 0x000f12e8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c33d_clamp_accumulated_values(void)
{
  if ((IO8(0x3c33d) & 4) != 0) {
    afs_clamp_accumulated_values();
    IO8(0x3c33d) = IO8(0x3c33d) & 0xfb;
    cc_toggle_bit_and_dispatch_bh();
  }
  return;
}

/* @k10d evt_3c33d_update_two_offset_values @ 0x000f130e
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c33d_update_two_offset_values(void)
{
  if ((IO8(0x3c33d) & 8) != 0) {
    afs_update_two_offset_values();
    IO8(0x3c33d) = IO8(0x3c33d) & 0xf7;
    cc_call_single_argument_function_4();
  }
  return;
}

/* @k10d evt_3c33d_compute_scaled_values @ 0x000f1334
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c33d_compute_scaled_values(void)
{
  if ((IO8(0x3c33d) & 0x10) != 0) {
    afs_compute_scaled_values();
    IO8(0x3c33d) = IO8(0x3c33d) & 0xef;
    cc_toggle_bit_and_dispatch_bi();
  }
  return;
}

/* @k10d evt_3c33d_clamp_and_store_short_value @ 0x000f135a
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c33d_clamp_and_store_short_value(void)
{
  if ((IO8(0x3c33d) & 0x20) != 0) {
    afs_clamp_and_store_short_value();
    IO8(0x3c33d) = IO8(0x3c33d) & 0xdf;
    cc_call_single_argument_wrapper_1();
  }
  return;
}

/* @k10d evt_3c33d_initialize_512_entry_table @ 0x000f1380
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c33d_initialize_512_entry_table(void)
{
  if ((IO8(0x3c33d) & 0x40) != 0) {
    if (IO8(0x3c8ab) == '\0') {
      initialize_512_entry_table();
    }
    else if (IO8(0x3c8ab) == '\x01') {
      run_sequenced_delayed_initialization();
    }
    else if (IO8(0x3c8ab) == '\x02') {
      run_sequenced_state_initialization();
    }
    else if (IO8(0x3c8ab) == '\x03') {
      cc_run_timed_flag_toggle_sequence();
    }
    else if (IO8(0x3c8ab) == '\x04') {
      afs_run_four_timed_actuation_loops();
    }
    IO8(0x3c33d) = IO8(0x3c33d) & 0xbf;
    cc_call_d5afc_with_0xd6();
  }
  return;
}

/* @k10d evt_3c33d_b7_clamp_accumulated_values @ 0x000f13e8
 * name: ghidra (handler reached through a stock code-pointer table; function created d349, FixBoundaries.java)
 * @end */
void evt_3c33d_b7_clamp_accumulated_values(void)
{
  if ((IO8(0x3c33d) & 0x80) != 0) {
    IO8(0x3c33d) = IO8(0x3c33d) & 0x7f;
    cc_call_single_argument_function_5();
  }
  return;
}

/* @k10d evt_3c338_b7_clear_flag_call_two_funcs @ 0x000f127c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   If bit 7 of DAT_0003c338 is set, calls cc_afs_step_position_io_read, clears bit 7, then calls
 *   FUN_000d6388.
 * summary:
 *   Checks bit 7 (0x80) of the global DAT_0003c338. When set, it invokes cc_afs_step_position_io_read,
 *   masks off bit 7 from DAT_0003c338, and then invokes FUN_000d6388. No other side effects
 *   are visible in the pseudocode.
 * @end */
void evt_3c338_b7_clear_flag_call_two_funcs(void)

{
  if ((BITS8(0x3c338).b7 != 0)) {
    cc_afs_step_position_io_read();
    IO8(0x3c338) = IO8(0x3c338) & 0x7f;
    cc_toggle_bit_and_dispatch_av();
  }
  return;
}

