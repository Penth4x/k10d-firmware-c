/* ae_metering_ops_5.c - Consolidated from 12 single-function .c files.
 * VA range: 0x000c4a60..0x000c54ff. Arithmetic/flag-focused names.
 * @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Consolidated W3-S6b. */

#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d FUN_000c4e4c @ 0x000c4e4c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) ae_clear_block_and_dispatch(void)

{
  ae_clear_dat_0003c180_block();
  ae_assemble_and_dispatch_status();
  return;
}

/* @k10d dispatch_state_machine_000c4e5e @ 0x000c4e5e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Routes execution to different handler functions based on multiple flag bits in global
 *   state variables.
 * summary:
 *   The function reads several flag bits from DAT_0003c58b, DAT_0003c582, and DAT_0003c127
 *   to determine which branch to take. It calls different pairs of functions (e.g.,
 *   ae_adjust_clamped_value_and_notify/ae_adjust_clamped_offset_value or
 *   ae_update_clamped_value_and_flags/ae_compute_clamped_offset_and_update_registers) depending
 *   on the value of DAT_0003c440 and the flag states. It also updates several global
 *   variables (DAT_0003c492, DAT_0003c493, DAT_0003c4de) and calls
 *   ae_dispatch_state_handler or ae_decrement_state_counters at the end.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_state_machine_b(void)

{
  ae_update_status_flags_from_byte();
  ae_dispatch_state_machine_a();
  if ((IO8(0x3c58b) & 1) == 0) {
    if ((BITS8(0x3c582).b2 != 0)) {
      IO16(0x3c562) = IO16(0x3c562) + IO16(0x3c57c);
    }
    ae_dispatch_state_handler();
    if (IO8(0x3c440) == '\a') {
      ae_adjust_clamped_value_and_notify();
    }
    else {
      ae_adjust_clamped_offset_value();
    }
  }
  else {
    if ((BITS8(0x3c582).b2 == 0)) {
      ae_compute_shift_parameter(IO8(0x3c471));
      ae_compute_buffer_status_value();
    }
    else {
      IO16(0x3c562) = IO16(0x3c562) + IO16(0x3c57c);
    }
    if ((((BITS8(0x3c127).b2 == 0)) && ((BITS8(0x3c127).b3 == 0))) || ((BITS8(0x3c129).b0 != 0))) {
      IO8(0x3c492) = 0;
      if ((((BITS8(0x3c193).b0 == 0)) && ((BITS8(0x3c004).b1 == 0))) || ((IO8(0x3c58b) & 2) == 0)) {
        IO8(0x3c493) = 0;
      }
      else {
        if (((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) || (IO8(0x3c46e) == '\a')) {
          IO8(0x3c493) = 0;
        }
        else {
          IO8(0x3c493) = 0xff;
        }
        BITS8(0x3c588).b5 = 0;
      }
      IO8(0x3c4de) = IO8(0x3c4de) & 0xe7;
      ae_dispatch_on_state_value();
      if (IO8(0x3c440) == '\a') {
        ae_update_clamped_value_and_flags();
      }
      else {
        ae_compute_clamped_offset_and_update_registers();
      }
    }
    else {
      ae_dispatch_state_transition_high();
    }
    if ((BITS8(0x3c395).b6 != 0)) {
      IO8(0x3c493) = 0xff;
      IO8(0x3c492) = 0xff;
      IO8(0x3c4de) = IO8(0x3c4de) & 0xe7;
      IO8(0x3c588) = IO8(0x3c588) & 0x9f;
      IO8(0x3c58b) = IO8(0x3c58b) & 0xbe;
      ae_dispatch_state_handler();
      if (IO8(0x3c440) == '\a') {
        ae_adjust_clamped_value_and_notify();
      }
      else {
        ae_adjust_clamped_offset_value();
      }
    }
  }
  if ((IO8(0x3c58b) & 8) != 0) {
    ae_decrement_state_counters();
  }
  return;
}

/* @k10d dispatch_state_transition_000c4fc0 @ 0x000c4fc0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Routes execution to specific handler functions based on the ae_values of several global
 *   state variables.
 * summary:
 *   The function reads multiple global variables (DAT_0003c440, DAT_0003c492, DAT_0003c493,
 *   DAT_0003c589) to determine a state or event type. It then calls one of several
 *   unverified handler functions (e.g., ae_decrement_state_counters,
 *   ae_handle_special_char_input, ae_dispatch_on_state_value) corresponding to that
 *   state. It also modifies DAT_0003c58c and conditionally calls additional handlers based
 *   on further state checks.
 * @end */
void __attribute__((noinline, noipa)) ae_dispatch_state_transition_high(void)

{
  if ((((IO8(0x3c440) == '\0') || (IO8(0x3c440) == '\x01')) || (IO8(0x3c440) == '\x06')) ||
     (IO8(0x3c440) == '\a')) {
    ae_decrement_state_counters();
  }
  if ((((BITS8(0x3c589).b0 == 0)) ||
      (((IO8(0x3c492) != '\x06' && (IO8(0x3c492) != '\r')) && (IO8(0x3c492) != '\x16')))) &&
     ((IO8(0x3c493) != '\n' && ((IO8(0x3c493) != '\x12' || (IO8(0x3c46d) != '\a')))))) {
    if ((IO8(0x3c493) == '\b') || (IO8(0x3c493) == '\t')) {
      ae_handle_special_char_input();
    }
    else {
      ae_dispatch_on_state_value();
      if (IO8(0x3c440) == '\a') {
        ae_update_clamped_value_and_flags();
      }
      else {
        ae_compute_clamped_offset_and_update_registers();
      }
    }
  }
  else {
    ae_dispatch_state_handler();
    if (IO8(0x3c440) == '\a') {
      ae_adjust_clamped_value_and_notify();
    }
    else {
      ae_compute_clamped_offset_and_update_registers();
    }
    IO8(0x3c58c) = IO8(0x3c58c) & 0xfc;
    if (IO8(0x3c564) < 0x81) {
      ae_advance_state_machine_on_code();
    }
    if (IO8(0x3c492) == '\x06') {
      ae_map_state_byte_and_dispatch();
    }
    else if ((IO8(0x3c492) == '\r') || (IO8(0x3c492) == '\x16')) {
      ae_clear_four_status_flags_b();
    }
    else if (IO8(0x3c493) == '\n') {
      ae_update_state_word_and_dispatch_flags();
    }
    else if (IO8(0x3c493) == '\b') {
      ae_update_state_word_and_dispatch_b();
    }
    else if (IO8(0x3c493) == '\x12') {
      ae_clear_flag_if_state_in_set();
    }
    else {
      ae_dispatch_on_state_value();
      if (IO8(0x3c440) == '\a') {
        ae_update_clamped_value_and_flags();
      }
      else {
        ae_compute_clamped_offset_and_update_registers();
      }
    }
  }
  return;
}

/* @k10d decrement_state_counters @ 0x000c50d6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Conditionally decrements two global byte counters by 2 if they match specific high
 *   ae_values.
 * summary:
 *   The function checks DAT_0003c492 and DAT_0003c493 against specific constants (0x06,
 *   0x0d, 0x16 and 0x0a). If a match is found, it subtracts 2 from the value (e.g., 0x06
 *   becomes 0x04). No other side effects or memory writes occur.
 * @end */
void __attribute__((noinline, noipa)) ae_decrement_state_counters(void)

{
  if (IO8(0x3c492) == '\x06') {
    IO8(0x3c492) = '\x04';
  }
  else if (IO8(0x3c492) == '\r') {
    IO8(0x3c492) = '\f';
  }
  else if (IO8(0x3c492) == '\x16') {
    IO8(0x3c492) = '\x0f';
  }
  if (IO8(0x3c493) == '\n') {
    IO8(0x3c493) = '\b';
  }
  return;
}

/* @k10d advance_state_machine_on_code @ 0x000c510e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Transitions a two-byte state machine by clearing or setting bits in a flags byte based
 *   on current state ae_values.
 * summary:
 *   Checks DAT_0003c492 and DAT_0003c493 against specific byte ae_values (0x06, 0x0d, 0x16,
 *   0x0a). Depending on the match, it calls ae_clear_state_on_control_char or
 *   ae_clear_four_status_flags_a, updates the state bytes to new ae_values, and modifies
 *   bits 3 and 4 of DAT_0003c4de. The function acts as a step in a sequential state
 *   machine.
 * @end */
void __attribute__((noinline, noipa)) ae_advance_state_machine_on_code(void)

{
  if (IO8(0x3c492) == '\x06') {
    ae_clear_state_on_control_char();
    IO8(0x3c4de) = IO8(0x3c4de) & 0xf7;
  }
  else if (IO8(0x3c492) == '\r') {
    IO8(0x3c492) = '\f';
    IO8(0x3c4de) = IO8(0x3c4de) | 8;
    ae_clear_four_status_flags_a();
  }
  else if (IO8(0x3c492) == '\x16') {
    IO8(0x3c492) = '\x0f';
    IO8(0x3c4de) = IO8(0x3c4de) | 8;
    ae_clear_four_status_flags_a();
  }
  else if (IO8(0x3c493) == '\n') {
    IO8(0x3c493) = '\b';
    IO8(0x3c4de) = IO8(0x3c4de) | 0x10;
  }
  return;
}

/* @k10d clear_state_on_control_char @ 0x000c515e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Resets a state byte and clears specific bits in two other bytes if the state byte holds
 *   a control character.
 * summary:
 *   Checks if DAT_0003c493 is 0x08, 0x09, or 0x0a. If so, sets DAT_0003c493 to 0xff, masks
 *   DAT_0003c588 with 0x9f, and masks DAT_0003c181 with 0x3f. Finally, sets DAT_0003c492 to
 *   4. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_clear_state_on_control_char(void)

{
  if (IO8(0x3c493) == '\b' || IO8(0x3c493) == '\t' || IO8(0x3c493) == '\n') {
    IO8(0x3c493) = -1;
    IO8(0x3c588) = IO8(0x3c588) & 0x9f;
    IO8(0x3c181) = IO8(0x3c181) & 0x3f;
  }
  IO8(0x3c492) = 4;
  return;
}

/* @k10d clear_four_status_flags_000c51bc @ 0x000c51bc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets one global to 0xff and clears specific bits in three other global variables.
 * summary:
 *   The function performs four simple memory writes to global variables in the 0x0003cxxx
 *   range. It sets DAT_0003c493 to 0xff, then clears bit 4 of DAT_0003c4de, bit 7 of
 *   DAT_0003c588, and bits 5-6 of DAT_0003c181. No callees are invoked, and the specific
 *   roles of these globals are not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) ae_clear_four_status_flags_a(void)

{
  IO8(0x3c493) = 0xff;
  BITS8(0x3c4de).b4 = 0;
  IO8(0x3c588) = IO8(0x3c588) & 0x9f;
  IO8(0x3c181) = IO8(0x3c181) & 0x3f;
  return;
}

/* @k10d handle_key_event_000c51dc @ 0x000c51dc
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Processes a key event code by clearing status flags and dispatching to a handler based
 *   on a mode variable.
 * summary:
 *   The function checks the value of DAT_0003c493 against several key codes (tab,
 *   backspace, newline, null, 0x15). For each match, it sets DAT_0003c492 to 1 or 4, clears
 *   specific bits in DAT_0003c4de, DAT_0003c588, and DAT_0003c181, and calls
 *   ae_dispatch_on_state_value. It then branches to ae_update_clamped_value_and_flags or
 *   ae_compute_clamped_offset_and_update_registers depending on whether DAT_0003c440 is 7. The
 *   structure suggests a state machine or event dispatcher for user input.
 * @end */
void __attribute__((noinline, noipa)) ae_map_state_byte_and_dispatch(void)

{
  if (IO8(0x3c493) == '\n') {
    IO8(0x3c492) = 4;
    IO8(0x3c493) = '\b';
  }
  else if (IO8(0x3c493) == '\0') {
    IO8(0x3c492) = 1;
  }
  else if (IO8(0x3c493) == '\t' || IO8(0x3c493) == '\b' || IO8(0x3c493) == '\x15') {
    IO8(0x3c492) = 4;
  }
  else {
    return;
  }
  BITS8(0x3c4de).b3 = 0;
  IO8(0x3c588) = IO8(0x3c588) & 0x9f;
  IO8(0x3c181) = IO8(0x3c181) & 0x3f;
  ae_dispatch_on_state_value();
  if (IO8(0x3c440) == '\a') {
    ae_update_clamped_value_and_flags();
  }
  else {
    ae_compute_clamped_offset_and_update_registers();
  }
  return;
}

/* @k10d clear_four_status_flags_000c52f2 @ 0x000c52f2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets one byte to 0xff and clears specific bits in three other global bytes.
 * summary:
 *   The function writes 0xff to DAT_0003c493 and performs bitwise AND operations on
 *   DAT_0003c4de (mask 0xef), DAT_0003c588 (mask 0x9f), and DAT_0003c181 (mask 0x3f). It
 *   has no callees and only modifies these four global variables. The specific roles of
 *   these globals are not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) ae_clear_four_status_flags_b(void)

{
  IO8(0x3c493) = 0xff;
  BITS8(0x3c4de).b4 = 0;
  IO8(0x3c588) = IO8(0x3c588) & 0x9f;
  IO8(0x3c181) = IO8(0x3c181) & 0x3f;
  return;
}

/* @k10d handle_key_event_flags @ 0x000c5312
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Processes a key event code stored in DAT_0003c492 by updating state flags and
 *   dispatching to handler functions.
 * summary:
 *   The function branches on the value of DAT_0003c492 (likely a key code or event ID). For
 *   specific ae_values (0x0b, 0x0c, 0x0f, 0x0d, 0x16, 0x01, 0x02, 0x03, 0x00), it modifies
 *   several state bytes (DAT_0003c493, DAT_0003c4de, DAT_0003c588, DAT_0003c181) using
 *   bitwise operations. It calls ae_dispatch_on_state_value in most branches, and
 *   then conditionally calls either ae_update_clamped_value_and_flags or
 *   ae_compute_clamped_offset_and_update_registers based on whether DAT_0003c440 equals 0x07.
 *   The exact meaning of the state variables and the specific key codes is not determinable
 *   from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) ae_update_state_word_and_dispatch_flags(void)

{
  if (((IO8(0x3c492) == '\v') || (IO8(0x3c492) == '\f')) || (IO8(0x3c492) == '\x0f')) {
    IO8(0x3c493) = 0xff;
    BITS8(0x3c4de).b4 = 0;
    BITS8(0x3c588).b5 = 0;
    ae_dispatch_on_state_value();
    if (IO8(0x3c440) == '\a') {
      ae_update_clamped_value_and_flags();
    }
    else {
      ae_compute_clamped_offset_and_update_registers();
    }
  }
  else if ((IO8(0x3c492) == '\r') || (IO8(0x3c492) == '\x16')) {
    IO8(0x3c493) = 0xff;
    BITS8(0x3c4de).b4 = 0;
    BITS8(0x3c588).b5 = 0;
  }
  else if ((IO8(0x3c492) == '\x01') || ((IO8(0x3c492) == '\x02' || (IO8(0x3c492) == '\x03')))) {
    IO8(0x3c492) = '\x01';
    IO8(0x3c493) = 8;
    IO8(0x3c588) = IO8(0x3c588) & 0xdf | 0x40;
    IO8(0x3c181) = IO8(0x3c181) & 0x7f;
    IO8(0x3c4de) = IO8(0x3c4de) | 0x10;
    ae_dispatch_on_state_value();
    if (IO8(0x3c440) == '\a') {
      ae_update_clamped_value_and_flags();
    }
    else {
      ae_compute_clamped_offset_and_update_registers();
    }
  }
  else if (IO8(0x3c492) == '\0') {
    IO8(0x3c492) = '\0';
    IO8(0x3c493) = 8;
    IO8(0x3c588) = IO8(0x3c588) & 0xdf | 0x40;
    IO8(0x3c181) = IO8(0x3c181) & 0x7f | 0x40;
    IO8(0x3c4de) = IO8(0x3c4de) | 0x10;
    ae_dispatch_on_state_value();
    if (IO8(0x3c440) == '\a') {
      ae_update_clamped_value_and_flags();
    }
    else {
      ae_compute_clamped_offset_and_update_registers();
    }
  }
  return;
}

/* @k10d handle_key_event_000c53f2 @ 0x000c53f2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Processes a key code stored in DAT_0003c492 by updating state flags and dispatching to
 *   a handler.
 * summary:
 *   The function branches on the value of DAT_0003c492 (likely a key code or event ID). For
 *   specific ae_values (0x0b, 0x0c, 0x0f, 0x0d, 0x16, 0x00, 0x01, 0x10, 0x02, 0x03), it
 *   modifies several state bytes (DAT_0003c493, DAT_0003c4de, DAT_0003c588, DAT_0003c181)
 *   and calls ae_dispatch_on_state_value. It then calls either
 *   ae_update_clamped_value_and_flags or ae_compute_clamped_offset_and_update_registers based on
 *   DAT_0003c440. The specific key mappings and the roles of the callees are not verified.
 * @end */
void __attribute__((noinline, noipa)) ae_update_state_word_and_dispatch_b(void)

{
  if (((IO8(0x3c492) == '\v') || (IO8(0x3c492) == '\f')) || (IO8(0x3c492) == '\x0f')) {
    IO8(0x3c493) = 0xff;
    BITS8(0x3c4de).b4 = 0;
    BITS8(0x3c588).b5 = 0;
    ae_dispatch_on_state_value();
    if (IO8(0x3c440) == '\a') {
      ae_update_clamped_value_and_flags();
    }
    else {
      ae_compute_clamped_offset_and_update_registers();
    }
  }
  else if ((IO8(0x3c492) == '\r') || (IO8(0x3c492) == '\x16')) {
    IO8(0x3c493) = 0xff;
    BITS8(0x3c4de).b4 = 0;
    BITS8(0x3c588).b5 = 0;
  }
  else if (IO8(0x3c492) == '\0') {
    IO8(0x3c493) = 8;
    IO8(0x3c588) = IO8(0x3c588) & 0x9f;
    IO8(0x3c181) = IO8(0x3c181) & 0x7f;
    IO8(0x3c4de) = IO8(0x3c4de) | 0x10;
    ae_dispatch_on_state_value();
    if (IO8(0x3c440) == '\a') {
      ae_update_clamped_value_and_flags();
    }
    else {
      ae_compute_clamped_offset_and_update_registers();
    }
  }
  else if (((IO8(0x3c492) == '\x01') || (IO8(0x3c492) == '\x10')) ||
          ((IO8(0x3c492) == '\x02' || (IO8(0x3c492) == '\x03')))) {
    IO8(0x3c492) = '\x01';
    IO8(0x3c493) = 8;
    IO8(0x3c588) = IO8(0x3c588) & 0xdf | 0x40;
    IO8(0x3c181) = IO8(0x3c181) & 0x7f;
    IO8(0x3c4de) = IO8(0x3c4de) | 0x10;
    ae_dispatch_on_state_value();
    if (IO8(0x3c440) == '\a') {
      ae_update_clamped_value_and_flags();
    }
    else {
      ae_compute_clamped_offset_and_update_registers();
    }
  }
  else {
    ae_dispatch_on_state_value();
    if (IO8(0x3c440) == '\a') {
      ae_update_clamped_value_and_flags();
    }
    else {
      ae_compute_clamped_offset_and_update_registers();
    }
  }
  return;
}

/* @k10d clear_flag_if_state_in_set @ 0x000c54f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears two specific bits in two byte globals if a state byte holds one of four ae_values.
 * summary:
 *   Checks if DAT_0003c492 equals 0x0e, 0x14, 0x07, or 0x13. If true, sets DAT_0003c493 to
 *   0xff, clears bit 1 (0x02) of DAT_0003c4de, and clears bit 1 (0x02) of DAT_0003c588. No
 *   callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) ae_clear_flag_if_state_in_set(void)

{
  if ((((IO8(0x3c492) == '\x0e') || (IO8(0x3c492) == '\x14')) || (IO8(0x3c492) == '\a')) ||
     (IO8(0x3c492) == '\x13')) {
    IO8(0x3c493) = 0xff;
    BITS8(0x3c4de).b4 = 0;
    BITS8(0x3c588).b5 = 0;
  }
  return;
}
