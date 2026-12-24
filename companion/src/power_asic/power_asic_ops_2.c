/* power_asic_ops_2.c - Companion Power/ASIC Operations Part 2 (0xe3950..0xe45f4)
 * Consolidated from 20 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Naming: 'power'/'battery'/'charge'/'voltage'/'asic' only in module prefix (pa_), functions by concrete action.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d handle_15bit_event_code @ 0x000e3950
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Processes a 15-bit event code by initializing state and dispatching to a handler or
 *   fallback routine.
 * summary:
 *   Checks if a global flag is clear and either a high bit is set in a status word or the
 *   input exceeds 0x7fff. If so, it calls an initialization routine, sets several global
 *   variables, and calls a handler with the lower 15 bits of the input. Otherwise, if a
 *   specific bit in a state word is clear, it calls a different routine. The function acts
 *   as a dispatcher for event codes based on global state flags.
 * @end */
void handle_15bit_event_code(uint param_1)

{
  byte bVar1;
  
  if ((IO8(0x3c3b8) == '\0') && (((BITS8(0x3c4de).b7 != 0) || (0x7fff < (int)param_1)))) {
    update_value_if_flags_set();
    IO16(0x146) = 0;
    IO16(0x142) = (ushort)IO8(0x3f51b) << 8;
    IO16(0x144) = 0;
    IO16(0x146) = 0x8c24;
    bVar1 = IO8(0x146);
    IO8(0x146) = bVar1 | 0x40;
    IO8(0x3c050) = IO8(0x3f51a);
    IO8(0x3c023) = IO8(0x3c023) | 4;
    forward_byte_with_flag(param_1 & 0x7fff);
  }
  if ((IO8(0x3c023) & 4) == 0) {
    clear_state_flags_and_notify();
  }
  return;
}

/* @k10d forward_byte_with_flag @ 0x000e39c6
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Forwards a byte to write_byte_to_ram_and_call_two_routines with bit 1 forced from
 *   DAT_0003c00a.
 * summary:
 *   Takes a byte, clears bit 1, ORs it with bit 1 of DAT_0003c00a, and passes the result as
 *   the second argument to write_byte_to_ram_and_call_two_routines with a constant first
 *   argument of 9. No other side effects are visible.
 * @end */
void forward_byte_with_flag(byte param_1)

{
  write_byte_to_ram_and_call_two_routines(9,param_1 & 0xfd | IO8(0x3c00a) & 2);
  return;
}

/* @k10d clear_state_flags_and_notify @ 0x000e39f2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears three global state variables and conditionally calls a notification function
 *   based on a flag bit.
 * summary:
 *   The function sets DAT_0003c050 and DAT_00000146 to 0, and clears bit 1 (0x02) of
 *   DAT_0003c023. It then checks if bit 4 (0x10) of DAT_0003c038 is clear; if so, it calls
 *   write_byte_to_ram_and_call_two_routines with arguments 9 and the value of bit 1 of
 *   DAT_0003c00a. The specific roles of these global variables and the callee are not
 *   determinable from the provided context.
 * @end */
void clear_state_flags_and_notify(void)

{
  IO8(0x3c050) = 0;
  BITS8(0x3c023).b2 = 0;
  IO16(0x146) = 0;
  if ((BITS8(0x3c038).b4 == 0)) {
    write_byte_to_ram_and_call_two_routines(9,IO8(0x3c00a) & 2);
  }
  return;
}

/* @k10d pa_write_6_2 @ 0x000e3a60
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears bit 7 of the global variable DAT_00000006.
 * summary:
 *   The function performs a bitwise AND of the global DAT_00000006 with the mask 0x7f,
 *   effectively clearing bit 7 while preserving all other bits. It has no callees and no
 *   other side effects. The role of DAT_00000006 is not determinable from the provided
 *   pseudocode.
 * @end */
void pa_write_6_2(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 & 0x7f;
  return;
}

/* @k10d pa_write_6_3 @ 0x000e3a68
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally sets bit 7 of DAT_00000006 based on bit 6 of DAT_0003c00f if bit 3 of
 *   DAT_0003c038 is clear.
 * summary:
 *   The function checks if bit 3 (value 8) of DAT_0003c038 is zero. If so, it clears bit 7
 *   of DAT_00000006 and sets it if bit 6 (value 0x40) of DAT_0003c00f is set. No other side
 *   effects or callees are present. The roles of the DAT globals are unknown.
 * @end */
void pa_write_6_3(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c038).b3 == 0)) {
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 & 0x7f | ((BITS8(0x3c00f).b6 != 0)) << 7;
  }
  return;
}

/* @k10d dispatch_on_flag_bit2 @ 0x000e3a98
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Branches to one of two callees based on bit 2 of DAT_0003c021.
 * summary:
 *   Checks bit 2 (value 4) of the global byte DAT_0003c021. If clear, calls
 *   manage_flag_8_state; otherwise calls toggle_state_bit_and_call_handler. No other side
 *   effects are visible in this function itself.
 * @end */
void dispatch_on_flag_bit2(void)

{
  if ((BITS8(0x3c021).b2 == 0)) {
    manage_flag_8_state();
  }
  else {
    toggle_state_bit_and_call_handler();
  }
  return;
}

/* @k10d pa_write_3c021_1 @ 0x000e3aac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls pa_read_3c008(0) and clears bit 5 of the byte at
 *   DAT_0003c021.
 * summary:
 *   The function invokes write_two_bit_field_to_dat_0003c008 with argument 0, then performs
 *   a bitwise AND with 0xf3 on the global byte DAT_0003c021, which clears bit 5 (value
 *   0x20). No other side effects or MMIO writes are visible in the pseudocode.
 * @end */
void pa_write_3c021_1(void)

{
  pa_read_3c008(0);
  IO8(0x3c021) = IO8(0x3c021) & 0xf3;
  return;
}

/* @k10d maybe_call_e3ae0 @ 0x000e3ac6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calls toggle_state_bit_and_call_handler only if DAT_0003c3a6 is zero and bit 0 of
 *   DAT_0003c396 is clear.
 * summary:
 *   Checks two global flags: DAT_0003c3a6 must be 0 and the low bit of DAT_0003c396 must be
 *   0. If both conditions hold, it invokes toggle_state_bit_and_call_handler. No other side
 *   effects are visible in this function.
 * @end */
void maybe_call_e3ae0(void)

{
  if ((IO8(0x3c3a6) == '\0') && ((BITS8(0x3c396).b0 == 0))) {
    toggle_state_bit_and_call_handler();
  }
  return;
}

/* @k10d toggle_state_bit_and_call_handler @ 0x000e3ae0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Manages a state flag in DAT_0003c021 and calls write_two_bit_field_to_dat_0003c008 with
 *   a parameter derived from DAT_0003c008.
 * summary:
 *   The function checks bit 3 of DAT_0003c021 and compares DAT_0003c029 with DAT_0003c028.
 *   If bit 3 is clear, it updates DAT_0003c029 based on bit 2 of DAT_0003c021, then calls
 *   write_two_bit_field_to_dat_0003c008 with 1 or 0 depending on bit 0 of DAT_0003c008. It
 *   clears bit 2 of DAT_0003c021 if the first branch is taken and sets bit 3 at the end.
 *   The specific roles of the DAT globals and the callee are not determinable from the
 *   provided context.
 * @end */
void toggle_state_bit_and_call_handler(void)

{
  if (((BITS8(0x3c021).b3 != 0)) && (IO8(0x3c029) != IO8(0x3c028))) {
    BITS8(0x3c021).b3 = 0;
  }
  if ((BITS8(0x3c021).b3 == 0)) {
    IO8(0x3c029) = IO8(0x3c028);
    if ((BITS8(0x3c021).b2 == 0)) {
      IO8(0x3c029) = IO8(0x3c028) + '\x01';
    }
    if ((BITS8(0x3c008).b0 == 0)) {
      pa_read_3c008(1);
      IO8(0x3c021) = IO8(0x3c021) & 0xfb;
    }
    else {
      pa_read_3c008(0);
    }
    IO8(0x3c021) = IO8(0x3c021) | 8;
  }
  return;
}

/* @k10d conditional_call_gate @ 0x000e3b34
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calls manage_flag_8_state only when DAT_0003c3a6 is zero and bit 0 of DAT_0003c396 is
 *   clear.
 * summary:
 *   Checks two global flags: DAT_0003c3a6 must be 0 and the least significant bit of
 *   DAT_0003c396 must be 0. If both conditions hold, it invokes manage_flag_8_state. No
 *   other side effects are visible in the pseudocode.
 * @end */
void conditional_call_gate(void)

{
  if ((IO8(0x3c3a6) == '\0') && ((BITS8(0x3c396).b0 == 0))) {
    manage_flag_8_state();
  }
  return;
}

/* @k10d manage_flag_8_state @ 0x000e3b4e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Toggles bit 3 of DAT_0003c021 based on DAT_0003c008 and a comparison of
 *   DAT_0003c028/29.
 * summary:
 *   The function checks if bit 3 of DAT_0003c021 is set and DAT_0003c029 differs from
 *   DAT_0003c028, clearing bit 3 if so. It then checks if bit 0 of DAT_0003c008 is set and
 *   bit 3 of DAT_0003c021 is clear, calling pa_read_3c008(0), syncing
 *   DAT_0003c029 to DAT_0003c028, and setting bit 3. Finally, it clears bit 2 of
 *   DAT_0003c021. The specific roles of the DAT globals and the callee are unknown.
 * @end */
void manage_flag_8_state(void)

{
  if (((BITS8(0x3c021).b3 != 0)) && (IO8(0x3c029) != IO8(0x3c028))) {
    BITS8(0x3c021).b3 = 0;
  }
  if (((BITS8(0x3c008).b0 != 0)) && ((BITS8(0x3c021).b3 == 0))) {
    pa_read_3c008(0);
    IO8(0x3c029) = IO8(0x3c028);
    IO8(0x3c021) = IO8(0x3c021) | 8;
  }
  IO8(0x3c021) = IO8(0x3c021) & 0xfb;
  return;
}

/* @k10d pa_write_3c021_2 @ 0x000e3b8e
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Calls pa_read_3c008(0) and clears bit 5 of the global byte at
 *   0x3c021.
 * summary:
 *   The function invokes write_two_bit_field_to_dat_0003c008 with argument 0, then performs
 *   a bitwise AND with 0xf3 on DAT_0003c021, which clears bit 5 (value 0x20) of that byte.
 *   No other side effects or MMIO operations are visible in the pseudocode.
 * @end */
void __attribute__((noinline)) pa_write_3c021_2(void)

{
  pa_read_3c008(0);
  IO8(0x3c021) = IO8(0x3c021) & 0xf3;
  return;
}

/* @k10d pa_set_3c021_b2_1 @ 0x000e3ba8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void pa_set_3c021_b2_1(void)

{
  if ((IO8(0x3c3a7) == '\0') && ((BITS8(0x3c396).b0 == 0))) {
    if ((BITS8(0x3c008).b0 == 0)) {
      BITS8(0x3c021).b2 = 1;
    }
    toggle_state_bit_and_call_handler();
  }
  return;
}

/* @k10d pa_set_3c021_b2_2 @ 0x000e3bd0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bit 2 of DAT_0003c021 if specific state flags are clear, then calls
 *   toggle_state_bit_and_call_handler.
 * summary:
 *   The function checks if DAT_0003c3a8 is zero and bit 0 of DAT_0003c396 is clear. If so,
 *   and if bit 0 of DAT_0003c008 is also clear, it sets bit 2 (value 4) of DAT_0003c021.
 *   Finally, it unconditionally calls toggle_state_bit_and_call_handler within the outer
 *   conditional block. The specific roles of the DAT globals are unknown.
 * @end */
void pa_set_3c021_b2_2(void)

{
  if ((IO8(0x3c3a8) == '\0') && ((BITS8(0x3c396).b0 == 0))) {
    if ((BITS8(0x3c008).b0 == 0)) {
      BITS8(0x3c021).b2 = 1;
    }
    toggle_state_bit_and_call_handler();
  }
  return;
}

/* @k10d check_flag_and_call_sub @ 0x000e3c2c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks bit 1 of DAT_0003c008 and calls write_two_bit_field_to_dat_0003c008 with 0 if
 *   set.
 * summary:
 *   The function tests whether bit 1 (value 2) of the global DAT_0003c008 is set. If the
 *   condition is true, it invokes write_two_bit_field_to_dat_0003c008 with an argument of
 *   0. No other side effects or memory writes are visible in the pseudocode.
 * @end */
void check_flag_and_call_sub(void)

{
  if ((BITS8(0x3c008).b1 != 0)) {
    pa_read_3c008(0);
  }
  return;
}

/* @k10d wait_for_state_flag_clear @ 0x000e3e3e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets a bit in a control word and polls status flags until a specific condition is met.
 * summary:
 *   The function sets bit 1 of DAT_0003c020 and enters a loop that calls FUN_000e3e90 and
 *   checks several status bits in DAT_0003c030, DAT_0003c066, and DAT_0003c081. If a
 *   specific bit in DAT_0003c07e is set, it clears that bit and calls
 *   check_and_run_shutdown_sequence before calling process_state_transition_000e3fe0. The
 *   loop continues until run_camera_state_loop_000e4680 returns 1, after which bit 1 of
 *   DAT_0003c020 is cleared.
 * @end */
void wait_for_state_flag_clear(void)

{
  int iVar1;
  
  BITS8(0x3c020).b1 = 1;
  do {
    while ((((pa_set_3c020_b2(), (BITS8(0x3c030).b2 != 0) || (iVar1 = check_and_set_state_flag_000e6376(), iVar1 != 0)) ||
            ((BITS8(0x3c066).b6 != 0))) && (IO8(0x3c081) != '\x01'))) {
      if ((IO8(0x3c07e) & 0x10) != 0) {
        IO8(0x3c07e) = IO8(0x3c07e) & 0xef;
        check_and_run_shutdown_sequence();
      }
      pa_set_3c020_b3();
    }
    iVar1 = run_camera_state_loop_000e4680();
  } while (iVar1 != 1);
  IO8(0x3c020) = IO8(0x3c020) & 0xfd;
  return;
}

/* @k10d pa_set_3c020_b2 @ 0x000e3e90
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void pa_set_3c020_b2(void)

{
  byte bVar1;
  
  BITS8(0x3c020).b2 = 1;
  BITS8(0xf6).b7 = 1;
  check_state_and_dispatch();
  check_and_set_flag_if_idle();
  lens_read_bytes_if_enabled(0x61,(volatile void *)&DAT_0003c12c,1);
  dispatch_key_event(0x71,(uint32_t)&DAT_0003c12d);
  BITS8(0x3c804).b3 = 0;
  BITS8(0x3c07e).b6 = 0;
  BITS8(0x3f55e).b3 = 0;
  BITS8(0x3c022).b6 = 0;
  if ((IO8(0x3c021) & 0x10) == 0) {
    BITS8(0x2).b3 = 0;
    IO8(0x422) = 0;
    IO16(0x72) = 0x90b2;
    infinite_loop_000e7a46();
    write_masked_field_and_call_two_routines(0x1d,0x280);
    write_masked_field_and_call_two_routines(0x1d,0);
    write_masked_field_and_call_two_routines(0xd,0);
    BITS8(0xb).b3 = 0;
    handle_flag_0x40_event();
    BITS8(0x4).b7 = 0;
    IO8(0xac) = 0;
    BITS8(0x2).b5 = 0;
    BITS8(0x2).b6 = 0;
    BITS8(0x2).b4 = 0;
    BITS8(0x402).b4 = 1;
    BITS8(0x5).b7 = 0;
    bVar1 = IO8(0x405);
    IO8(0x405) = bVar1 | 0x80;
    IO8(0x42c) = 0xe1;
    if ((BITS8(0x3c00f).b6 == 0)) {
      IO8(0xd) = 0;
    }
    if ((IO8(0x3c021) & 0x80) == 0) {
      IO8(0x40d) = 2;
    }
    else {
      IO8(0x40d) = 3;
    }
  }
  configure_gpio_port_bits();
  BITS8(0x79).b7 = 1;
  BITS8(0x79).b1 = 1;
  IO16(0x78) = 0;
  BITS8(0x85).b7 = 1;
  bVar1 = IO8(0x85);
  IO8(0x85) = bVar1 | 2;
  IO16(0x84) = 0;
  if (((BITS8(0x3c003).b4 == 0)) && ((BITS8(0x3c030).b2 == 0))) {
    BITS8(0x3c00b).b3 = 1;
    write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  }
  IO8(0x3c020) = IO8(0x3c020) & 0xfb;
  return;
}

/* @k10d pa_set_3c020_b3 @ 0x000e3fe0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates multiple status flags and enters a polling loop until a condition is met.
 * summary:
 *   The function manipulates several global status bytes (DAT_0003c020, DAT_0003c066,
 *   DAT_0003c067, etc.) using bitwise operations. It conditionally calls various
 *   subroutines based on these flags and then enters a `while(true)` loop that repeatedly
 *   calls `check_and_run_state_transitions_000e6426` until it returns 1. The loop body
 *   includes calls to `update_low_address_byte_state`, `configure_timer_channels`, and
 *   others, suggesting a wait or state-machine processing step. No specific hardware
 *   registers or known subsystems are directly identifiable from the pseudocode alone.
 * @end */
void pa_set_3c020_b3(void)

{
  int iVar1;
  
  BITS8(0x3c020).b3 = 1;
  pa_set_3_b3();
  BITS8(0x3c02b).b1 = 0;
  __EI();
  call_subroutine_with_arg_9();
  IO8(0x3c067) = IO8(0x3c067) & 0xfd;
  update_low_address_byte_state();
  if ((IO8(0x3c066) & 1) == 0) {
    IO8(0x3c067) = IO8(0x3c067) & 0xef;
  }
  else {
    check_state_and_dispatch();
    if (((IO8(0x3c066) & 2) == 0) && ((BITS8(0x3c395).b5 == 0))) {
      if ((BITS8(0x3c330).b7 != 0)) {
        BITS8(0x3c330).b7 = 0;
        IO8(0x3c2ca) = 0;
        FUN_000d611c();
      }
      call_subroutine_with_0x40();
      FUN_000d5fbe();
      call_subroutine_with_arg_0x42();
    }
    update_camera_state_flags();
    clear_bit_and_branch_on_flags();
    dispatch_mode_transition_000dfc72(1,0);
    toggle_status_flags_and_wait();
  }
  if (((BITS8(0x3c030).b2 != 0)) || ((IO8(0x3c067) & 0x10) != 0)) {
    clear_status_flag_bits_000e63c2();
  }
  update_status_flags_000e62f4();
  if ((((((BITS8(0x3c030).b2 == 0)) && ((IO8(0x3c066) & 0x10) != 0)) && ((BITS8(0x3c02f).b0 == 0))) &&
      ((IO8(0x3c066) & 0x40) == 0)) &&
     (((IO8(0x3c072) != '\0' || (IO8(0x3c073) != '\0')) || (IO8(0x3c074) != '\0')))) {
    initialize_status_flags_000e759a();
    IO8(0x3c075) = IO8(0x3c075) & 0xf0 | 1;
  }
  else {
    IO16(0xf6) = 0;
    IO8(0x3c066) = IO8(0x3c066) & 0xdf;
    IO8(0x3c072) = '\0';
    IO8(0x3c073) = '\0';
    IO8(0x3c074) = '\0';
    IO8(0x3c075) = IO8(0x3c075) & 0xf0;
  }
  BITS8(0x3c07f).b1 = 0;
  if (((BITS8(0x3c030).b2 == 0)) && ((IO8(0x3c066) & 0x10) != 0)) {
    BITS8(0x3c07f).b1 = 1;
    IO8(0x3c075) = IO8(0x3c075) & 0xf0 | 1;
  }
  if ((IO8(0x3c066) & 0x40) != 0) {
    IO8(0x3c066) = IO8(0x3c066) & 0xbf;
  }
  IO8(0x3c07e) = IO8(0x3c07e) & 0xcf;
  IO8(0x3c081) = 0;
  clear_status_flag_bits_000e6514();
  BITS8(0x3c1ea).b6 = 0;
  IO8(0x3c05d) = IO8(0x3c05d) & 0xbd;
  IO8(0x48c) = 0;
  while( true ) {
    update_low_address_byte_state();
    configure_timer_channels();
    iVar1 = check_and_run_state_transitions_000e6426();
    if (iVar1 == 1) break;
    if (((BITS8(0x3c030).b2 != 0)) || ((BITS8(0x3c032).b2 != 0))) {
      clear_status_flag_bits_000e63c2();
      IO8(0x3c075) = IO8(0x3c075) & 0xf0;
    }
    poll_keypad_until_release();
    update_two_counter_deltas();
    update_camera_state_flags();
    process_state_flags_and_dispatch_000cb0c6();
    dispatch_mode_transition_000dfc72(1,0);
    initialize_camera_state();
    increment_state_counters();
  }
  clear_status_flag_bits_000e63c2();
  update_low_address_byte_state();
  BITS8(0x3c020).b3 = 0;
  return;
}

/* @k10d initialize_camera_state @ 0x000e41d4
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Resets multiple global state variables and configures hardware registers to prepare the
 *   camera for operation.
 * summary:
 *   The function performs a comprehensive initialization sequence by clearing various
 *   status flags in global memory (e.g., DAT_0003c081, DAT_00000126) and manipulating
 *   bitfields in control registers (e.g., DAT_00000408, _DAT_00000008). It calls helper
 *   functions like write_byte_to_ram_and_call_two_routines and
 *   write_masked_field_and_call_two_routines to configure specific hardware channels or
 *   modes, and includes a conditional loop that adjusts state based on flags in
 *   DAT_0003c066 and DAT_0003c030. The function concludes by setting final state values in
 *   DAT_00000401 and DAT_00000501.
 * @end */
void initialize_camera_state(void)

{
  volatile uint8_t standby_rd;   /* fcc drops a discarded volatile read */
  byte bVar1;
  
  clear_status_bits_and_dispatch();
  IO8(0x3c081) = 0;
  dispatch_on_flag_bits_000e7846();
  IO16(0x126) = 0;
  IO16(0x12e) = 0;
  IO16(0x136) = 0;
  bVar1 = IO8(0x8);
  IO8(0x8) = bVar1 & 199;
  bVar1 = IO8(0x408);
  IO8(0x408) = bVar1 | 0x38;
  BITS8(0x9).b0 = 0;
  BITS8(0xa).b4 = 0;
  BITS8(0x8).b0 = 1;
  write_byte_to_ram_and_call_two_routines(6,0x40);
  write_byte_to_ram_and_call_two_routines(8,0xff);
  write_byte_to_ram_and_call_two_routines(9,0x7f);
  BITS8(0x3c006).b7 = 0;
  write_masked_field_and_call_two_routines(0x15,IO8(0x3c006));
  FUN_000d5642(5);
  BITS8(0xa).b3 = 0;
  IO8(0x3c00b) = IO8(0x3c00b) & 0xf1;
  write_byte_to_ram_and_call_two_routines(10,IO8(0x3c00b));
  FUN_000d5642(5);
  IO8(0x0) = 0x60;
  IO8(0x400) = 0xff;
  IO8(0x420) = 0;
  IO8(0x3c02f) = 0;
  IO8(0x3c060) = 1;
  IO8(0x3c067) = IO8(0x3c067) & 0xfe;
  if ((BITS8(0x3c021).b7 != 0)) {
    bVar1 = IO8(0xd);
    IO8(0xd) = bVar1 & 0xfe;
  }
  BITS8(0x9).b6 = 0;
  BITS8(0x9).b5 = 0;
  BITS8(0x9).b7 = 0;
  BITS8(0x0).b0 = 0;
  BITS8(0x501).b2 = 1;
  BITS8(0x401).b2 = 0;
  BITS8(0x501).b5 = 1;
  BITS8(0x401).b5 = 0;
  call_d5678_with_0x14();
  bVar1 = IO8(0x1);
  if ((bVar1 & 4) != 0) {
    clear_status_flag_bits_000e63c2();
    IO8(0x3c067) = IO8(0x3c067) & 0xef;
  }
  if ((BITS8(0x3c030).b5 == 0)) {
    BITS8(0x3c032).b5 = 0;
  }
  else {
    BITS8(0x3c032).b5 = 1;
  }
  bVar1 = IO8(0x1);
  if ((bVar1 & 0x3f) >> 5 == 0) {
    BITS8(0x3c030).b5 = 0;
  }
  else {
    BITS8(0x3c030).b5 = 1;
  }
  bVar1 = IO8(0x1);
  if (((bVar1 & 4) == 0) && ((IO8(0x3c066) & 0x10) != 0)) {
    while( true ) {
      BITS8(0x48c).b6 = 1;
      BITS8(0x3c05d).b3 = 1;
      dispatch_on_flag_bits_000e7846();
      IO8(0x481) = 0x91;
      standby_rd = IO8(0x481);   /* stock: STBC written, read back twice, 5 NOPs */
      (void)standby_rd;
      standby_rd = IO8(0x481);
      (void)standby_rd;
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      __asm("\tNOP");
      BITS8(0x48c).b6 = 0;
      bVar1 = IO8(0x401);
      IO8(0x401) = bVar1 & 0xda;
      bVar1 = IO8(0x501);
      IO8(0x501) = bVar1 | 0x25;
      write_masked_field_and_call_two_routines(6,1);
      call_d5678_with_0x14();
      if ((BITS8(0x3c030).b2 == 0)) {
        BITS8(0x3c032).b2 = 0;
      }
      else {
        BITS8(0x3c032).b2 = 1;
      }
      bVar1 = IO8(0x1);
      if ((bVar1 & 7) >> 2 == 0) {
        BITS8(0x3c030).b2 = 0;
      }
      else {
        BITS8(0x3c030).b2 = 1;
      }
      if ((BITS8(0x3c030).b0 == 0)) {
        BITS8(0x3c032).b0 = 0;
      }
      else {
        BITS8(0x3c032).b0 = 1;
      }
      bVar1 = IO8(0x1);
      if ((bVar1 & 1) == 0) {
        BITS8(0x3c030).b0 = 0;
      }
      else {
        BITS8(0x3c030).b0 = 1;
      }
      if ((BITS8(0x3c030).b5 == 0)) {
        BITS8(0x3c032).b5 = 0;
      }
      else {
        BITS8(0x3c032).b5 = 1;
      }
      bVar1 = IO8(0x1);
      if ((bVar1 & 0x3f) >> 5 == 0) {
        BITS8(0x3c030).b5 = 0;
      }
      else {
        BITS8(0x3c030).b5 = 1;
      }
      IO8(0x3c03b) = IO8(0x3c000);
      lens_set_0_b6(0);
      IO8(0x0) = 0x60;
      IO8(0x400) = 0xff;
      IO8(0x420) = 0;
      bVar1 = IO8(0x1);
      IO8(0x1) = bVar1 & 0xda;
      bVar1 = IO8(0x401);
      IO8(0x401) = bVar1 | 0x25;
      bVar1 = IO8(0x501);
      IO8(0x501) = bVar1 & 0xda;
      write_masked_field_and_call_two_routines(6,0);
      if (((BITS8(0x3c030).b2 != 0)) || ((BITS8(0x3c030).b0 == 0))) {
        if ((BITS8(0x3c030).b2 != 0)) {
          BITS8(0x3c07f).b1 = 0;
        }
        goto LAB_000e45b4;
      }
      if ((BITS8(0x3c000).b4 == 0)) {
        IO8(0x3c081) = 5;
        goto LAB_000e45b4;
      }
      if ((BITS8(0x3c000).b5 == 0)) {
        IO8(0x3c081) = 3;
        goto LAB_000e45b4;
      }
      if ((IO8(0x3c066) & 0x20) != 0) break;
      if (((BITS8(0x3c032).b5 == 0)) || ((BITS8(0x3c030).b5 != 0))) {
        if (((BITS8(0x3c032).b5 == 0)) && ((BITS8(0x3c030).b5 != 0))) {
          IO8(0x3c075) = IO8(0x3c075) & 0xcf;
        }
      }
      else {
        IO8(0x3c075) = IO8(0x3c075) & 0xcf;
      }
      bVar1 = IO8(0x48c);
      IO8(0x48c) = bVar1 & 0x7f;
    }
    IO8(0x3c081) = 2;
  }
  else {
    BITS8(0x9).b4 = 0;
    bVar1 = IO8(0x1);
    if ((bVar1 & 0x20) == 0) {
      IO16(0x42) = 0x400;
      IO8(0x401) = 0x8b;
      IO8(0x501) = 0x24;
      call_d5678_with_0x14();
      IO8(0x40) = 0;
      IO8(0x41) = 0x24;
    }
    else {
      IO16(0x42) = 0;
      IO8(0x401) = 0x8b;
      IO8(0x501) = 0x24;
      call_d5678_with_0x14();
      IO8(0x40) = 0;
      IO8(0x41) = 0x24;
    }
    IO8(0x481) = 0x91;
    standby_rd = IO8(0x481);   /* stock: STBC written, read back twice, 5 NOPs */
    (void)standby_rd;
    standby_rd = IO8(0x481);
    (void)standby_rd;
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    __asm("\tNOP");
    bVar1 = IO8(0x1);
    if ((bVar1 & 4) != 0) {
      FUN_000d5642(5);
      bVar1 = IO8(0x1);
      if ((bVar1 & 0x20) == 0) {
        IO8(0x3c081) = 1;
      }
      IO8(0x3c075) = IO8(0x3c075) & 0xcf;
    }
  }
LAB_000e45b4:
  IO8(0x41) = 0;
  IO8(0x1) = 0;
  IO8(0x501) = 0;
  IO8(0x401) = 0xaf;
  BITS8(0x9).b4 = 1;
  BITS8(0x9).b7 = 1;
  BITS8(0x9).b5 = 1;
  bVar1 = IO8(0x9);
  IO8(0x9) = bVar1 | 0x40;
  BITS8(0x3c05d).b1 = 1;
  return;
}

/* @k10d pa_set_3c07f_b7 @ 0x000e45f4
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void pa_set_3c07f_b7(void)

{
  BITS8(0x3c07f).b7 = 0;
  if (((((BITS8(0x3c00b).b6 == 0)) && ((BITS8(0x3c02f).b0 == 0))) && ((BITS8(0x3c066).b6 == 0)))
     && ((((update_status_flags_000e62f4(), (IO8(0x3c030) & 4) == 0 && ((IO8(0x3c066) & 0x10) == 0)) &&
          ((IO8(0x3c066) & 0x20) == 0)) ||
         ((((IO8(0x3c030) & 4) == 0 && ((IO8(0x3c066) & 0x10) != 0)) &&
          (((BITS8(0x3c000).b3 != 0) && ((IO8(0x3c030) & 1) == 0)))))))) {
    BITS8(0x3c067).b4 = 0;
    update_status_flag_bits_000e7ade();
    if (((BITS8(0x3f3e1).b7 == 0)) && ((IO8(0x3c066) & 1) != 0)) {
      configure_and_wait_status_flags();
      IO8(0x3c07f) = IO8(0x3c07f) | 0x80;
      conditional_call_sequence();
      if ((BITS8(0x3c020).b4 != 0)) {
        IO8(0x48c) = 0;
      }
    }
    else {
      IO8(0x3c066) = IO8(0x3c066) | 2;
    }
  }
  return;
}
