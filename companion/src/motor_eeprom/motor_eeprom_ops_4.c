/* motor_eeprom_ops_4.c - Companion Motor/EEPROM Operations Part 4 (0xeb9a4..0xecb0e)
 * Consolidated from 24 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Naming: 'motor'/'eeprom' only in module prefix, functions by concrete action.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d FUN_000eb9a4 @ 0x000eb9a4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_cf_b0(void)

{
  byte bVar1;
  
  BITS8(0xcf).b0 = 0;
  IO16(0xce) = 0;
  IO16(0xc8) = IO16(0x3c1e2);
  IO16(0xce) = 0x412;
  if (IO16(0x3c1e4) == 0) {
    bVar1 = IO8(0x2);
    IO8(0x2) = bVar1 & 0xfe;
  }
  else if ((BITS8(0x3f3e6).b7 == 0)) {
    IO16(0x56) = 0;
    IO16(0x50) = IO16(0x3c1e4);
    IO16(0x56) = 0x802;
    BITS8(0x2).b0 = 0;
    BITS8(0x57).b0 = 1;
    bVar1 = IO8(0x57);
    while ((bVar1 & 4) == 0) {
      bVar1 = IO8(0x57);
    }
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 & 0xfe;
  }
  else {
    if ((uint)IO16(0x3c1e4) * 4 < (uint)IO16(0x3c1e2)) {
      IO16(0xc8) = IO16(0x3c1e2) + IO16(0x3c1e4) * -4;
      bVar1 = IO8(0x2);
      IO8(0x2) = bVar1 & 0xfe;
    }
    if ((uint)IO16(0x3c1e4) * 4 - (uint)IO16(0x3c1e2) == 0) {
      bVar1 = IO8(0x2);
      IO8(0x2) = bVar1 & 0xfc;
    }
    if ((uint)IO16(0x3c1e2) <= (uint)IO16(0x3c1e4) * 4 &&
        (uint)IO16(0x3c1e4) * 4 - (uint)IO16(0x3c1e2) != 0) {
      IO16(0x56) = 0;
      IO16(0x50) = IO16(0x3c1e4) * 4 - IO16(0x3c1e2);
      IO16(0x56) = 0x402;
      BITS8(0x2).b1 = 0;
      BITS8(0x57).b0 = 1;
      bVar1 = IO8(0x57);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x57);
      }
      BITS8(0x57).b0 = 0;
      BITS8(0x2).b0 = 0;
      bVar1 = IO8(0xcf);
      IO8(0xcf) = bVar1 | 4;
    }
  }
  bVar1 = IO8(0xcf);
  if ((bVar1 & 4) == 0) {
    bVar1 = IO8(0xcf);
    IO8(0xcf) = bVar1 | 1;
  }
  if (IO8(0x3c564) < 0x81) {
    IO16(0x56) = 0;
    IO16(0x50) = 40000;
    IO16(0x56) = 0x402;
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 | 1;
  }
  return;
}

/* @k10d poll_flag_and_delay @ 0x000ebac6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Loops checking bit 2 of DAT_000000cf and DAT_00000057, clearing flags and calling a
 *   delay function.
 * summary:
 *   The function enters an infinite loop that first checks if bit 2 of DAT_000000cf is set.
 *   If so, it either clears bit 1 of DAT_00000002 or decrements _DAT_0003c1e0, then clears
 *   bit 2 of DAT_000000cf. It then checks if bit 2 of DAT_00000057 is set or bit 7 of
 *   DAT_00000001 is clear to break the loop. If specific conditions on DAT_0003c396,
 *   DAT_0003f3e1, and DAT_0000004f are met, it clears bit 2 of DAT_0000004f and calls
 *   update_status_flags_and_counters_000de274 with argument 1000. Finally, it clears
 *   DAT_00000056 and bit 2 of DAT_00000057.
 * @end */
void poll_flag_and_delay(void)

{
  byte bVar1;
  
  while( true ) {
    bVar1 = IO8(0xcf);
    if ((bVar1 & 4) != 0) {
      if ((IO16(0x3c1e0) == 0) && ((BITS8(0x3c4de).b0 == 0))) {
        bVar1 = IO8(0x2);
        IO8(0x2) = bVar1 & 0xfd;
      }
      else {
        IO16(0x3c1e0) = IO16(0x3c1e0) + -1;
      }
      bVar1 = IO8(0xcf);
      IO8(0xcf) = bVar1 & 0xfb;
    }
    bVar1 = IO8(0x57);
    if (((bVar1 & 4) != 0) || (bVar1 = IO8(0x1), (bVar1 & 0x80) == 0)) break;
    if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) &&
       (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      afs_update_status_flags_and_counters(1000);
    }
  }
  IO16(0x56) = 0;
  bVar1 = IO8(0x57);
  IO8(0x57) = bVar1 & 0xfb;
  return;
}

/* @k10d process_status_flag_transition @ 0x000ebb46
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks specific status bits and executes a sequence of state updates and function calls
 *   if conditions are met.
 * summary:
 *   The function tests bits in DAT_0003c181 and DAT_0003c588. If the condition is true, it
 *   modifies DAT_0003c00d and DAT_0003c00c, waits on DAT_0000004f with delays via
 *   update_status_flags_and_counters_000de274, and calls several other functions
 *   (busy_wait_on_mode_flag, write_byte_to_ram_and_call_two_routines, etc.) to update
 *   internal state. It also conditionally sets bits in bRam00000000 and DAT_0003c38c based
 *   on DAT_0003c493.
 * @end */
void process_status_flag_transition(void)

{
  byte bVar1;
  
  if (((BITS8(0x3c181).b7 != 0)) || ((BITS8(0x3c588).b6 != 0))) {
    IO16(0x3c010) = IO16(0x3c56e) & 0x3ff;
    BITS8(0x3c00d).b5 = 0;
    if ((IO16(0x3c56e) & 0x8000) != 0) {
      BITS8(0x3c00d).b5 = 1;
    }
    if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      BITS8(0x4f).b2 = 0;
      afs_update_status_flags_and_counters(1000);
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      BITS8(0x4f).b2 = 0;
      afs_update_status_flags_and_counters(1000);
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      afs_update_status_flags_and_counters(1000);
    }
    else {
      cc_wait_for_mode_flag_and_toggle(3);
    }
    IO8(0x3c00c) = 0xf;
    write_byte_to_ram_and_call_two_routines(0xb,0xf);
    call_e30ec_with_e_and_dat_3c010();
    call_e31d6_with_0x1c();
    cc_busy_wait_on_mode_flag(0x168);
    BITS8(0x3c00c).b3 = 0;
    write_masked_field_and_call_two_routines(0xb,IO8(0x3c00c));
    write_masked_field_and_call_two_routines(0x1b,0);
    BITS8(0x0).b6 = 0;
    cc_busy_wait_on_mode_flag(0x14);
    cc_busy_wait_on_mode_flag(0xf);
    cc_busy_wait_on_mode_flag(1);
    if ((IO8(0x3c493) == '\t') && ((IO8(0x3c588) & 0x20) != 0)) {
      BITS8(0x3c00c).b5 = 1;
      me_set_3c00c_b6();
    }
    if (IO8(0x3c493) == '\0') {
      IO8(0x3c38c) = IO8(0x3c38c) | 4;
      cc_busy_wait_on_mode_flag(1);
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 | 0x40;
    }
    else {
      cc_busy_wait_on_mode_flag(1);
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 | 0x40;
    }
  }
  return;
}

/* @k10d wait_for_condition_with_timeout @ 0x000ebcb4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls a status flag in a loop with a decrementing timeout, calling helper functions to
 *   manage state and wait.
 * summary:
 *   The function enters a while loop that continues as long as a counter (_DAT_0003c1e0) is
 *   non-zero and a specific bit in DAT_00000001 is clear. Inside the loop, it calls
 *   check_and_set_flag_if_conditions_met and checks if the result is not 1. It then
 *   decrements the counter and waits for a bit in DAT_000000cf to be set. During this wait,
 *   if certain conditions on DAT_0003c396, DAT_0003f3e1, and DAT_0000004f are met, it
 *   clears a bit in DAT_0000004f and calls afs_update_status_flags_and_counters(1000).
 *   After the inner wait, it clears a bit in DAT_000000cf and calls dispatch_key_event.
 *   Finally, it calls handle_status_flag_transition and clears a bit in DAT_00000002.
 * @end */
void wait_for_condition_with_timeout(void)

{
  byte bVar1;
  int iVar2;
  
  while (((IO16(0x3c1e0) != 0 && (bVar1 = IO8(0x1), (bVar1 & 4) == 0)) &&
         (iVar2 = check_and_set_flag_if_conditions_met(), iVar2 != 1))) {
    IO16(0x3c1e0) = IO16(0x3c1e0) + -1;
    bVar1 = IO8(0xcf);
    while ((bVar1 & 4) == 0) {
      if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) &&
         (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
        bVar1 = IO8(0x4f);
        IO8(0x4f) = bVar1 & 0xfb;
        afs_update_status_flags_and_counters(1000);
      }
      bVar1 = IO8(0xcf);
    }
    bVar1 = IO8(0xcf);
    IO8(0xcf) = bVar1 & 0xfb;
    dispatch_key_event(0x70,(uint32_t)&DAT_0003c12d);
  }
  handle_status_flag_transition();
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0xfd;
  return;
}

/* @k10d branch_on_two_flag_bits @ 0x000ebd3a
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Selects between two callees based on bit 2 of DAT_0003c4d6 and bit 6 of DAT_0003c022.
 * summary:
 *   Checks whether bit 2 of DAT_0003c4d6 is clear or bit 6 of DAT_0003c022 is clear; if
 *   either condition holds it calls poll_event_loop_until_exit, otherwise it calls
 *   poll_input_and_timeout_loop. No other side effects are visible in the pseudocode. The
 *   roles of the two callees and the two DAT globals are unknown.
 * @end */
void branch_on_two_flag_bits(void)

{
  if (((BITS8(0x3c4d6).b2 == 0)) || ((BITS8(0x3c022).b6 == 0))) {
    poll_event_loop_until_exit();
  }
  else {
    poll_input_and_timeout_loop();
  }
  return;
}

/* @k10d poll_input_and_timeout_loop @ 0x000ebd56
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Continuously polls input status and timeout counters until a termination condition is
 *   met.
 * summary:
 *   The function executes an infinite loop that checks various global flags and calls
 *   helper functions to poll state. It manages a counter (cVar2) that increments on
 *   successful polls and triggers an exit sequence (calling handle_status_flag_transition
 *   and clearing bit 2 of DAT_00000002) when specific conditions are met, such as a timeout
 *   or a count reaching 10. It also handles a 1000ms delay via
 *   update_status_flags_and_counters_000de274 under certain flag conditions.
 * @end */
void poll_input_and_timeout_loop(void)

{
  byte bVar1;
  int iVar2;
  signed char cVar3;
  
  initialize_state_flags();
  cVar3 = '\0';
  do {
    bVar1 = IO8(0x1);
    if (((bVar1 & 4) != 0) || (iVar2 = check_and_set_flag_if_conditions_met(), iVar2 == 1)) {
      handle_status_flag_transition();
      bVar1 = IO8(0x2);
      IO8(0x2) = bVar1 & 0xfd;
      return;
    }
    if (0x4ce < IO16(0x3c1e8)) {
      iVar2 = me_set_3c1ea_b0();
      if (iVar2 == 1) {
        cVar3 = cVar3 + '\x01';
        if (cVar3 == '\n') {
          handle_status_flag_transition();
          bVar1 = IO8(0x2);
          IO8(0x2) = bVar1 & 0xfd;
          return;
        }
      }
      else {
        cVar3 = '\0';
      }
    }
    if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) &&
       (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      afs_update_status_flags_and_counters(1000);
    }
    bVar1 = IO8(0xef);
    if ((bVar1 & 0x40) != 0) {
      IO8(0xd7) = 0x13;
      IO16(0xd4) = 0;
      IO8(0x3c206) = IO8(0x3c206) + -1;
      if (IO16(0x3c1e8) != 0xffff) {
        IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
      }
      if (IO8(0x3c206) == 0xff) {
        IO8(0x3c206) = '\0';
      }
      if (((IO8(0x3c206) == '\0') && (bVar1 = IO8(0x1), (bVar1 & 2) != 0)) &&
         (bVar1 = IO8(0x1), (bVar1 & 1) != 0)) {
        handle_status_flag_transition();
        bVar1 = IO8(0x2);
        IO8(0x2) = bVar1 & 0xfd;
        return;
      }
      IO16(0xee) = 1;
      IO16(0xe6) = 0x1964;
      IO8(0xd7) = 3;
    }
    bVar1 = IO8(0x1);
    if ((bVar1 & 0x10) == 0) {
      cc_busy_wait_on_mode_flag(500);
      bVar1 = IO8(0x1);
      if ((bVar1 & 0x10) == 0) {
        initialize_state_flags();
      }
    }
  } while( true );
}

/* @k10d poll_event_loop_until_exit @ 0x000ebe76
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Continuously polls status flags and calls handlers until an exit condition is met.
 * summary:
 *   The function runs an infinite loop that waits for a bit in DAT_000000cf to be set.
 *   Inside the loop, it calls dispatch_key_event and checks various status bits in
 *   DAT_00000001, DAT_0003c038, and DAT_0003c000. If specific conditions are met, it calls
 *   handle_status_flag_transition, clears bits in DAT_00000002 and DAT_0003c330, and
 *   returns. It also tracks a counter in _DAT_0003c1e8 and calls FUN_000eca86 if the
 *   counter exceeds 0x800.
 * @end */
void poll_event_loop_until_exit(void)

{
  byte bVar1;
  int iVar2;
  signed char cVar3;
  
  cVar3 = '\0';
  do {
    bVar1 = IO8(0xcf);
    while ((bVar1 & 4) == 0) {
      if ((((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) &&
         (bVar1 = IO8(0x4f), (bVar1 & 4) != 0)) {
        bVar1 = IO8(0x4f);
        IO8(0x4f) = bVar1 & 0xfb;
        afs_update_status_flags_and_counters(1000);
      }
      bVar1 = IO8(0xcf);
    }
    BITS8(0xcf).b2 = 0;
    if (IO16(0x3c1e8) != 0xffff) {
      IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
    }
    dispatch_key_event(0x70,(uint32_t)&DAT_0003c12d);
    if ((BITS8(0x3c038).b5 == 0)) {
      bVar1 = IO8(0x1);
      if (((bVar1 & 4) != 0) ||
         ((((bVar1 = IO8(0x1), (bVar1 & 2) != 0 && (bVar1 = IO8(0x1), (bVar1 & 1) != 0)) &&
           ((IO8(0x3c330) & 0x20) == 0)) || (iVar2 = check_and_set_flag_if_conditions_met(), iVar2 == 1)))) {
        handle_status_flag_transition();
        bVar1 = IO8(0x2);
        IO8(0x2) = bVar1 & 0xfd;
        IO8(0x3c330) = IO8(0x3c330) & 0xdf;
        return;
      }
    }
    else {
      bVar1 = IO8(0x1);
      if ((((bVar1 & 4) != 0) || (iVar2 = check_and_set_flag_if_conditions_met(), iVar2 == 1)) || ((BITS8(0x3c000).b2 != 0)))
      {
        handle_status_flag_transition();
        bVar1 = IO8(0x2);
        IO8(0x2) = bVar1 & 0xfd;
        IO8(0x3c330) = IO8(0x3c330) & 0xdf;
        return;
      }
    }
    if (0x800 < IO16(0x3c1e8)) {
      iVar2 = me_set_3c1ea_b0();
      if (iVar2 == 1) {
        cVar3 = cVar3 + '\x01';
        if (cVar3 == '\n') {
          handle_status_flag_transition();
          bVar1 = IO8(0x2);
          IO8(0x2) = bVar1 & 0xfd;
          IO8(0x3c330) = IO8(0x3c330) & 0xdf;
          return;
        }
      }
      else {
        cVar3 = '\0';
      }
    }
  } while( true );
}

/* @k10d FUN_000ebf80 @ 0x000ebf80
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_write_3c579(void)

{
  update_timer_counter_state();
  if (((IO8(0x3c579) == '\0') && ((IO8(0x3c1eb) & 0x10) == 0)) && (IO8(0x3c1f6) == '\x01')) {
    set_bit5_in_global_flag();
    IO8(0x3c1eb) = IO8(0x3c1eb) | 0x10;
  }
  return;
}

/* @k10d wait_and_clear_flag_bit2 @ 0x000ebfba
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Polls DAT_0000004f bit 2, clears it, and calls delay routines based on state flags.
 * summary:
 *   The function checks two sets of conditions on DAT_0003c492 and DAT_0003c58b. If met, it
 *   calls FUN_000dab0e, then waits for bit 2 of DAT_0000004f to be set, clears it, and
 *   calls afs_update_status_flags_and_counters(1000) and busy_wait_on_mode_flag with
 *   varying delays. The second block also writes to DAT_00000050, DAT_00000056, and
 *   DAT_00000057 before the delay calls.
 * @end */
void wait_and_clear_flag_bit2(void)

{
  byte bVar1;
  
  if ((IO8(0x3c492) == '\x06') && ((BITS8(0x3c58b).b3 == 0))) {
    afs_exchange_ps_bytes();
    if (((IO8(0x3c396) & 0x10) == 0) && ((BITS8(0x3f3e1).b6 == 0))) {
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      BITS8(0x4f).b2 = 0;
      afs_update_status_flags_and_counters(1000);
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      afs_update_status_flags_and_counters(1000);
      cc_busy_wait_on_mode_flag(800);
    }
    else {
      cc_busy_wait_on_mode_flag(0xaf0);
    }
  }
  if (((IO8(0x3c492) == '\r') || (IO8(0x3c492) == '\x16')) && ((BITS8(0x3c58b).b3 == 0))) {
    afs_exchange_ps_bytes();
    if (((IO8(0x3c396) & 0x10) == 0) && ((BITS8(0x3f3e1).b6 == 0))) {
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      BITS8(0x4f).b2 = 0;
      IO16(0x56) = 0;
      IO16(0x50) = 2000;
      IO16(0x56) = 0x418;
      BITS8(0x57).b1 = 1;
      bVar1 = IO8(0x57);
      IO8(0x57) = bVar1 | 1;
      __EI();
      afs_update_status_flags_and_counters(1000);
      cc_busy_wait_on_mode_flag(IO16(0x3c19c) + 1000);
      IO16(0x56) = 0;
    }
    else {
      cc_busy_wait_on_mode_flag(IO16(0x3c19c) + 3000);
    }
  }
  return;
}

/* @k10d dispatch_on_state_flags_000ec0d6 @ 0x000ec0d6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a state byte and conditionally calls one of three sub-functions based on flag
 *   bits.
 * summary:
 *   The function first checks if DAT_0003c46d is 1, 3, or 9. If so, it calls
 *   copy_global_and_call_helper. It then branches on bit 0 of DAT_0003c036 and various bits
 *   of DAT_0003c58b to either call execute_gated_state_sequence or FUN_000ec14a. The
 *   specific roles of the DAT globals and callees are unknown.
 * @end */
void me_write_3c46d(void)

{
  if (((IO8(0x3c46d) == '\x01') || (IO8(0x3c46d) == '\x03')) || (IO8(0x3c46d) == '\t')) {
    copy_global_and_call_helper();
    if ((BITS8(0x3c036).b0 == 0)) {
      if ((IO8(0x3c58b) & 0x40) == 0) {
        if ((((IO8(0x3c58b) & 2) != 0) && (IO8(0x3c564) < 0x81)) && ((IO8(0x3c58b) & 8) == 0)) {
          execute_gated_state_sequence();
        }
      }
      else if ((((BITS8(0x3c589).b0 == 0)) || ((BITS8(0x3c184).b7 == 0))) ||
              ((BITS8(0x3c1ed).b4 == 0))) {
        me_set_0_b4();
      }
    }
    else if (((IO8(0x3c58b) & 2) != 0) && ((IO8(0x3c58b) & 8) == 0)) {
      execute_gated_state_sequence();
    }
  }
  return;
}

/* @k10d FUN_000ec14a @ 0x000ec14a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_0_b4(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = IO8(0x0);
  bVar2 = IO8(0x400);
  IO8(0x400) = bVar2 | 0xf;
  update_ram_byte_bits(0xb);
  IO8(0x0) = bVar1 & 0xf0;
  BITS8(0x0).b4 = 1;
  BITS8(0x0).b6 = 0;
  BITS8(0x0).b2 = 1;
  cc_busy_wait_on_mode_flag(IO8(0x3f3ea));
  BITS8(0x0).b2 = 0;
  BITS8(0x0).b6 = 1;
  BITS8(0x3c1eb).b3 = 1;
  if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
    write_three_bytes_to_low_memory();
    IO8(0xdb) = 0x13;
    IO16(0x3c1e8) = 0;
    do {
      bVar1 = IO8(0x57);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x57);
      }
      bVar1 = IO8(0x57);
      IO8(0x57) = bVar1 & 0xfb;
      afs_initialize_state_block(1000);
      IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
    } while (IO16(0x3c1e8) < 10);
    if ((IO8(0x3c1ed) & 0x10) != 0) {
      IO16(0x3c1e8) = 0;
      do {
        bVar1 = IO8(0x57);
        while ((bVar1 & 4) == 0) {
          bVar1 = IO8(0x57);
        }
        bVar1 = IO8(0x57);
        IO8(0x57) = bVar1 & 0xfb;
        afs_initialize_state_block(1000);
        IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
      } while (IO16(0x3c1e8) < 0x82);
    }
    IO8(0xdb) = 3;
  }
  else {
    cc_wait_for_mode_flag_and_toggle(10);
    if ((IO8(0x3c1ed) & 0x10) != 0) {
      cc_wait_for_mode_flag_and_toggle(0x82);
    }
  }
  wait_for_exit_condition();
  return;
}

/* @k10d execute_gated_state_sequence @ 0x000ec256
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Executes a multi-step sequence of state updates and waits based on specific flag
 *   conditions in DAT_0003c1xx.
 * summary:
 *   The function checks several bit flags in DAT_0003c193, DAT_0003c18f, and DAT_0003c1ed
 *   to determine which branch to execute. It calls various subroutines (FUN_000da752,
 *   call_subroutine_with_mode_delay, etc.) and performs busy-wait loops on DAT_00000057 bit
 *   2, interspersed with calls to initialize_state_block or
 *   update_status_flags_and_counters_000de274. It modifies flags in DAT_0003c180,
 *   DAT_0003c181, and DAT_0003c1eb.
 * @end */
void execute_gated_state_sequence(void)

{
  byte bVar1;
  
  if ((((BITS8(0x3c193).b0 != 0)) && (IO8(0x3c18f) >> 5 != 1)) && ((IO8(0x3c1ed) & 0x10) == 0)) {
    if ((BITS8(0x3c589).b0 == 0)) {
      afs_read_ps_and_dispatch_on_flag();
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        if ((IO8(0x3c1ed) & 0x10) == 0) {
          afs_initialize_state_block(1000);
        }
        else {
          afs_update_status_flags_and_counters(1000);
        }
      }
      cc_call_subroutine_with_mode_delay();
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        if ((IO8(0x3c1ed) & 0x10) == 0) {
          afs_initialize_state_block(1000);
        }
        else {
          afs_update_status_flags_and_counters(1000);
        }
      }
      IO8(0x3c180) = IO8(0x3c180) | 6;
      if ((BITS8(0x3c181).b7 != 0)) {
        IO8(0x3c181) = IO8(0x3c181) & 0x7f;
      }
      afs_dispatch_mode_transition_sequence();
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        IO16(0x3c1e8) = 0;
        do {
          bVar1 = IO8(0x57);
          while ((bVar1 & 4) == 0) {
            bVar1 = IO8(0x57);
          }
          bVar1 = IO8(0x57);
          IO8(0x57) = bVar1 & 0xfb;
          if ((IO8(0x3c1ed) & 0x10) == 0) {
            afs_initialize_state_block(1000);
          }
          else {
            afs_update_status_flags_and_counters(1000);
          }
          IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
        } while (IO16(0x3c1e8) < 10);
      }
      else {
        cc_wait_for_mode_flag_and_toggle(10);
      }
      afs_initialize_interrupt_context();
      if ((BITS8(0x3c181).b6 != 0)) {
        me_read_3c00b_1();
      }
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        IO16(0x3c1e8) = 0;
        do {
          bVar1 = IO8(0x57);
          while ((bVar1 & 4) == 0) {
            bVar1 = IO8(0x57);
          }
          bVar1 = IO8(0x57);
          IO8(0x57) = bVar1 & 0xfb;
          if ((IO8(0x3c1ed) & 0x10) == 0) {
            afs_initialize_state_block(1000);
          }
          else {
            afs_update_status_flags_and_counters(1000);
          }
          IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
        } while (IO16(0x3c1e8) < 10);
      }
      else {
        cc_wait_for_mode_flag_and_toggle(10);
      }
    }
    else if ((BITS8(0x3c184).b7 == 0)) {
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        afs_initialize_state_block(1000);
      }
      afs_init_state_and_write_nibbles();
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        afs_initialize_state_block(1000);
      }
      wait_for_exit_condition();
    }
  }
  if ((IO8(0x3c18f) >> 5 != 1) && ((IO8(0x3c1ed) & 0x10) == 0)) {
    if ((BITS8(0x3c589).b0 == 0)) {
      me_read_3c00b_1();
      if ((BITS8(0x3c181).b6 != 0)) {
        write_masked_field_and_call_two_routines(0xb,7);
      }
      cc_busy_wait_on_mode_flag(0x38);
      write_masked_field_and_call_two_routines(0xb,0xf);
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        IO16(0x3c1e8) = 0;
        do {
          bVar1 = IO8(0x57);
          while ((bVar1 & 4) == 0) {
            bVar1 = IO8(0x57);
          }
          bVar1 = IO8(0x57);
          IO8(0x57) = bVar1 & 0xfb;
          if ((IO8(0x3c1ed) & 0x10) == 0) {
            afs_initialize_state_block(1000);
          }
          else {
            afs_update_status_flags_and_counters(1000);
          }
          IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
        } while (IO16(0x3c1e8) < 10);
      }
      else {
        cc_wait_for_mode_flag_and_toggle(10);
      }
      me_read_3c00b_2();
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        IO16(0x3c1e8) = 0;
        do {
          bVar1 = IO8(0x57);
          while ((bVar1 & 4) == 0) {
            bVar1 = IO8(0x57);
          }
          bVar1 = IO8(0x57);
          IO8(0x57) = bVar1 & 0xfb;
          if ((IO8(0x3c1ed) & 0x10) == 0) {
            afs_initialize_state_block(1000);
          }
          else {
            afs_update_status_flags_and_counters(1000);
          }
          IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
        } while (IO16(0x3c1e8) < 10);
      }
      else {
        cc_wait_for_mode_flag_and_toggle(10);
      }
      write_masked_field_and_call_two_routines(0xb,7);
      wait_for_exit_condition();
    }
    else if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
      IO16(0x3c1e8) = 0;
      do {
        bVar1 = IO8(0x57);
        while ((bVar1 & 4) == 0) {
          bVar1 = IO8(0x57);
        }
        bVar1 = IO8(0x57);
        IO8(0x57) = bVar1 & 0xfb;
        if ((IO8(0x3c1ed) & 0x10) == 0) {
          afs_initialize_state_block(1000);
        }
        else {
          afs_update_status_flags_and_counters(1000);
        }
        IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
      } while (IO16(0x3c1e8) < 10);
    }
    else {
      cc_wait_for_mode_flag_and_toggle(10);
    }
    BITS8(0x3c1eb).b3 = 1;
  }
  return;
}

/* @k10d wait_for_exit_condition @ 0x000ec594
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Loops until a termination flag is set, calling periodic handlers and a timeout routine.
 * summary:
 *   The function initializes a counter and enters an infinite loop. It checks status bits
 *   in DAT_0003c396 and DAT_0003f3e1 to decide between calling
 *   call_subroutine_with_mode_delay or waiting on DAT_00000057 and calling
 *   initialize_state_block/update_status_flags_and_counters_000de274. It increments the
 *   counter each iteration and exits if DAT_00000001 bit 2 is set or if the counter exceeds
 *   0x275, at which point it calls clear_bit_in_dat_0003c00b.
 * @end */
void wait_for_exit_condition(void)

{
  byte bVar1;
  
  IO16(0x3c1e8) = 0;
  while( true ) {
    if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
      bVar1 = IO8(0x57);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x57);
      }
      bVar1 = IO8(0x57);
      IO8(0x57) = bVar1 & 0xfb;
      if ((BITS8(0x3c1ed).b4 == 0)) {
        if (IO16(0x3c1e8) == 0x275) {
          set_two_byte_state_flags();
        }
        afs_initialize_state_block(1000);
      }
      else {
        afs_update_status_flags_and_counters(1000);
      }
    }
    else {
      cc_call_subroutine_with_mode_delay();
    }
    bVar1 = IO8(0x1);
    if ((bVar1 & 4) != 0) break;
    IO16(0x3c1e8) = IO16(0x3c1e8) + 1;
    if (0x275 < IO16(0x3c1e8)) {
LAB_000ec61c:
      me_read_3c00b_2();
      return;
    }
  }
  BITS8(0x3c1eb).b3 = 0;
  goto LAB_000ec61c;
}

/* @k10d initialize_state_flags @ 0x000ec628
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets several global variables to specific initial ae_values and conditionally adjusts one
 *   based on a flag.
 * summary:
 *   The function writes fixed ae_values to DAT_000000d4, DAT_000000ee, DAT_000000e6,
 *   DAT_0003c206, and DAT_000000d7. It checks if bit 3 of DAT_0003c1ed is set and
 *   DAT_0003c447 equals 4; if so, it sets DAT_0003c206 to 0x14 and clears bit 3 of
 *   DAT_0003c1ed. No MMIO or complex logic is present.
 * @end */
void initialize_state_flags(void)

{
  IO8(0xd7) = 0x13;
  IO16(0xd4) = 0;
  IO16(0xee) = 1;
  IO16(0xe6) = 0x1964;
  IO8(0x3c206) = 10;
  if (((IO8(0x3c1ed) & 8) != 0) && (IO8(0x3c447) == '\x04')) {
    IO8(0x3c206) = 0x14;
    IO8(0x3c1ed) = IO8(0x3c1ed) & 0xf7;
  }
  IO8(0xd7) = 3;
  return;
}

/* @k10d FUN_000ec670 @ 0x000ec670
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_2_b1(void)

{
  byte bVar1;
  
  afs_read_ps_and_dispatch_on_flag();
  call_e31d6_with_0x1b_and_low_nibble();
  BITS8(0x2).b1 = 0;
  cc_wait_for_mode_flag_and_toggle(4);
  bVar1 = IO8(0x2);
  IO8(0x2) = bVar1 & 0xfe;
  return;
}

/* @k10d set_flag_from_state_bits @ 0x000ec696
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally sets DAT_0003c564 to 0x80, 0xa4, or DAT_0003c1e6 based on bit tests of
 *   other globals, then calls FUN_000ecd00.
 * summary:
 *   The function checks a combination of bits in DAT_0003c214, DAT_0003c05d, and
 *   DAT_0003c1ea. If the condition is met, it sets DAT_0003c564 to 0x80 or 0xa4 depending
 *   on bit 5 of DAT_0003c1ed, or to the value of DAT_0003c1e6 if bit 6 of DAT_0003c1ed is
 *   set. It then unconditionally calls FUN_000ecd00 within the outer if-block. The roles of
 *   the DAT globals and the callee are unknown.
 * @end */
void set_flag_from_state_bits(void)

{
  if ((((BITS8(0x3c214).b0 != 0)) || ((BITS8(0x3c05d).b4 != 0))) && ((BITS8(0x3c1ea).b1 == 0))) {
    if ((IO8(0x3c1ed) & 0x20) == 0) {
      IO8(0x3c564) = 0x80;
    }
    else {
      IO8(0x3c564) = 0xa4;
    }
    if ((IO8(0x3c1ed) & 0x40) != 0) {
      IO8(0x3c564) = IO8(0x3c1e6);
    }
    me_write_3c1e2();
  }
  return;
}

/* @k10d update_flag_bit_from_state_000ec6e2 @ 0x000ec6e2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears bit 3 of DAT_0003c1eb and conditionally sets it based on ae_values in DAT_0003c46d
 *   and DAT_0003c58b.
 * summary:
 *   The function first clears bit 3 (mask 0x08) of the global variable DAT_0003c1eb. It
 *   then checks if DAT_0003c46d is 1, 3, or 9, and if DAT_0003c58b has bit 6 set OR (bit 1
 *   set AND bit 3 clear). If these conditions are met, it sets bit 3 of DAT_0003c1eb. No
 *   other side effects or callees are present.
 * @end */
void me_write_3c1eb(void)

{
  IO8(0x3c1eb) = IO8(0x3c1eb) & 0xf7;
  if ((((IO8(0x3c46d) == '\x01') || (IO8(0x3c46d) == '\x03')) || (IO8(0x3c46d) == '\t')) &&
     (((BITS8(0x3c58b).b6 != 0) || (((BITS8(0x3c58b).b1 != 0) && ((BITS8(0x3c58b).b3 == 0))))))) {
    IO8(0x3c1eb) = IO8(0x3c1eb) | 8;
  }
  return;
}

/* @k10d FUN_000ec718 @ 0x000ec718
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_3c00c_b6(void)

{
  byte bVar1;
  
  if (((IO8(0x3c493) != 0xff) && ((BITS8(0x3c036).b0 == 0))) && (IO16(0x3c6ee) != 0)) {
    IO16(0x56) = 0;
    IO16(0x50) = IO16(0x3c6ee) << 1;
    IO16(0x56) = 0x412;
    if (IO16(0x3c6ee) < 0x5dc) {
      BITS8(0x3c00c).b6 = 1;
      write_masked_field_and_call_two_routines(0x1b,IO8(0x3c00c));
      BITS8(0x57).b0 = 1;
      bVar1 = IO8(0x57);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0xcf);
        if (((bVar1 & 4) != 0) && (bVar1 = IO8(0x2), (bVar1 & 2) != 0)) {
          BITS8(0xcf).b2 = 0;
          if (IO16(0x3c1e0) == 0) {
            bVar1 = IO8(0x2);
            IO8(0x2) = bVar1 & 0xfd;
          }
          else {
            IO16(0x3c1e0) = IO16(0x3c1e0) + -1;
          }
        }
        bVar1 = IO8(0x57);
      }
    }
    else {
      if ((BITS8(0x3c589).b6 != 0)) {
        IO16(0xce) = 0;
        IO16(0xc8) = 2000;
        IO16(0xce) = 0x412;
        bVar1 = IO8(0xcf);
        IO8(0xcf) = bVar1 | 1;
      }
      BITS8(0x3c00c).b6 = 1;
      write_masked_field_and_call_two_routines(0x1b,IO8(0x3c00c));
      BITS8(0x57).b0 = 1;
      bVar1 = IO8(0x57);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0xcf);
        if (((bVar1 & 4) != 0) && (bVar1 = IO8(0x2), (bVar1 & 2) != 0)) {
          BITS8(0xcf).b2 = 0;
          if (IO16(0x3c1e0) == 0) {
            bVar1 = IO8(0x2);
            IO8(0x2) = bVar1 & 0xfd;
          }
          else {
            IO16(0x3c1e0) = IO16(0x3c1e0) + -1;
          }
        }
        bVar1 = IO8(0x4f);
        if ((bVar1 & 4) != 0) {
          bVar1 = IO8(0x4f);
          IO8(0x4f) = bVar1 & 0xfb;
          afs_update_status_flags_and_counters(1000);
        }
        bVar1 = IO8(0x57);
      }
    }
    BITS8(0x3c00c).b6 = 0;
    write_masked_field_and_call_two_routines(0x1b,IO8(0x3c00c));
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 & 0xfe;
  }
  IO16(0x12a) = 0x3c0;
  IO16(0x12c) = 0x2f;
  return;
}

/* @k10d handle_status_flag_transition @ 0x000ec884
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates multiple status flag bits to trigger specific state updates and delay
 *   routines.
 * summary:
 *   The function branches on bit 6 of DAT_0003c181. In the else branch, it clears bit 2 of
 *   DAT_0003c00c and calls write_masked_field_and_call_two_routines with a constant and the
 *   modified value. It also calls FUN_000ec718 or set_state_flags_and_call_helpers based on
 *   the value of DAT_0003c493. Both branches may wait for bit 2 of DAT_0000004f to be set,
 *   clear it, and call update_status_flags_and_counters_000de274 with 1000.
 * @end */
void handle_status_flag_transition(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c181).b6 == 0)) {
    if (((((IO8(0x3c589) & 0x40) != 0) && (IO8(0x3c493) == '\x15')) &&
        (me_set_3c00c_b6(), (IO8(0x3c396) & 0x10) == 0)) && ((IO8(0x3f3e1) & 0x40) == 0)) {
      bVar1 = IO8(0x4f);
      while ((bVar1 & 4) == 0) {
        bVar1 = IO8(0x4f);
      }
      bVar1 = IO8(0x4f);
      IO8(0x4f) = bVar1 & 0xfb;
      afs_update_status_flags_and_counters(1000);
    }
  }
  else {
    if (((BITS8(0x3c589).b0 != 0)) && ((BITS8(0x3c1ec).b2 == 0))) {
      afs_dispatch_event_by_code();
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        bVar1 = IO8(0x4f);
        while ((bVar1 & 4) == 0) {
          bVar1 = IO8(0x4f);
        }
        bVar1 = IO8(0x4f);
        IO8(0x4f) = bVar1 & 0xfb;
        afs_update_status_flags_and_counters(1000);
      }
      else {
        cc_wait_for_mode_flag_and_toggle(1);
      }
    }
    BITS8(0x3c00c).b3 = 0;
    write_masked_field_and_call_two_routines(0xb,IO8(0x3c00c));
    if ((IO8(0x3c588) & 0x20) == 0) {
      if (IO8(0x3c493) == '\x15') {
        me_set_3c00c_b6();
      }
      else if ((IO8(0x3c493) == '\0') || (((IO8(0x3c588) & 0x20) == 0) && ((IO8(0x3c588) & 0x40) == 0))) {
        set_state_flags_and_call_helpers();
      }
      if (((IO8(0x3c396) & 0x10) == 0) && ((IO8(0x3f3e1) & 0x40) == 0)) {
        bVar1 = IO8(0x4f);
        while ((bVar1 & 4) == 0) {
          bVar1 = IO8(0x4f);
        }
        bVar1 = IO8(0x4f);
        IO8(0x4f) = bVar1 & 0xfb;
        afs_update_status_flags_and_counters(1000);
      }
    }
  }
  return;
}

/* @k10d FUN_000ec986 @ 0x000ec986
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_0_b6_1(void)

{
  byte bVar1;
  
  write_masked_field_and_call_two_routines(0x1b,0);
  cc_busy_wait_on_mode_flag(3);
  write_masked_field_and_call_two_routines(0x1b,0);
  BITS8(0x0).b6 = 0;
  if ((((BITS8(0x3c036).b0 == 0)) && ((BITS8(0x3c58b).b6 != 0))) && (IO8(0x3c493) != 0xff)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 4;
    IO8(0x3c38c) = IO8(0x3c38c) | 4;
  }
  cc_busy_wait_on_mode_flag(1);
  cc_busy_wait_on_mode_flag(0xf);
  cc_busy_wait_on_mode_flag(1);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  return;
}

/* @k10d set_state_flags_and_call_helpers @ 0x000ec9fe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears and sets specific bits in a global byte and calls two helper functions with
 *   fixed arguments.
 * summary:
 *   The function calls busy_wait_on_mode_flag with argument 3, then
 *   write_masked_field_and_call_two_routines with arguments 0x1b and 0. It clears bit 6 of
 *   bRam00000000. If specific conditions on DAT_0003c036, DAT_0003c58b, and DAT_0003c493
 *   are met, it sets bit 2 of bRam00000000 and DAT_0003c38c. It then calls
 *   busy_wait_on_mode_flag with arguments 1, 0xf, and 1, and finally sets bit 6 of
 *   bRam00000000.
 * @end */
void set_state_flags_and_call_helpers(void)

{
  byte bVar1;
  
  cc_busy_wait_on_mode_flag(3);
  write_masked_field_and_call_two_routines(0x1b,0);
  BITS8(0x0).b6 = 0;
  if ((((BITS8(0x3c036).b0 == 0)) && ((BITS8(0x3c58b).b6 != 0))) && (IO8(0x3c493) != 0xff)) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 4;
    IO8(0x3c38c) = IO8(0x3c38c) | 4;
  }
  cc_busy_wait_on_mode_flag(1);
  cc_busy_wait_on_mode_flag(0xf);
  cc_busy_wait_on_mode_flag(1);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  return;
}

/* @k10d copy_global_and_call_helper @ 0x000eca6c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls lens_set_0_b6 with argument 1 and copies DAT_0003c001 into DAT_0003c036.
 * summary:
 *   The function performs two operations: it invokes the callee lens_set_0_b6 with the
 *   constant 1, then assigns the value of global DAT_0003c001 to global DAT_0003c036. No
 *   other side effects or control flow are present. The roles of the globals and the callee
 *   are not determinable from the provided information.
 * @end */
void copy_global_and_call_helper(void)

{
  lens_set_0_b6(1);
  IO8(0x3c036) = IO8(0x3c001);
  return;
}

/* @k10d FUN_000eca86 @ 0x000eca86
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t me_set_3c1ea_b0(void)

{
  undefined4 uVar1;
  
  uVar1 = 4;
  if ((BITS8(0x3c003).b4 != 0)) {
    BITS8(0x3c1ea).b0 = 0;
    BITS8(0x3c02f).b0 = 0;
    BITS8(0x3c00b).b7 = 1;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    cc_busy_wait_on_mode_flag(0x1e);
    me_write_adc_init_sequence();
    BITS8(0x3c00b).b7 = 0;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
    IO8(0x3c02d) = (byte)IO16(0x3c210);
    IO8(0x3c250) = IO8(0x3c02d);
    if (IO8(0x3c02d) < IO8(0x3c23f)) {
      uVar1 = 1;
      IO8(0x3c1ea) = IO8(0x3c1ea) | 1;
      IO8(0x3c02f) = IO8(0x3c02f) & 0xf1 | 1;
    }
  }
  return uVar1;
}

/* @k10d set_flag_bits_and_copy_globals @ 0x000ecb0e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets bit 3 in two global variables and copies ae_values from three other globals into four
 *   destination globals.
 * summary:
 *   The function performs a series of global variable updates: it ORs 8 into DAT_0000000f
 *   and DAT_00000425, copies DAT_0003f3df into DAT_0003c1ff and DAT_00000144, copies
 *   DAT_0003f3de into DAT_00000142, and zeros DAT_00000146. No callees are invoked. The
 *   specific roles of these globals are not determinable from the pseudocode alone.
 * @end */
void set_flag_bits_and_copy_globals(void)

{
  byte bVar1;
  
  BITS8(0xf).b3 = 1;
  IO8(0x3c1ff) = IO8(0x3f3df);
  IO16(0x146) = 0xc00;
  IO16(0x142) = (ushort)IO8(0x3f3de);
  IO16(0x144) = (ushort)IO8(0x3f3df);
  IO16(0x146) = 0xcc00;
  bVar1 = IO8(0x425);
  IO8(0x425) = bVar1 | 8;
  return;
}
