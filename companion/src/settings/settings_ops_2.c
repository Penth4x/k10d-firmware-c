/* settings_ops_2.c - Companion Settings Operations Part 2 (0xf30e6..0xf3d70)
 * Consolidated from 25 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d write_ram_config_bytes @ 0x000f30e6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Writes a fixed set of ae_values to low RAM globals and adjusts two bit flags.
 * summary:
 *   Sets DAT_00000063, DAT_00000062, DAT_00000060, DAT_00000420, and DAT_00000067 to
 *   constants. Sets _DAT_00000064 to 0x1f or 3 based on bits 0-1 of DAT_00000484. Clears
 *   bit 2 of DAT_00000400 and bit 6 of bRam00000000. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) write_ram_config_bytes(void)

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
  BITS8(0x400).b2 = 1;
  BITS8(0x400).b0 = 0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  return;
}

/* @k10d configure_two_parameter_state @ 0x000f3138
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Calls two setup routines, then branches on param_1 and param_2 to invoke three
 *   additional configuration functions.
 * summary:
 *   The function unconditionally calls wait_if_flag_is_two and lens_set_ram_flags_counters.
 *   It then calls write_masked_field_and_call_two_routines with arguments 0x17 and either
 *   0xe0 or 0xf0 depending on whether param_1 is zero. If param_2 is non-zero, it
 *   additionally calls update_ram_byte_bits with 0x1f and write_ram_config_bytes. No memory
 *   writes or MMIO operations are visible in this function itself.
 * @end */
void __attribute__((noinline, noipa)) configure_two_parameter_state(int param_1,int param_2)

{
  cc_wait_if_flag_is_two();
  lens_set_ram_flags_counters();
  if (param_1 == 0) {
    write_masked_field_and_call_two_routines(0x17,0xe0);
  }
  else {
    write_masked_field_and_call_two_routines(0x17,0xf0);
  }
  if (param_2 != 0) {
    update_ram_byte_bits(0x1f);
    write_ram_config_bytes();
  }
  return;
}

/* @k10d clear_bit_and_set_flag @ 0x000f317e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears bit 4 of DAT_00000403, sets bit 4 of DAT_00000503, and conditionally sets bit 6
 *   of DAT_0003c143.
 * summary:
 *   Calls configure_two_parameter_state with arguments (1,0). Performs bitwise operations
 *   on three global variables: clears bit 4 (0x10) of DAT_00000403, sets bit 4 (0x10) of
 *   DAT_00000503, and if DAT_0003c122 is 8 or 9, calls lens_handler_0e1798 and sets bit 6 (0x40)
 *   of DAT_0003c143. The role of the global variables is not determinable from the
 *   pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) clear_bit_and_set_flag(void)

{
  byte bVar1;
  
  configure_two_parameter_state(1,0);
  BITS8(0x403).b4 = 0;
  bVar1 = IO8(0x503);
  IO8(0x503) = bVar1 | 0x10;
  if ((IO8(0x3c122) != '\0') && ((IO8(0x3c122) == '\b' || (IO8(0x3c122) == '\t')))) {
    lens_clear_flags_and_reset_state();
    BITS8(0x3c143).b6 = 1;
  }
  return;
}

/* @k10d write_conditional_byte_to_0x89 @ 0x000f31bc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally writes a single byte to address 0x89 based on flag checks and a selector
 *   value.
 * summary:
 *   Checks three global flags (DAT_0003c126, DAT_0003c143, DAT_00000008). If all are set,
 *   it determines a byte value for DAT_0003c13c based on DAT_0003c003 and DAT_0003c060,
 *   then calls send_two_byte_command_with_payload to write that byte to offset 0x89. The
 *   specific meaning of the flags and the target address 0x89 is not determinable from the
 *   provided context.
 * @end */
void __attribute__((noinline, noipa)) write_conditional_byte_to_0x89(void)

{
  byte bVar1;
  
  if ((((BITS8(0x3c126).b5 != 0)) && ((BITS8(0x3c143).b6 != 0))) &&
     (bVar1 = IO8(0x8), (bVar1 & 2) != 0)) {
    if ((BITS8(0x3c003).b4 != 0) && (IO8(0x3c060) == '\x03')) {
      IO8(0x3c13c) = IO8(0x3c1ef);
    }
    else if ((BITS8(0x3c003).b4 != 0) && (IO8(0x3c060) == '\x02')) {
      IO8(0x3c13c) = IO8(0x3c1ee);
    }
    else {
      IO8(0x3c13c) = 0x53;
    }
    send_two_byte_command_with_payload(0x89,0x24,(volatile void *)&DAT_0003c13c,1);
  }
  return;
}

/* @k10d reset_state_flags_and_call_initializers_000f3220 @ 0x000f3220
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Calls three helper functions and clears or masks several global state variables.
 * summary:
 *   The function invokes clear_status_flag_bytes_000f329e, clear_flag_if_value_4_or_5, and
 *   clear_byte_range_at_0x3c390 in sequence. It sets DAT_0003c041 and DAT_0003c49a to 0,
 *   masks DAT_0003c4d7 with 0x3f, sets bits in DAT_0003c410 (clearing all but bit 0, then
 *   setting 0x2c), and clears DAT_0003c411. The specific roles of the DAT globals and
 *   callees are unknown.
 * @end */
void __attribute__((noinline, noipa)) reset_state_flags_and_call_initializers(void)

{
  clear_status_flag_bytes();
  clear_flag_if_value_4_or_5();
  IO8(0x3c041) = 0;
  IO8(0x3c49a) = 0;
  IO8(0x3c4d7) = IO8(0x3c4d7) & 0x3f;
  clear_byte_range_at_0x3c390();
  IO8(0x3c410) = IO8(0x3c410) & 1 | 0x2c;
  IO8(0x3c411) = 0;
  return;
}

/* @k10d clear_and_mask_state_flags @ 0x000f3260
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Resets several DAT globals to zero and applies specific bit masks to others.
 * summary:
 *   Calls clear_status_flag_bytes_000f329e, then sets DAT_0003c041 and DAT_0003c49a to 0.
 *   Masks DAT_0003c4d7 with 0x3f and DAT_0003c410 with 1 before ORing with 0x2c. Calls
 *   clear_byte_range_at_0x3c390 and sets DAT_0003c411 to 0. The specific roles of these DAT
 *   globals are not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) clear_and_mask_state_flags(void)

{
  clear_status_flag_bytes();
  IO8(0x3c041) = 0;
  IO8(0x3c49a) = 0;
  IO8(0x3c4d7) = IO8(0x3c4d7) & 0x3f;
  clear_byte_range_at_0x3c390();
  IO8(0x3c410) = IO8(0x3c410) & 1 | 0x2c;
  IO8(0x3c411) = 0;
  return;
}

/* @k10d clear_status_flag_bytes_000f329e @ 0x000f329e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Zeroes a set of byte fields in two DAT blocks while preserving specific bits in two
 *   others.
 * summary:
 *   The function writes zero to a series of consecutive bytes at DAT_0003c4d0 through
 *   DAT_0003c4d7, DAT_0003c4db, DAT_0003c4de, DAT_0003c4df, DAT_0003c37d, and DAT_0003c37e.
 *   It masks DAT_0003c4d5 with 0x20 and DAT_0003c330 with 0xcf, clearing all other bits in
 *   those bytes. No MMIO writes or function calls are made; the role of the DAT globals is
 *   not determinable from the code alone.
 * @end */
void __attribute__((noinline, noipa)) clear_status_flag_bytes(void)

{
  IO8(0x3c4d0) = 0;
  IO8(0x3c4d1) = 0;
  IO8(0x3c4d2) = 0;
  IO8(0x3c4d3) = 0;
  IO8(0x3c4d4) = 0;
  IO8(0x3c4d5) = IO8(0x3c4d5) & 0x20;
  IO8(0x3c4d6) = 0;
  IO8(0x3c4d7) = 0;
  IO8(0x3c4db) = 0;
  IO8(0x3c4de) = 0;
  IO8(0x3c4df) = 0;
  IO8(0x3c37d) = 0;
  IO8(0x3c37e) = 0;
  IO8(0x3c330) = IO8(0x3c330) & 0xcf;
  return;
}

/* @k10d clear_flag_if_value_4_or_5 @ 0x000f3314
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Resets DAT_0003c440 and DAT_0003c441 to zero if DAT_0003c440 is 4 or 5.
 * summary:
 *   Checks the byte at DAT_0003c440; if it equals 0x04 or 0x05, it sets DAT_0003c440 to 0
 *   and DAT_0003c441 to 0. No other side effects or callees are present. The role of the
 *   underlying state is not determinable from the code alone.
 * @end */
void __attribute__((noinline, noipa)) clear_flag_if_value_4_or_5(void)

{
  if ((IO8(0x3c440) == '\x04') || (IO8(0x3c440) == '\x05')) {
    IO8(0x3c440) = '\0';
    IO8(0x3c441) = 0;
  }
  return;
}

/* @k10d clear_byte_range_at_0x3c390 @ 0x000f3332
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets a series of individual bytes in the 0x3c390-0x3c41e range to zero.
 * summary:
 *   The function performs a sequence of direct memory writes, setting specific byte offsets
 *   within the DAT_0003c390 to DAT_0003c41e region to 0. It does not call any other
 *   functions and has no other side effects. The specific purpose of this memory region is
 *   not determinable from the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) clear_byte_range_at_0x3c390(void)

{
  IO8(0x3c390) = 0;
  IO8(0x3c391) = 0;
  IO8(0x3c392) = 0;
  IO8(0x3c393) = 0;
  IO8(0x3c394) = 0;
  IO8(0x3c395) = 0;
  IO8(0x3c396) = 0;
  IO8(0x3c39b) = 0;
  IO8(0x3c39c) = 0;
  IO8(0x3c39d) = 0;
  IO8(0x3c39e) = 0;
  IO8(0x3c39f) = 0;
  IO8(0x3c3a0) = 0;
  IO8(0x3c3c9) = 0;
  IO8(0x3c3ca) = 0;
  IO8(0x3c412) = 0;
  IO8(0x3c413) = 0;
  IO8(0x3c414) = 0;
  IO8(0x3c415) = 0;
  IO8(0x3c416) = 0;
  IO8(0x3c417) = 0;
  IO8(0x3c418) = 0;
  IO8(0x3c419) = 0;
  IO8(0x3c41a) = 0;
  IO8(0x3c41b) = 0;
  IO8(0x3c41c) = 0;
  IO8(0x3c41d) = 0;
  IO8(0x3c41e) = 0;
  return;
}

/* @k10d update_state_variables_on_mode_change @ 0x000f3414
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Updates a cluster of state variables and flag bits when a mode indicator differs from a
 *   derived status value.
 * summary:
 *   The function selects a parameter (0x40 or 0x48) based on bit 7 of DAT_0003f324. It
 *   compares DAT_0003c3ac against a value derived from DAT_0003c4d5; if they differ, it
 *   resets DAT_0003c49a, masks DAT_0003c4d7, and calls add_signed_offset_by_mode or
 *   add_byte_offset_by_mode (depending on whether DAT_0003c3ac is zero) to update several
 *   DAT_0003c4xx variables, followed by calls to clamp_value_to_range_000d9ac0. Finally, it
 *   sets or clears bit 5 of DAT_0003c4d5 based on bit 0 of DAT_0003c3ac.
 * @end */
void __attribute__((noinline, noipa)) update_state_variables_on_mode_change(void)

{
  undefined2 uStack_1a;
  
  if ((BITS8(0x3f324).b7 == 0)) {
    uStack_1a = 0x40;
  }
  else {
    uStack_1a = 0x48;
  }
  if ((int)IO8(0x3c3ac) != -((int)((uint)IO8(0x3c4d5) << 0x1a) >> 0x1f)) {
    IO8(0x3c49a) = 0;
    IO8(0x3c4d7) = IO8(0x3c4d7) & 0x3f;
    if (IO8(0x3c3ac) == 0) {
      IO8(0x3c47e) = add_signed_offset_by_mode(IO8(0x3c47e),0);
      IO8(0x3c481) = add_signed_offset_by_mode(IO8(0x3c481),0);
      IO8(0x3c48b) = add_signed_offset_by_mode(IO8(0x3c48b),1);
      IO8(0x3c48b) = afs_clamp_value_to_range(IO8(0x3c48b),0x28,0x58);
      IO8(0x3c488) = add_signed_offset_by_mode(IO8(0x3c488),3);
    }
    else {
      IO8(0x3c47e) = add_byte_offset_by_mode(IO8(0x3c47e),0);
      IO8(0x3c481) = add_byte_offset_by_mode(IO8(0x3c481),0);
      IO8(0x3c48b) = add_byte_offset_by_mode(IO8(0x3c48b),1);
      IO8(0x3c48b) = afs_clamp_value_to_range(IO8(0x3c48b),0x30,0x50);
      IO8(0x3c488) = add_byte_offset_by_mode(IO8(0x3c488),3);
    }
    IO8(0x3c47e) = afs_clamp_value_to_range(IO8(0x3c47e),0x1c,0xa4);
    IO8(0x3c481) = afs_clamp_value_to_range(IO8(0x3c481),IO8(0x3c576),IO8(0x3c577));
    IO8(0x3c488) = afs_clamp_value_to_range(IO8(0x3c488),0x20,uStack_1a);
  }
  if ((IO8(0x3c3ac) & 1) == 0) {
    BITS8(0x3c4d5).b5 = 0;
  }
  else {
    BITS8(0x3c4d5).b5 = 1;
  }
  return;
}

/* @k10d add_signed_offset_by_mode @ 0x000f351a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Adds a signed byte offset selected by a mode index to a base value, returning the low 8
 *   bits.
 * summary:
 *   Selects one of three 8-byte lookup tables (DAT_000fc83c, DAT_000fc844, DAT_000fc84c)
 *   based on param_2 and a threshold on param_1, then indexes by param_1 & 7. The selected
 *   byte is sign-extended and added to param_1, with the result masked to 8 bits. No
 *   callees are invoked; the function is a pure arithmetic lookup.
 * @end */
uint __attribute__((noinline, noipa)) add_signed_offset_by_mode(uint param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = param_1 & 7;
  if (param_2 == 0) {
    iVar1 = (int)(signed char)((uint8_t *)&DAT_000fc83c)[uVar2];
  }
  else if (param_2 == 1) {
    if ((int)param_1 < 0x41) {
      iVar1 = (int)(signed char)((uint8_t *)&DAT_000fc844)[uVar2];
    }
    else {
      iVar1 = (int)(signed char)((uint8_t *)&DAT_000fc84c)[uVar2];
    }
  }
  else if (param_2 == 2) {
    if ((signed char)param_1 < '\x01') {
      iVar1 = (int)(signed char)((uint8_t *)&DAT_000fc844)[uVar2];
    }
    else {
      iVar1 = (int)(signed char)((uint8_t *)&DAT_000fc84c)[uVar2];
    }
  }
  else {
    iVar1 = (int)(signed char)((uint8_t *)&DAT_000fc84c)[uVar2];
  }
  return param_1 + iVar1 & 0xff;
}

/* @k10d add_byte_offset_by_mode @ 0x000f3578
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Adds a signed byte offset selected from three lookup tables based on param_2 and
 *   param_1 to param_1.
 * summary:
 *   The function masks param_1 with 7 to index into one of three 8-byte tables at
 *   0x000fc854, 0x000fc85c, or 0x000fc864. The table selection depends on param_2 (0, 1, 2,
 *   or other) and comparisons of param_1 against 0x41 or 1. The selected byte is sign-
 *   extended and added to param_1, with the result masked to 8 bits. No callees are
 *   invoked.
 * @end */
uint __attribute__((noinline, noipa)) add_byte_offset_by_mode(uint param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  
  uVar2 = param_1 & 7;
  if (param_2 == 0) {
    iVar1 = (int)(signed char)((uint8_t *)&DAT_000fc854)[uVar2];
  }
  else if (param_2 == 1) {
    if ((int)param_1 < 0x41) {
      iVar1 = (int)(signed char)((uint8_t *)&DAT_000fc85c)[uVar2];
    }
    else {
      iVar1 = (int)(signed char)((uint8_t *)&DAT_000fc864)[uVar2];
    }
  }
  else if (param_2 == 2) {
    if ((signed char)param_1 < '\x01') {
      iVar1 = (int)(signed char)((uint8_t *)&DAT_000fc85c)[uVar2];
    }
    else {
      iVar1 = (int)(signed char)((uint8_t *)&DAT_000fc864)[uVar2];
    }
  }
  else {
    iVar1 = (int)(signed char)((uint8_t *)&DAT_000fc864)[uVar2];
  }
  return param_1 + iVar1 & 0xff;
}

/* @k10d process_pending_event_flags_000f35d6 @ 0x000f35d6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks a multi-byte flag structure and executes corresponding handler functions or
 *   state updates for each set bit.
 * summary:
 *   The function branches on DAT_0003c4d6; if bit 0 is clear, it calls a fixed sequence of
 *   initialization functions. Otherwise, it iterates through bits in DAT_0003c412 through
 *   DAT_0003c41b, calling specific handlers (e.g., map_key_state_to_flag,
 *   copy_dat_0003c46c_to_0003c46b) or copying ae_values between adjacent globals for each set
 *   bit. It clears the flag bytes and sets bit 4 of DAT_0003c4d6 upon completion. Finally,
 *   it compares DAT_0003c447 and DAT_0003c448, resetting _DAT_0003c024 if they differ.
 * @end */
void __attribute__((noinline, noipa)) process_pending_event_flags(void)

{
  if ((BITS8(0x3c4d6).b0 == 0)) {
    ae_compute_state_flag_from_bits();
    check_timer_state_flags();
    copy_dat_values_by_mode();
    update_status_flags();
    map_key_state_to_flag();
    copy_dat_0003c46c_to_0003c46b();
    update_flag_bit_from_byte();
    update_flag_byte_bits();
    clear_flag_bits_if_condition_met();
  }
  else {
    if ((IO8(0x3c412) & 4) != 0) {
      IO8(0x3c483) = IO8(0x3c485);
      IO8(0x3c041) = 0;
    }
    if ((IO8(0x3c412) & 8) != 0) {
      map_key_state_to_flag();
    }
    if ((IO8(0x3c412) & 0x10) != 0) {
      IO8(0x3c48e) = IO8(0x3c48f);
      IO8(0x3c48d) = IO8(0x3c48f);
    }
    if ((IO8(0x3c412) & 0x20) != 0) {
      copy_dat_0003c46c_to_0003c46b();
    }
    if ((BITS8(0x3c415).b7 != 0)) {
      IO8(0x3c444) = IO8(0x3c3bc);
    }
    if ((IO8(0x3c417) & 1) != 0) {
      update_flag_byte_bits();
      IO8(0x3c041) = 0;
    }
    if ((IO8(0x3c417) & 2) != 0) {
      update_flag_bit_from_byte();
    }
    if ((((IO8(0x3c417) & 4) != 0) || ((IO8(0x3c417) & 8) != 0)) || ((IO8(0x3c417) & 0x10) != 0)) {
      update_status_flag_bits();
    }
    if ((IO8(0x3c417) & 0x20) != 0) {
      update_state_flags_and_counters();
    }
    if ((IO8(0x3c417) & 0x40) != 0) {
      IO8(0x3c041) = 0;
      IO8(0x3c453) = IO8(0x3c454);
      IO8(0x3c452) = IO8(0x3c454);
      ae_quantize_state_value();
      ae_map_index_to_level(IO8(0x3c454));
      IO8(0x3c44e) = IO8(0x3c450);
      ae_map_index_to_dat(IO8(0x3c450));
      IO8(0x3c452) = IO8(0x3c453);
    }
    if ((IO8(0x3c417) & 0x80) != 0) {
      IO8(0x3c041) = 0;
      IO8(0x3c457) = IO8(0x3c458);
      IO8(0x3c455) = IO8(0x3c458);
      update_state_flags();
      IO8(0x3c44c) = IO8(0x3c44a);
    }
    if ((IO8(0x3c418) & 1) != 0) {
      toggle_flag_bit_3();
    }
    if ((IO8(0x3c418) & 2) != 0) {
      IO8(0x3c45d) = IO8(0x3c460);
    }
    if ((IO8(0x3c418) & 4) != 0) {
      copy_word_to_two_bytes();
    }
    if ((IO8(0x3c418) & 8) != 0) {
      copy_byte_to_two_globals();
    }
    if ((IO8(0x3c418) & 0x10) != 0) {
      copy_byte_to_two_globals_1();
    }
    if ((IO8(0x3c418) & 0x20) != 0) {
      select_and_store_value();
    }
    if ((IO8(0x3c418) & 0x40) != 0) {
      select_and_store_result();
    }
    if ((BITS8(0x3c41a).b2 != 0)) {
      dispatch_on_flag_zero_b();
    }
    if ((BITS8(0x3c41a).b3 != 0)) {
      clear_flag_bits_if_condition_met_b();
    }
    if ((BITS8(0x3c41b).b6 != 0)) {
      IO8(0x3c468) = IO8(0x3c469);
      ae_compute_state_flag_from_bits();
    }
    IO8(0x3c412) = 0;
    IO8(0x3c413) = 0;
    IO8(0x3c414) = 0;
    IO8(0x3c415) = 0;
    IO8(0x3c416) = 0;
    IO8(0x3c417) = 0;
    IO8(0x3c418) = 0;
    IO8(0x3c419) = 0;
    IO8(0x3c41a) = 0;
    IO8(0x3c41b) = 0;
    IO8(0x3c41c) = 0;
    BITS8(0x3c4d6).b4 = 1;
    clear_flag_bits_if_condition_met();
  }
  if (IO8(0x3c447) != IO8(0x3c448)) {
    IO16(0x3c024) = 0;
  }
  return;
}

/* @k10d update_state_flags_000f37ec @ 0x000f37ec
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates a set of global state variables and flag bits based on the value of a mode
 *   selector.
 * summary:
 *   The function branches on the value of DAT_0003c455. If it is 5 or 3, it sets
 *   DAT_0003c44a to 2 or 1 respectively, and conditionally sets bit 5 of DAT_0003c4d0 while
 *   clearing several adjacent variables and bit 2 of DAT_0003c4d3. If the value is neither,
 *   it clears bit 5 of DAT_0003c4d0 and sets DAT_0003c44a to 0. No external functions are
 *   called.
 * @end */
void __attribute__((noinline, noipa)) update_state_flags(void)

{
  if (IO8(0x3c455) == '\x05') {
    IO8(0x3c44a) = 2;
    if (((BITS8(0x3c4de).b0 == 0)) && ((BITS8(0x3c4df).b3 == 0))) {
      BITS8(0x3c4d0).b5 = 1;
      IO8(0x3c45c) = 0;
      IO8(0x3c459) = 0;
      IO8(0x3c460) = 0;
      IO8(0x3c45d) = 0;
      BITS8(0x3c4d3).b3 = 0;
    }
    else {
      BITS8(0x3c4d0).b5 = 0;
    }
  }
  else if (IO8(0x3c455) == '\x03') {
    IO8(0x3c44a) = 1;
    if (((BITS8(0x3c4de).b0 == 0)) && ((BITS8(0x3c4df).b3 == 0))) {
      BITS8(0x3c4d0).b5 = 1;
      IO8(0x3c45c) = 0;
      IO8(0x3c459) = 0;
      IO8(0x3c460) = 0;
      IO8(0x3c45d) = 0;
      BITS8(0x3c4d3).b3 = 0;
    }
    else {
      BITS8(0x3c4d0).b5 = 0;
    }
  }
  else {
    BITS8(0x3c4d0).b5 = 0;
    IO8(0x3c44a) = 0;
  }
  return;
}

/* @k10d update_status_flags_000f3880 @ 0x000f3880
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates multiple DAT flag conditions to update a set of status bytes and clear
 *   specific bits in a control word.
 * summary:
 *   The function reads several single-byte and multi-byte DAT globals to determine a state.
 *   It conditionally clears bits 0x20 and 0x04 in DAT_0003c4d0 and resets associated
 *   counters like DAT_0003c455. It calls update_status_flag_bits_000f3996 in one branch
 *   before setting DAT_0003c455 to 3, 5, or 0 based on the value of DAT_0003c44a. The final
 *   value of DAT_0003c455 is copied to DAT_0003c457.
 * @end */
void __attribute__((noinline, noipa)) update_status_flags(void)

{
  if (((BITS8(0x3c4de).b0 == 0)) || (IO8(0x3c44c) == '\0')) {
    if (((BITS8(0x3c129).b0 == 0)) || (((BITS8(0x3c4df).b3 == 0) || (IO8(0x3c44c) == '\0')))) {
      if (((IO8(0x3c394) & 0xf) >> 2 == 2) && (IO8(0x3c44c) != '\0')) {
        IO8(0x3c44a) = '\0';
        BITS8(0x3c4d0).b5 = 0;
        IO8(0x3c455) = 0;
        IO8(0x3c041) = 0;
        BITS8(0x3c4d6).b2 = 0;
        IO8(0x3c447) = '\0';
      }
      else {
        IO8(0x3c44a) = IO8(0x3c44c);
        IO8(0x3c44e) = IO8(0x3c450);
        IO8(0x3c452) = IO8(0x3c453);
        update_status_flag_bits();
        BITS8(0x3c4d0).b5 = 0;
        if (IO8(0x3c44a) == '\0') {
          IO8(0x3c455) = 0;
        }
        else {
          IO8(0x3c4d0) = IO8(0x3c4d0) | 0x20;
          if (IO8(0x3c44a) == '\x02') {
            IO8(0x3c455) = 5;
          }
          else if (IO8(0x3c44a) == '\x01') {
            IO8(0x3c455) = 3;
          }
          else {
            IO8(0x3c455) = 0;
          }
          IO8(0x3c45c) = 0;
          IO8(0x3c459) = 0;
          IO8(0x3c460) = 0;
          IO8(0x3c45d) = 0;
          BITS8(0x3c4d3).b3 = 0;
        }
      }
    }
    else {
      IO8(0x3c44a) = '\0';
      BITS8(0x3c4d0).b5 = 0;
      IO8(0x3c455) = 0;
      IO8(0x3c041) = 0;
    }
  }
  else {
    IO8(0x3c44a) = '\0';
    BITS8(0x3c4d0).b5 = 0;
    IO8(0x3c455) = 0;
    IO8(0x3c041) = 0;
    if (IO8(0x3c447) == '\x01') {
      IO8(0x3c447) = '\0';
    }
  }
  IO8(0x3c457) = IO8(0x3c455);
  return;
}

/* @k10d update_status_flag_bits_000f3996 @ 0x000f3996
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Updates a status flag byte and a related state byte based on the value of a control
 *   variable.
 * summary:
 *   The function clears bit 2 of DAT_0003c4d6 and copies DAT_0003c449 to DAT_0003c447. It
 *   then conditionally sets bit 2 of DAT_0003c4d6 if DAT_0003c449 is 4 or 5, or clears
 *   DAT_0003c447 if DAT_0003c449 is 1 and a bit in DAT_0003c4de is set. Finally, it resets
 *   both variables if DAT_0003c390 is 2 and a specific bit pattern in DAT_0003c394 matches.
 *   No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) update_status_flag_bits(void)

{
  BITS8(0x3c4d6).b2 = 0;
  IO8(0x3c447) = IO8(0x3c449);
  if ((IO8(0x3c449) == '\x04') || (IO8(0x3c449) == '\x05')) {
    BITS8(0x3c4d6).b2 = 1;
  }
  else if ((IO8(0x3c449) == '\x01') && ((BITS8(0x3c4de).b0 != 0))) {
    IO8(0x3c447) = '\0';
  }
  if ((IO8(0x3c390) == '\x02') && ((IO8(0x3c394) & 0xf) >> 2 == 2)) {
    BITS8(0x3c4d6).b2 = 0;
    IO8(0x3c447) = '\0';
  }
  return;
}

/* @k10d check_timer_state_flags @ 0x000f39ea
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a 3-bit timer counter and state flags to conditionally reset a status byte.
 * summary:
 *   Checks if DAT_0003c447 is 4 or 5. If so, it verifies DAT_0003c030 bit 0 is set and
 *   DAT_0003ce00 bits 5-7 are clear. If the upper bits of DAT_0003c024 exceed 299, it
 *   clears DAT_0003c447, DAT_0003c449, and bit 2 of DAT_0003c4d6, then calls
 *   cc_set_bit_six_in_dat. Otherwise, it clears DAT_0003c024.
 * @end */
void __attribute__((noinline, noipa)) check_timer_state_flags(void)

{
  if ((IO8(0x3c447) == '\x04') || (IO8(0x3c447) == '\x05')) {
    if (((BITS8(0x3c030).b0 == 0)) || ((IO8(0x3ce00) & 0xe0) != 0)) {
      IO16(0x3c024) = 0;
    }
    else if (299 < (uint)((int)(uint)IO16(0x3c024) >> 3)) {
      IO8(0x3c447) = '\0';
      IO8(0x3c449) = 0;
      BITS8(0x3c4d6).b2 = 0;
      IO16(0x3c024) = 0;
      cc_set_bit_six_in_dat();
    }
  }
  return;
}

/* @k10d map_key_state_to_flag @ 0x000f3a42
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Translates a raw key input code into a normalized state value based on the current
 *   mode.
 * summary:
 *   The function reads a mode indicator from DAT_0003c440 and a raw input code from
 *   DAT_0003c46e. It applies a series of conditional branches to determine a normalized
 *   value, which is stored in DAT_0003c46d. Finally, it updates a flag byte at
 *   DAT_0003c4d6, setting bit 6 if the normalized value is 2 or 3, and clearing bit 6
 *   otherwise.
 * @end */
void __attribute__((noinline, noipa)) map_key_state_to_flag(void)

{
  if (IO8(0x3c440) == 1) {
    if (((((IO8(0x3c46e) == '\x02') || (IO8(0x3c46e) == '\0')) || (IO8(0x3c46e) == '\b')) ||
        ((IO8(0x3c46e) == '\n' || (IO8(0x3c46e) == '\x05')))) || (IO8(0x3c46e) == '\x06')) {
      IO8(0x3c46d) = '\x02';
    }
    else {
      IO8(0x3c46d) = '\x03';
    }
  }
  else if ((((IO8(0x3c440) == 0) || (IO8(0x3c440) == 4)) || (IO8(0x3c440) == 6)) ||
          (IO8(0x3c440) == 2)) {
    if ((IO8(0x3c46e) == '\x02') || (IO8(0x3c46e) == '\0')) {
      IO8(0x3c46d) = '\0';
    }
    else if ((IO8(0x3c46e) == '\x03') || (IO8(0x3c46e) == '\x01')) {
      IO8(0x3c46d) = '\x01';
    }
    else if ((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) {
      if (IO8(0x3c447) == '\x05') {
        IO8(0x3c46d) = '\0';
      }
      else {
        IO8(0x3c46d) = IO8(0x3c46e);
      }
    }
    else {
      IO8(0x3c46d) = IO8(0x3c46e);
    }
  }
  else if ((IO8(0x3c440) < 9) || (0x10 < IO8(0x3c440))) {
    if (IO8(0x3c440) == 0x11) {
      if ((((IO8(0x3c46e) == '\x02') || (IO8(0x3c46e) == '\0')) || (IO8(0x3c46e) == '\b')) ||
         (IO8(0x3c46e) == '\n')) {
        IO8(0x3c46d) = '\0';
      }
      else if (((IO8(0x3c46e) == '\x03') || (IO8(0x3c46e) == '\x01')) || (IO8(0x3c46e) == '\t')) {
        IO8(0x3c46d) = '\x01';
      }
      else if ((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) {
        if (IO8(0x3c447) == '\x05') {
          IO8(0x3c46d) = '\0';
        }
        else {
          IO8(0x3c46d) = IO8(0x3c46e);
        }
      }
      else {
        IO8(0x3c46d) = IO8(0x3c46e);
      }
    }
    else if ((BITS8(0x3c4df).b3 == 0)) {
      if (((IO8(0x3c46e) == '\x02') || (IO8(0x3c46e) == '\0')) || (IO8(0x3c46e) == '\b')) {
        IO8(0x3c46d) = '\0';
      }
      else if (((IO8(0x3c46e) == '\x03') || (IO8(0x3c46e) == '\x01')) || (IO8(0x3c46e) == '\t')) {
        IO8(0x3c46d) = '\x01';
      }
      else if ((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) {
        if (IO8(0x3c447) == '\x05') {
          IO8(0x3c46d) = '\0';
        }
        else {
          IO8(0x3c46d) = IO8(0x3c46e);
        }
      }
      else {
        IO8(0x3c46d) = IO8(0x3c46e);
      }
    }
    else if (((IO8(0x3c46e) == '\x02') || (IO8(0x3c46e) == '\0')) ||
            ((IO8(0x3c46e) == '\b' || (IO8(0x3c46e) == '\n')))) {
      IO8(0x3c46d) = '\0';
    }
    else if ((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) {
      if (IO8(0x3c447) == '\x05') {
        IO8(0x3c46d) = '\0';
      }
      else {
        IO8(0x3c46d) = IO8(0x3c46e);
      }
    }
    else {
      IO8(0x3c46d) = '\x01';
    }
  }
  else if (((IO8(0x3c46e) == '\x02') || (IO8(0x3c46e) == '\0')) || (IO8(0x3c46e) == '\n')) {
    IO8(0x3c46d) = '\0';
  }
  else if ((IO8(0x3c46e) == '\x03') || (IO8(0x3c46e) == '\x01')) {
    IO8(0x3c46d) = '\x01';
  }
  else if ((IO8(0x3c46e) == '\x05') || (IO8(0x3c46e) == '\x06')) {
    if (IO8(0x3c447) == '\x05') {
      IO8(0x3c46d) = '\0';
    }
    else {
      IO8(0x3c46d) = IO8(0x3c46e);
    }
  }
  else {
    IO8(0x3c46d) = IO8(0x3c46e);
  }
  IO8(0x3c4d6) = IO8(0x3c4d6) & 0xbf;
  if ((IO8(0x3c46d) == '\x02') || (IO8(0x3c46d) == '\x03')) {
    IO8(0x3c4d6) = IO8(0x3c4d6) | 0x40;
  }
  else if (((IO8(0x3c46d) == '\x05') || (IO8(0x3c46d) == '\x06')) && ((BITS8(0x3c129).b0 != 0))) {
    IO8(0x3c46d) = '\0';
  }
  return;
}

/* @k10d copy_dat_values_by_mode @ 0x000f3c3c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Copies ae_values from DAT_0003c48b/e and conditionally sets DAT_0003c483 based on
 *   DAT_0003c440.
 * summary:
 *   The function unconditionally copies DAT_0003c48b to DAT_0003c48a and DAT_0003c48e to
 *   DAT_0003c48d. It then branches on the value of DAT_0003c440: if 6, it sets DAT_0003c487
 *   and DAT_0003c483 to DAT_0003c488; if 7, it sets DAT_0003c483 to DAT_0003c3ad;
 *   otherwise, it sets DAT_0003c483 to DAT_0003c485. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) copy_dat_values_by_mode(void)

{
  IO8(0x3c48a) = IO8(0x3c48b);
  IO8(0x3c48d) = IO8(0x3c48e);
  if (IO8(0x3c440) == '\x06') {
    IO8(0x3c487) = IO8(0x3c488);
    IO8(0x3c483) = IO8(0x3c488);
  }
  else if (IO8(0x3c440) == '\a') {
    IO8(0x3c483) = IO8(0x3c3ad);
  }
  else {
    IO8(0x3c483) = IO8(0x3c485);
  }
  return;
}

/* @k10d update_flag_byte_bits @ 0x000f3c90
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears bit 4 of DAT_0003c4d3 and sets it if DAT_0003c3c5 is non-zero.
 * summary:
 *   The function performs a bitwise AND with 0xef on DAT_0003c4d3 to clear bit 4 (0x10). It
 *   then checks if DAT_0003c3c5 is non-zero; if so, it sets bit 4 of DAT_0003c4d3. No other
 *   side effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) update_flag_byte_bits(void)

{
  BITS8(0x3c4d3).b4 = 0;
  if (IO8(0x3c3c5) != '\0') {
    BITS8(0x3c4d3).b4 = 1;
  }
  return;
}

/* @k10d copy_dat_0003c46c_to_0003c46b @ 0x000f3ca4
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies the value of global DAT_0003c46c into global DAT_0003c46b.
 * summary:
 *   The function performs a single assignment from DAT_0003c46c to DAT_0003c46b and
 *   returns. No other operations, memory accesses, or function calls are present. The roles
 *   of these two globals are not determinable from the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) copy_dat_0003c46c_to_0003c46b(void)

{
  IO8(0x3c46b) = IO8(0x3c46c);
  return;
}

/* @k10d update_flag_bit_from_byte @ 0x000f3cb2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears bit 7 of DAT_0003c4d3 and sets it if DAT_0003c3c6 is non-zero.
 * summary:
 *   The function performs a bitwise operation on the global variable DAT_0003c4d3. It first
 *   masks out the most significant bit (bit 7) using 0x7f. It then checks if the global
 *   variable DAT_0003c3c6 is non-zero; if so, it sets bit 7 of DAT_0003c4d3 by ORing with
 *   0x80. No other side effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) update_flag_bit_from_byte(void)

{
  BITS8(0x3c4d3).b7 = 0;
  if (IO8(0x3c3c6) != '\0') {
    BITS8(0x3c4d3).b7 = 1;
  }
  return;
}

/* @k10d update_state_flags_and_counters_000f3cc6 @ 0x000f3cc6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Clears a flag, conditionally calls a helper, and sets two derived byte ae_values based on
 *   a state variable.
 * summary:
 *   The function first clears DAT_0003c041. If DAT_0003c44d is 1, it calls
 *   update_state_flags_000f37ec; otherwise, it clears bit 5 of DAT_0003c4d0 and sets
 *   DAT_0003c44a to 0. It then copies DAT_0003c44a to DAT_0003c44c and sets DAT_0003c455 to
 *   5, 3, or 0 depending on whether DAT_0003c44a is 2, 1, or neither, finally copying that
 *   value to DAT_0003c457. The specific roles of these DAT globals are not determinable
 *   from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) update_state_flags_and_counters(void)

{
  IO8(0x3c041) = 0;
  if (IO8(0x3c44d) == '\x01') {
    update_state_flags();
  }
  else {
    BITS8(0x3c4d0).b5 = 0;
    IO8(0x3c44a) = '\0';
  }
  IO8(0x3c44c) = IO8(0x3c44a);
  if (IO8(0x3c44a) == '\x02') {
    IO8(0x3c455) = 5;
  }
  else if (IO8(0x3c44a) == '\x01') {
    IO8(0x3c455) = 3;
  }
  else {
    IO8(0x3c455) = 0;
  }
  IO8(0x3c457) = IO8(0x3c455);
  return;
}

/* @k10d toggle_flag_bit_3 @ 0x000f3d24
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Sets or clears bit 3 of DAT_0003c4d3 based on the value of DAT_0003c45c, with side
 *   effects on related globals.
 * summary:
 *   If DAT_0003c45c is 1, it sets bit 3 of DAT_0003c4d3, clears bit 3 of DAT_0003c4d0, and
 *   zeroes several other globals (DAT_0003c4a4, DAT_0003c44a, DAT_0003c44c, DAT_0003c44d,
 *   DAT_0003c041). Otherwise, it clears bit 3 of DAT_0003c4d3 and copies DAT_0003c3bb into
 *   DAT_0003c4a4. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) toggle_flag_bit_3(void)

{
  if (IO8(0x3c45c) == '\x01') {
    BITS8(0x3c4d3).b3 = 1;
    IO8(0x3c4a4) = 0;
    BITS8(0x3c4d0).b5 = 0;
    IO8(0x3c44a) = 0;
    IO8(0x3c44c) = 0;
    IO8(0x3c44d) = 0;
    IO8(0x3c041) = 0;
  }
  else {
    BITS8(0x3c4d3).b3 = 0;
    IO8(0x3c4a4) = IO8(0x3c3bb);
  }
  return;
}

/* @k10d copy_word_to_two_bytes @ 0x000f3d70
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Copies the value of a 16-bit global into two adjacent 8-bit globals.
 * summary:
 *   The function reads the 16-bit value at DAT_0003c476 and writes it to both DAT_0003c475
 *   and DAT_0003c474. It has no callees and performs no other side effects. The specific
 *   role of these globals is unknown.
 * @end */
void __attribute__((noinline, noipa)) copy_word_to_two_bytes(void)

{
  IO8(0x3c475) = IO8(0x3c476);
  IO8(0x3c474) = IO8(0x3c476);
  return;
}
