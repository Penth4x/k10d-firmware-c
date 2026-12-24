/* lens_ops_2.c - Companion Lens Operations Part 2 (0xe0776..0xe0ec6)
 * Consolidated from 21 single-function .c files.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d lens_update_status_flag_bits @ 0x000e0776
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates specific bits in DAT_0003c123 based on conditions in other status bytes and
 *   returns a bit from DAT_0003c133.
 * summary:
 *   The function checks bit 7 of DAT_0003c127 and bit 0 of DAT_0003c02f to determine which
 *   branch to take. It conditionally calls lens_clear_flag_call_handler or
 *   lens_check_set_flag_pair and then sets or clears bits 7 and 5 of DAT_0003c123 based on
 *   values in DAT_0003c12d, DAT_0003f283, and DAT_0003c128. Finally, it returns bit 0 of
 *   DAT_0003c133.
 * @end */
byte lens_update_status_flag_bits(void)

{
  if ((BITS8(0x3c127).b7 != 0)) {
    if ((BITS8(0x3c02f).b0 == 0)) {
      if ((BITS8(0x3c128).b7 != 0)) {
        lens_clear_flag_call_handler();
        if ((IO8(0x3c12d) & 0x10) == 0) {
          IO8(0x3c123) = IO8(0x3c123) & 0x7f;
        }
        else {
          IO8(0x3c123) = IO8(0x3c123) | 0x80;
        }
      }
      if ((BITS8(0x3f283).b3 == 0) || ((IO8(0x3c12d) & 8) == 0)) {
        IO8(0x3c123) = IO8(0x3c123) & 0xdf;
      }
      else {
        IO8(0x3c123) = IO8(0x3c123) | 0x20;
      }
    }
    else {
      if ((BITS8(0x3c128).b7 != 0)) {
        lens_check_set_flag_pair();
        IO8(0x3c123) = IO8(0x3c123) & 0x7f;
      }
      IO8(0x3c123) = IO8(0x3c123) & 0xdf;
    }
  }
  return IO8(0x3c133) & 1;
}

/* @k10d lens_clear_flag_and_call_handler @ 0x000e07d8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_clear_flag_and_call_handler(void)

{
  lens_clear_flag_three_conditions();
  lens_clear_flag_call_handler();
  return;
}

/* @k10d lens_clear_flag_three_conditions @ 0x000e07e2
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Checks three bit flags in DAT_0003c127/128/132 and clears DAT_0003c132 while calling
 *   dispatch_event_if_enabled_000e155a if all are set.
 * summary:
 *   Tests bit 5 of DAT_0003c127, bit 7 of DAT_0003c128, and bit 3 of DAT_0003c132. If all
 *   three are set, it zeroes DAT_0003c132 and calls dispatch_event_if_enabled_000e155a with
 *   arguments 0x91, a pointer to DAT_0003c132, and 1. The role of the DAT globals and
 *   dispatch_event_if_enabled_000e155a is not determinable from the given information.
 * @end */
void lens_clear_flag_three_conditions(void)

{
  if ((((BITS8(0x3c127).b5 != 0)) && ((BITS8(0x3c128).b7 != 0))) && ((BITS8(0x3c132).b3 != 0))) {
    IO8(0x3c132) = 0;
    dispatch_event_if_enabled_000e155a(0x91,(uint32_t)&DAT_0003c132,1);
  }
  return;
}

/* @k10d lens_clear_flag_call_handler @ 0x000e0812
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks three global flag bits and, if all set, clears one and calls
 *   check_key_and_dispatch with arguments 0xb9 and 0.
 * summary:
 *   The function tests bit 7 of DAT_0003c127, bit 7 of DAT_0003c128, and bit 0 of
 *   DAT_0003c133. If all three conditions are true, it sets DAT_0003c133 to 0 and invokes
 *   check_key_and_dispatch(0xb9, 0). The role of the DAT_0003c1xx globals and the callee is
 *   not determinable from the provided context.
 * @end */
void lens_clear_flag_call_handler(void)

{
  if ((((BITS8(0x3c127).b7 != 0)) && ((BITS8(0x3c128).b7 != 0))) && ((BITS8(0x3c133).b0 != 0))) {
    IO8(0x3c133) = 0;
    check_key_and_dispatch(0xb9,0);
  }
  return;
}

/* @k10d lens_check_set_flag_bits_pair @ 0x000e0842
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_check_set_flag_bits_pair(void)

{
  lens_check_set_flag_bits();
  lens_check_set_flag_pair();
  return;
}

/* @k10d lens_check_set_flag_bits @ 0x000e084c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks three specific bits in global variables and sets a flag if conditions are met.
 * summary:
 *   The function tests bit 5 of DAT_0003c127, bit 7 of DAT_0003c128, and bit 3 of
 *   DAT_0003c132. If the first two are set and the third is clear, it sets DAT_0003c132 to
 *   0xc and calls dispatch_event_if_enabled_000e155a with arguments 0x91, a pointer to
 *   DAT_0003c132, and 1. The role of the global variables and the callee is not
 *   determinable from the provided context.
 * @end */
void lens_check_set_flag_bits(void)

{
  if ((((BITS8(0x3c127).b5 != 0)) && ((BITS8(0x3c128).b7 != 0))) && ((BITS8(0x3c132).b3 == 0))) {
    IO8(0x3c132) = 0xc;
    dispatch_event_if_enabled_000e155a(0x91,(uint32_t)&DAT_0003c132,1);
  }
  return;
}

/* @k10d lens_check_set_flag_pair @ 0x000e087c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks two high-bit flags and a low-bit state, then sets the state to 3 and calls a
 *   helper.
 * summary:
 *   The function tests if bits 7 of DAT_0003c127 and DAT_0003c128 are set, and bit 0 of
 *   DAT_0003c133 is clear. If true, it sets DAT_0003c133 to 3 and calls
 *   check_key_and_dispatch with arguments 0xb9 and 3. The specific roles of these data
 *   globals and the callee are not determinable from the provided context.
 * @end */
void lens_check_set_flag_pair(void)

{
  if ((((BITS8(0x3c127).b7 != 0)) && ((BITS8(0x3c128).b7 != 0))) && ((BITS8(0x3c133).b0 == 0))) {
    IO8(0x3c133) = 3;
    check_key_and_dispatch(0xb9,3);
  }
  return;
}

/* @k10d lens_call_four_helpers @ 0x000e092c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Invokes four other functions in sequence with no local logic.
 * summary:
 *   The function acts as a simple wrapper that calls clear_bit2_and_bit7_flags,
 *   clear_flag_bit1_in_global, lens_read_3c008, and lens_reset_state_block (with argument
 *   2). It contains no data manipulation, memory access, or conditional branching. The
 *   specific roles of the callees are unknown, so the overall purpose cannot be determined
 *   beyond this sequence of calls.
 * @end */
void lens_call_four_helpers(void)

{
  clear_bit2_and_bit7_flags();
  clear_flag_bit1_in_global();
  lens_read_3c008();
  lens_reset_state_block(2);
  return;
}

/* @k10d lens_read_3c008 @ 0x000e0944
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_read_3c008(void)

{
  if ((BITS8(0x3c008).b7 != 0)) {
    write_masked_field_and_call_two_routines(0x17,0xf0);
    write_masked_field_and_call_two_routines(0x17,0xc0);
    write_masked_field_and_call_two_routines(0x17,0);
  }
  write_masked_field_and_call_two_routines(7,IO8(0x3c008) & 3);
  lens_clear_set_flag_403_b4();
  return;
}

/* @k10d lens_reset_state_block @ 0x000e098a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears a block of state variables based on the value of param_1.
 * summary:
 *   The function branches on param_1 (0, 1, 2, or other) to selectively zero out or modify
 *   a series of global variables in the 0x0003c1xx range. It performs bitwise operations on
 *   _DAT_0003c122 and _DAT_0003c126 and sets _DAT_0003c12a, _DAT_0003c12c, and others to
 *   zero. No external functions are called.
 * @end */
void lens_reset_state_block(int param_1)

{
  ushort uVar1;
  undefined1 uVar2;
  
  uVar1 = IO16(0x3c126);
  if (param_1 == 1) {
    IO16(0x3c122) = 0;
  }
  else {
    IO16(0x3c124) = IO16(0x3c126);
    IO16(0x3c126) = 0;
    if (param_1 == 0) {
      IO16(0x3c122) = IO16(0x3c122) & 0xff01;
      if ((uVar1 & 0x11ff) != 8) {
        IO16(0x3c12a) = 0;
      }
    }
    else {
      if (param_1 == 2) {
        IO16(0x3c122) = 0;
      }
      else {
        IO16(0x3c126) = 4;
        if ((uVar1 & 0x80) == 0) {
          uVar2 = 2;
        }
        else {
          uVar2 = 4;
        }
        IO16(0x3c122) = CONCAT11(IO16(0x3c122),uVar2);
      }
      IO16(0x3c12a) = 0;
    }
    if ((IO16(0x3c142) & 0x40) == 0) {
      IO8(0x3c128) = 0;
    }
    IO16(0x3c12c) = 0;
    IO16(0x3c12e) = 0;
    IO16(0x3c130) = 0;
    IO16(0x3c132) = 0;
  }
  if (param_1 != 0) {
    IO8(0x3c107) = 0;
    IO8(0x3c110) = 0xff;
    IO8(0x3c113) = 0;
    IO8(0x3c114) = 0;
    if ((IO16(0x3c124) & 0x11ff) != 8) {
      IO8(0x3c115) = 0;
      IO16(0x3c116) = 0;
    }
    IO16(0x3c118) = 0;
    IO16(0x3c11a) = 0;
    IO16(0x3c11c) = 0;
    IO16(0x3c11e) = 0;
    IO16(0x3c142) = 0;
  }
  return;
}


/* @k10d lens_update_status_flags_call @ 0x000e0b78
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Modifies several global flag bytes based on bit tests and calls four helper functions
 *   with specific arguments.
 * summary:
 *   The function clears and sets bits in DAT_00000403 and DAT_00000503. It calls
 *   write_byte_to_ram_and_call_two_routines and write_masked_field_and_call_two_routines
 *   with arguments derived from DAT_0003c008. It then updates DAT_0003c129 by testing bits
 *   in DAT_00000003 and DAT_0003c002, and finally masks it with DAT_0003c004. It calls
 *   write_nibble_to_ram_region twice and conditionally calls busy_wait_on_mode_flag if
 *   DAT_00000484 is 2.
 * @end */
void lens_update_status_flags_call(void)

{
  byte bVar1;
  signed char cVar2;
  
  BITS8(0x403).b4 = 0;
  BITS8(0x403).b7 = 0;
  BITS8(0x503).b4 = 1;
  BITS8(0x503).b7 = 1;
  write_byte_to_ram_and_call_two_routines(7,IO8(0x3c008) & 3 | 4);
  write_masked_field_and_call_two_routines(0x18,0xd0);
  bVar1 = IO8(0x3);
  if ((bVar1 & 0x1f) >> 4 == 0) {
    IO8(0x3c129) = IO8(0x3c129) & 0xfd;
  }
  else {
    IO8(0x3c129) = IO8(0x3c129) | 2;
  }
  cVar2 = IO8(0x3);
  if (cVar2 < '\0') {
    IO8(0x3c129) = IO8(0x3c129) | 4;
  }
  else {
    IO8(0x3c129) = IO8(0x3c129) & 0xfb;
  }
  write_nibble_to_ram_region(0x14);
  write_masked_field_and_call_two_routines(7,IO8(0x3c008) | 0xc);
  write_nibble_to_ram_region(0x12);
  write_masked_field_and_call_two_routines(0x18,0xf0);
  if ((BITS8(0x3c002).b5 == 0)) {
    IO8(0x3c129) = IO8(0x3c129) & 0xfe;
  }
  else {
    IO8(0x3c129) = IO8(0x3c129) | 1;
  }
  IO8(0x3c129) = IO8(0x3c004) & 0x70 | IO8(0x3c129) & 7;
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    cc_busy_wait_on_mode_flag(0x34);
  }
  write_nibble_to_ram_region(0x14);
  return;
}

/* @k10d lens_read_3c008_2 @ 0x000e0c4e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_read_3c008_2(void)

{
  write_masked_field_and_call_two_routines(7,IO8(0x3c008) & 3);
  lens_clear_set_flag_403_b4();
  return;
}

/* @k10d lens_initialize_system_state @ 0x000e0c6e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Resets multiple global state variables and calls initialization routines to prepare the
 *   system for operation.
 * summary:
 *   The function calls write_masked_field_and_call_two_routines with specific parameters,
 *   conditionally calls busy_wait_on_mode_flag based on DAT_00000484, and invokes
 *   pa_read_3c012 and toggle_ram_flag_bit5. It then sets several global variables
 *   (DAT_00000067, DAT_00000063, DAT_00000062, DAT_00000060, _DAT_00000064) to specific
 *   values and modifies bit flags in DAT_00000420, bRam00000000, and DAT_00000400. The
 *   logic branches on the lower two bits of DAT_00000484 to determine specific register
 *   values.
 * @end */
void lens_initialize_system_state(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  write_masked_field_and_call_two_routines(0x17,0x30);
  write_masked_field_and_call_two_routines(0x17,0xf0);
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    cc_busy_wait_on_mode_flag(0x41);
  }
  pa_read_3c012(8);
  write_masked_field_and_call_two_routines(0x17,0xe0);
  uVar2 = IO8(0x420);
  IO8(0x420) = 0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xe0 | 0x1f;
  toggle_ram_flag_bit5();
  IO8(0x420) = uVar2;
  IO8(0x67) = 0;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x13;
  IO8(0x60) = 4;
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    IO16(0x64) = 0xff;
    cc_busy_wait_on_mode_flag(0xdc);
  }
  else {
    IO16(0x64) = 0xf;
  }
  IO8(0x420) = 6;
  IO8(0x67) = 2;
  BITS8(0x400).b2 = 1;
  BITS8(0x400).b0 = 0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  return;
}

/* @k10d lens_write_zero @ 0x000e0d2a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_write_zero(void)

{
  byte bVar1;
  
  lens_set_ram_flags_counters();
  cc_call_subroutine_with_100();
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    cc_call_subroutine_with_100();
  }
  write_masked_field_and_call_two_routines(0x17,0xf0);
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    cc_busy_wait_on_mode_flag(0x24);
  }
  write_masked_field_and_call_two_routines(0x17,0xe0);
  pa_read_3c012(8);
  update_ram_byte_bits(0x1f);
  BITS8(0x400).b0 = 0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  return;
}


/* @k10d lens_set_ram_flags_counters @ 0x000e0dd8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets specific bits in two RAM flags and initializes several adjacent RAM variables to
 *   fixed values.
 * summary:
 *   The function performs a series of direct writes to RAM addresses. It sets bit 6 of
 *   bRam00000000 and bits 0 and 2 of DAT_00000400. It then zeroes DAT_00000420,
 *   DAT_00000067, and DAT_00000060, while setting DAT_00000062 to 0x10 and DAT_00000063 to
 *   0xb2. No MMIO operations or function calls are present.
 * @end */
void lens_set_ram_flags_counters(void)

{
  byte bVar1;
  
  BITS8(0x0).b6 = 1;
  BITS8(0x400).b0 = 1;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 4;
  IO8(0x420) = 0;
  IO8(0x67) = 0;
  IO8(0x62) = 0x10;
  IO8(0x63) = 0xb2;
  IO8(0x60) = 0;
  return;
}

/* @k10d lens_initialize_unknown_state @ 0x000e0e08
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a fixed set of small integer constants to several low-address global variables.
 * summary:
 *   The function unconditionally sets DAT_00000063, DAT_00000062, DAT_00000060,
 *   DAT_00000420, and DAT_00000067 to specific values. It conditionally sets _DAT_00000064
 *   to either 0x1f or 3 based on the lower two bits of DAT_00000484. No memory-mapped I/O,
 *   function calls, or complex logic are present, suggesting a simple state or
 *   configuration initialization routine.
 * @end */
void lens_initialize_unknown_state(void)

{
  byte bVar1;
  
  IO8(0x67) = 0;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x13;
  IO8(0x60) = 4;
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    IO16(0x64) = 0x1f;
  }
  else {
    IO16(0x64) = 3;
  }
  IO8(0x420) = 6;
  IO8(0x67) = 2;
  return;
}

/* @k10d lens_dispatch_on_status_flags @ 0x000e0e4c
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Reads a status byte and branches to one of two handler routines based on flag
 *   conditions.
 * summary:
 *   The function calls compute_index_from_mode with 0x180, then stores the result of
 *   wait_for_flag_and_store_byte(0xff) into DAT_0003c100. It evaluates a compound condition
 *   involving DAT_0003c125, DAT_0003c124, and the newly read value. If the condition is
 *   true, it calls lens_read_bytes_ready_wait; otherwise, it calls
 *   lens_initialize_unknown_state, call_subroutine_with_0x1e, and
 *   lens_fill_buffer_repeated_byte. The specific meaning of the flags and handlers is not
 *   determinable from the provided context.
 * @end */
void lens_dispatch_on_status_flags(void)

{
  cc_compute_index_from_mode(0x180);
  IO8(0x3c100) = wait_for_flag_and_store_byte(0xff);
  if (((((IO8(0x3c125) & 0x10) == 0) || ((IO8(0x3c100) & 7) != 0)) &&
      (((IO8(0x3c125) & 1) == 0 || (IO8(0x3c100) != 0xff)))) &&
     (((BITS8(0x3c124).b1 == 0) || (IO8(0x3c100) != 0x30)))) {
    lens_read_bytes_ready_wait((volatile void *)&DAT_0003c101,0x12);
  }
  else {
    lens_initialize_unknown_state();
    cc_call_subroutine_with_0x1e();
    lens_fill_buffer_repeated_byte((volatile void *)&DAT_0003c101,0x12);
  }
  return;
}

/* @k10d lens_init_state_fill_buffer_3c113 @ 0x000e0eb0
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_init_state_fill_buffer_3c113(void)

{
  lens_initialize_unknown_state();
  cc_call_subroutine_with_0x1e();
  lens_fill_buffer_repeated_byte((volatile void *)&DAT_0003c113,0xd);
  return;
}

/* @k10d lens_init_state_fill_buffer_3c100 @ 0x000e0ec6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void lens_init_state_fill_buffer_3c100(void)

{
  lens_initialize_unknown_state();
  cc_call_subroutine_with_0x1e();
  lens_fill_buffer_repeated_byte((volatile void *)&DAT_0003c100,0x20);
  return;
}
