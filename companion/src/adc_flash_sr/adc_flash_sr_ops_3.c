/* adc_flash_sr_ops_3.c - Companion ADC/Flash/SR Part 3 (0xdac6a..0xdb338)
 * Consolidated from 25 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (afs_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d FUN_000dac6a @ 0x000dac6a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_init_state_and_write_nibbles_5(void)

{
  undefined4 uStack_10;
  uStack_10 = companion_read_ps();
  __DI();
  afs_initialize_system_state();
  IO8(0x3c185) = IO8(0x3c185) & 0xf | 0x10;
  IO8(0x3c216) = IO8(0x3c185);
  afs_write_two_nibble_values();
  IO8(0x3c216) = IO8(0x3c186);
  afs_write_two_nibble_values();
  afs_set_flag_bits_and_clear_counters();
  companion_write_ps(uStack_10);
  return;
}


/* @k10d initialize_system_state_000daca2 @ 0x000daca2
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Resets a global counter, clears and sets specific bits in a RAM flag byte, and calls
 *   several initialization routines.
 * summary:
 *   The function sets DAT_00000420 to 0 and calls call_e31d6_with_masked_dat. It
 *   manipulates the byte at bRam00000000 by clearing bit 6 (0x40) and later setting it,
 *   then clearing it again and setting bit 3 (0x08). It calls toggle_ram0_bit1_with_calls
 *   five times, write_masked_field_and_call_two_routines twice with specific arguments,
 *   update_ram_byte_bits once, and finally write_initial_state_to_dat_block. The sequence
 *   suggests a multi-step initialization or state reset process involving flag management
 *   and peripheral configuration.
 * @end */
void __attribute__((noinline, noipa)) afs_initialize_system_state(void)

{
  byte bVar1;
  
  IO8(0x420) = 0;
  afs_call_e31d6_with_masked_dat();
  BITS8(0x0).b6 = 0;
  afs_toggle_ram0_bit1_with_calls();
  afs_toggle_ram0_bit1_with_calls();
  afs_toggle_ram0_bit1_with_calls();
  afs_toggle_ram0_bit1_with_calls();
  afs_toggle_ram0_bit1_with_calls();
  BITS8(0x0).b6 = 1;
  write_masked_field_and_call_two_routines(0x1c,IO8(0x3c00d) & 0x7f | 0x80);
  write_masked_field_and_call_two_routines(0xf,0x18);
  update_ram_byte_bits(0x1f);
  BITS8(0x0).b6 = 0;
  afs_write_initial_state_to_dat_block();
  BITS8(0x0).b3 = 1;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xbf;
  return;
}


/* @k10d set_low_seven_bits_of_0x400 @ 0x000dad08
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets the lower seven bits of the global variable at 0x400.
 * summary:
 *   The function performs a bitwise OR operation on the global variable DAT_00000400 with
 *   the constant 0x7f. This action sets bits 0 through 6 of the variable while leaving
 *   higher bits unchanged. No other memory locations are accessed and no functions are
 *   called.
 * @end */
void __attribute__((noinline, noipa)) afs_set_low_seven_bits_of_0x400(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 0x7f;
  return;
}


/* @k10d write_initial_state_to_dat_block @ 0x000dad1a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a fixed set of constant and bit-manipulated values to a cluster of DAT_0000xxxx
 *   globals.
 * summary:
 *   The function performs a series of direct stores to low-address DAT globals. It sets
 *   specific constants (0x7f, 2, 0xb2, 0x13, 0, 6) and performs bitwise operations
 *   (clearing bit 0 of DAT_00000400, setting bit 0 of DAT_0000000a and DAT_0000040a). No
 *   memory-mapped I/O addresses from the brief are touched, and no callees are invoked. The
 *   role of these specific DAT globals is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) afs_write_initial_state_to_dat_block(void)

{
  byte bVar1;
  
  IO8(0x67) = 0;
  IO16(0x64) = 0x7f;
  BITS8(0x67).b1 = 1;
  BITS8(0x400).b0 = 0;
  BITS8(0xa).b0 = 1;
  bVar1 = IO8(0x40a);
  IO8(0x40a) = bVar1 | 1;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x13;
  IO8(0x60) = 0;
  IO8(0x420) = 6;
  return;
}


/* @k10d write_two_nibble_values @ 0x000dad5a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Writes the low and high nibbles of DAT_0003c216 to DAT_0003c217, calling
 *   wait_for_two_flags_and_clear_bit after each write.
 * summary:
 *   The function copies the full byte value of DAT_0003c216 into DAT_0003c217 and calls
 *   wait_for_two_flags_and_clear_bit. It then shifts DAT_0003c216 right by 4 bits,
 *   truncates to a byte, stores the result in DAT_0003c217, and calls
 *   wait_for_two_flags_and_clear_bit again. The role of wait_for_two_flags_and_clear_bit
 *   and the DAT globals is unknown from the provided context.
 * @end */
void __attribute__((noinline, noipa)) afs_write_two_nibble_values(void)

{
  IO8(0x3c217) = IO8(0x3c216);
  afs_wait_for_two_flags_and_clear_bit();
  IO8(0x3c217) = (byte)((int)(uint)IO8(0x3c216) >> 4);
  afs_wait_for_two_flags_and_clear_bit();
  return;
}


/* @k10d shift_and_call_two_routines @ 0x000dad7a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies a byte to DAT_0003c217, calls wait_for_two_flags_and_clear_bit, then stores the
 *   upper nibble of DAT_0003c216 and calls toggle_bit_18_in_dat_00000061.
 * summary:
 *   The function performs two simple assignments to DAT_0003c217 based on DAT_0003c216,
 *   interleaved with calls to two unknown routines. First it copies DAT_0003c216 to
 *   DAT_0003c217 and calls wait_for_two_flags_and_clear_bit. Then it stores the upper 4
 *   bits of DAT_0003c216 into DAT_0003c217 and calls toggle_bit_18_in_dat_00000061. No
 *   MMIO, kernel, or camera-specific operations are visible in the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) afs_shift_and_call_two_routines(void)

{
  IO8(0x3c217) = IO8(0x3c216);
  afs_wait_for_two_flags_and_clear_bit();
  IO8(0x3c217) = (byte)((int)(uint)IO8(0x3c216) >> 4);
  afs_toggle_bit_18_in_dat_00000061();
  return;
}


/* @k10d rotate_low_nibble_of_dat_0003c217_000dad9a @ 0x000dad9a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Rotates the low nibble of DAT_0003c217 into the high nibble, shifting the value left by
 *   4 bits.
 * summary:
 *   The function calls wait_for_two_flags_and_clear_bit, captures the low 4 bits of
 *   DAT_0003c217, calls wait_for_two_flags_and_clear_bit again, and then updates
 *   DAT_0003c217 by shifting it left 4 bits and ORing in the saved low nibble. This
 *   performs a 4-bit left rotation on the byte stored at DAT_0003c217. The role of
 *   wait_for_two_flags_and_clear_bit and the specific purpose of DAT_0003c217 are not
 *   determinable from the provided information.
 * @end */
void __attribute__((noinline, noipa)) afs_rotate_low_nibble_of_dat_0003c217(void)

{
  byte bVar1;
  
  afs_wait_for_two_flags_and_clear_bit();
  bVar1 = IO8(0x3c217) & 0xf;
  afs_wait_for_two_flags_and_clear_bit();
  IO8(0x3c217) = IO8(0x3c217) << 4 | bVar1;
  return;
}


/* @k10d rotate_low_nibble_of_dat_0003c217_000dadbc @ 0x000dadbc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Rotates the low nibble of DAT_0003c217 into the high nibble after calling two helper
 *   functions.
 * summary:
 *   Calls wait_for_two_flags_and_clear_bit, then captures the low 4 bits of DAT_0003c217.
 *   It calls toggle_bit_18_in_dat_00000061, then left-shifts DAT_0003c217 by 4 and ORs in
 *   the saved low nibble, effectively rotating the byte's nibbles. No other side effects
 *   are visible in the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) afs_rotate_low_nibble_of_dat_0003c217_1(void)

{
  byte bVar1;
  
  afs_wait_for_two_flags_and_clear_bit();
  bVar1 = IO8(0x3c217) & 0xf;
  afs_toggle_bit_18_in_dat_00000061();
  IO8(0x3c217) = IO8(0x3c217) << 4 | bVar1;
  return;
}


/* @k10d wait_for_two_flags_and_clear_bit @ 0x000dadde
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Waits for bits 3 and 4 of a status word to be set, then clears bit 18 of a control
 *   word.
 * summary:
 *   Calls write_initial_state_to_dat_block, then busy-waits until DAT_00000060 has bit 3
 *   (0x8) set, and again until bit 4 (0x10) is set. It then clears bit 18 (mask 0xfffcffff)
 *   of DAT_00000061, saves the old value to DAT_0003c217, and calls busy_wait_on_mode_flag
 *   with argument 0x50. The role of DAT_00000060/61 is not determinable from the pseudocode
 *   alone.
 * @end */
void __attribute__((noinline, noipa)) afs_wait_for_two_flags_and_clear_bit(void)

{
  byte bVar1;
  
  afs_write_initial_state_to_dat_block();
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  BITS8(0x62).b0 = 1;
  BITS8(0x62).b1 = 1;
  IO8(0x61) = IO8(0x3c217);
  bVar1 = IO8(0x60);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x3c217) = IO8(0x61);
  BITS8(0x62).b0 = 0;
  bVar1 = IO8(0x62);
  IO8(0x62) = bVar1 & 0xfd;
  cc_busy_wait_on_mode_flag(0x50);
  return;
}


/* @k10d toggle_bit_18_in_dat_00000061 @ 0x000dae44
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Waits for two bits in DAT_00000060, then clears bit 18 of DAT_00000061.
 * summary:
 *   Calls write_initial_state_to_dat_block, then busy-waits until bit 3 (value 8) and bit 4
 *   (value 0x10) of DAT_00000060 are set. It then clears bit 18 of DAT_00000061 by ANDing
 *   with 0xfffcffff. The function also performs a byte swap between DAT_0003c217 and
 *   DAT_0003c215, though the final state of DAT_0003c217 is overwritten by the value of
 *   DAT_00000061.
 * @end */
void __attribute__((noinline, noipa)) afs_toggle_bit_18_in_dat_00000061(void)

{
  byte bVar1;
  
  afs_write_initial_state_to_dat_block();
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  BITS8(0x62).b0 = 1;
  BITS8(0x62).b1 = 1;
  IO8(0x61) = IO8(0x3c217);
  bVar1 = IO8(0x60);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x3c217) = IO8(0x61);
  BITS8(0x62).b0 = 0;
  bVar1 = IO8(0x62);
  IO8(0x62) = bVar1 & 0xfd;
  return;
}


/* @k10d set_flag_bits_and_clear_counters @ 0x000daea2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bit 0x67 in two flag words and zeroes two adjacent data words.
 * summary:
 *   The function performs four simple memory operations: it ORs 0x67 into bRam00000000 and
 *   DAT_00000400, then writes 0 to DAT_00000062 and DAT_00000420. No callees are invoked.
 *   The specific meaning of these globals is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) afs_set_flag_bits_and_clear_counters(void)

{
  byte bVar1;
  
  BITS8(0x0).b0 = 1;
  BITS8(0x0).b1 = 1;
  BITS8(0x0).b2 = 1;
  BITS8(0x0).b5 = 1;
  BITS8(0x0).b6 = 1;
  BITS8(0x400).b0 = 1;
  BITS8(0x400).b1 = 1;
  BITS8(0x400).b2 = 1;
  BITS8(0x400).b5 = 1;
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 0x40;
  IO8(0x62) = 0;
  IO8(0x420) = 0;
  return;
}


/* @k10d toggle_ram0_bit1_with_calls @ 0x000daeee
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 0 of bRam00000000, calls cc_busy_wait_on_mode_flag(0x13), sets bit 1, then
 *   calls cc_busy_wait_on_mode_flag(0x1a).
 * summary:
 *   The function manipulates the global byte bRam00000000 by clearing its least significant
 *   bit (mask 0xfd) and later setting bit 1 (OR 2). Between these operations it invokes
 *   busy_wait_on_mode_flag with arguments 0x13 and 0x1a respectively. The role of
 *   bRam00000000 and busy_wait_on_mode_flag is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) afs_toggle_ram0_bit1_with_calls(void)

{
  byte bVar1;
  
  BITS8(0x0).b1 = 0;
  cc_busy_wait_on_mode_flag(0x13);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 2;
  cc_busy_wait_on_mode_flag(0x1a);
  return;
}


/* @k10d call_e31d6_with_masked_dat @ 0x000daf10
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls write_masked_field_and_call_two_routines with argument 0xb and a value derived
 *   from DAT_0003c00c.
 * summary:
 *   The function computes a value by masking DAT_0003c00c with 0xfc and ORing with 3, then
 *   passes it as the second argument to write_masked_field_and_call_two_routines along with
 *   the constant 0xb. No other operations or side effects are visible in the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) afs_call_e31d6_with_masked_dat(void)

{
  write_masked_field_and_call_two_routines(0xb,IO8(0x3c00c) & 0xfc | 3);
  return;
}


/* @k10d wait_for_flag_and_set_bits @ 0x000daf30
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Writes configuration values to DAT_00000050-0x56, polls DAT_000000cf for bit 2, then
 *   sets bit 0 in two registers.
 * summary:
 *   Calls write_byte_to_ram_and_call_two_routines with a computed value derived from
 *   DAT_0003c00d. Sets DAT_00000050=0xff, DAT_00000056=0x82, DAT_000000c8=0x62,
 *   DAT_000000ce=2. Busy-waits until bit 2 of DAT_000000cf is set. Then sets bit 0 of
 *   DAT_00000057 and DAT_000000cf. Finally computes a 16-bit complement of half of
 *   DAT_00000052 into DAT_0003c57a. The role of these DAT globals is not determinable from
 *   the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) afs_wait_for_flag_and_set_bits(void)

{
  ushort uVar1;
  byte bVar2;
  
  write_byte_to_ram_and_call_two_routines(0xc,IO8(0x3c00d) & 0x7c | 0x81);
  IO16(0x50) = 0xffff;
  IO16(0x56) = 0xc82;
  IO16(0xc8) = 0x262;
  IO16(0xce) = 0x1802;
  BITS8(0xcf).b0 = 1;
  BITS8(0x57).b0 = 1;
  bVar2 = IO8(0xcf);
  while ((bVar2 & 4) == 0) {
    bVar2 = IO8(0xcf);
  }
  BITS8(0x57).b1 = 0;
  bVar2 = IO8(0xcf);
  IO8(0xcf) = bVar2 & 0xfd;
  uVar1 = IO16(0x52);
  IO16(0x3c57a) = (short)(0xffff - uVar1 >> 1);
  return;
}


/* @k10d dispatch_on_byte_value @ 0x000dafae
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks a byte global and calls a helper with an index 0-2 based on its value.
 * summary:
 *   Reads DAT_0003c493 and compares it to 0x08, 0x09, or 0x0a. If it matches, calls
 *   process_two_buffer_sequence with the corresponding index (0, 1, or 2) and DAT_0003c49e
 *   as the second argument. No other actions are taken.
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_on_byte_value(void)

{
  if (IO8(0x3c493) == '\b') {
    afs_process_two_buffer_sequence(0,IO8(0x3c49e));
  }
  else if (IO8(0x3c493) == '\t') {
    afs_process_two_buffer_sequence(1,IO8(0x3c49e));
  }
  else if (IO8(0x3c493) == '\n') {
    afs_process_two_buffer_sequence(2,IO8(0x3c49e));
  }
  return;
}


/* @k10d FUN_000dafe6 @ 0x000dafe6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_check_flag_and_build_status_word(void)

{
  if (((BITS8(0x3c198).b0 != 0)) && ((BITS8(0x3c4de).b4 != 0))) {
    afs_build_status_word_and_dispatch();
  }
  return;
}


/* @k10d call_if_flag_0x12_set @ 0x000daffe
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls set_flag_and_call_helper_000db7a8 only when the byte at DAT_0003c493 equals 0x12.
 * summary:
 *   Checks the global byte DAT_0003c493 against the constant 0x12. If the value matches, it
 *   invokes the single callee set_flag_and_call_helper_000db7a8 and returns. The role of
 *   DAT_0003c493 and set_flag_and_call_helper_000db7a8 is not determinable from the
 *   provided pseudocode and callees.
 * @end */
void __attribute__((noinline, noipa)) afs_call_if_flag_0x12_set(void)

{
  if (IO8(0x3c493) == '\x12') {
    afs_set_flag_and_call_helper();
  }
  return;
}


/* @k10d process_two_buffer_sequence @ 0x000db016
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Initializes two 256-byte buffers and processes them via helper functions based on a
 *   parameter threshold.
 * summary:
 *   The function calls set_flag_and_call_helper_000db7a8 and FUN_000db218, then invokes
 *   busy_wait_on_mode_flag with an index derived from param_1 and param_2. It sets flags in
 *   bRam00000000 and DAT_00000050/56. If param_1 < 3, it waits on DAT_00000052, processes
 *   auStack_218 and auStack_118 via write_32_shorts_via_mmio, and calls
 *   compute_16_sample_histograms; otherwise, it clears a bit in DAT_00000057 and calls
 *   FUN_000d5642. Finally, it clears bit 1 of DAT_00000057.
 * @end */
void __attribute__((noinline, noipa)) afs_process_two_buffer_sequence(int param_1,int param_2)

{
  byte bVar1;
  ushort uVar2;
  undefined4 uVar5;
  /* stock frame offsets 0x218..0x18: these locals are one region in stock (a callee fills past the first one), laid out as there (frame_struct.py) */
  struct {
    undefined1 auStack_218[256];
    undefined1 auStack_118[256];
  } frame_;
  afs_set_flag_and_call_helper();
  uVar5 = companion_read_ps();
  __DI();
  afs_set_ram_flags_and_update_bits();
  cc_busy_wait_on_mode_flag(*(const ushort *)(0xfc1ac + param_2 * 2 + param_1 * 8));
  BITS8(0x0).b6 = 0;
  BITS8(0x0).b2 = 1;
  IO16(0x50) = 0xffff;
  IO16(0x56) = 0x803;
  cc_call_d5678_with_0x14();
  BITS8(0x0).b2 = 0;
  BITS8(0x0).b6 = 1;
  if (param_1 < 3) {
    uVar2 = IO16(0x52);
    while (0xff69 < uVar2) {
      uVar2 = IO16(0x52);
    }
    cc_write_32_shorts_via_mmio((int)frame_.auStack_218);
    uVar2 = IO16(0x52);
    while (0xfcad < uVar2) {
      uVar2 = IO16(0x52);
    }
    cc_write_32_shorts_via_mmio((int)frame_.auStack_118);
    afs_compute_16_sample_histograms((int)frame_.auStack_218,(int)frame_.auStack_118,1);
    cc_poll_and_average_status_bytes();
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 & 0xfd;
  }
  else {
    BITS8(0x57).b1 = 0;
    cc_wait_for_mode_flag_and_toggle(5);
    BITS8(0x0).b6 = 0;
    BITS8(0x0).b2 = 1;
    cc_call_d5678_with_0x14();
    BITS8(0x0).b2 = 0;
    BITS8(0x0).b6 = 1;
    bVar1 = IO8(0x57);
    IO8(0x57) = bVar1 & 0xfd;
  }
  companion_write_ps(uVar5);
  return;
}


/* @k10d build_status_word_and_dispatch @ 0x000db11a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Constructs a status word from global flags and calls a sequence of handler functions.
 * summary:
 *   The function reads DAT_0003c493 to determine if it is 8 or 10, setting bits in a local
 *   status word. It also checks DAT_0003c396 and DAT_0003f3e1 to set additional bits and
 *   potentially call set_two_byte_state_flags and
 *   update_status_flags_and_counters_000de274. It stores the constructed status word to the
 *   stack and calls FUN_000db218, busy_wait_on_mode_flag, and set_ram_flag_bits, with
 *   conditional second calls to busy_wait_on_mode_flag and set_ram_flag_bits if the initial
 *   condition was met.
 * @end */
void __attribute__((noinline, noipa)) afs_build_status_word_and_dispatch(void)

{
  undefined4 uVar1;
  undefined4 uVar2;
  undefined4 uVar5;
  
  uVar2 = 0;
  uVar1 = clamp_and_scale_value_000c4a26(1);
  if ((IO8(0x3c493) == '\b') || (IO8(0x3c493) == '\n')) {
    uVar2 = clamp_and_scale_value_000c4a26(2);
  }
  if (((BITS8(0x3c396).b4 == 0)) && ((BITS8(0x3f3e1).b6 == 0))) {
    IO8(0xdb) = 0x11;
    IO16(0x3c262) = IO16(0xd8);
    set_two_byte_state_flags();
    afs_update_status_flags_and_counters(IO16(0x3c262));
  }
  uVar5 = companion_read_ps();
  __DI();
  afs_set_ram_flags_and_update_bits();
  cc_busy_wait_on_mode_flag(uVar1);
  afs_set_ram_flag_bits();
  if ((IO8(0x3c493) == '\b') || (IO8(0x3c493) == '\n')) {
    cc_busy_wait_on_mode_flag(uVar2);
    afs_set_ram_flag_bits();
  }
  companion_write_ps(uVar5);
  return;
}


/* @k10d check_state_and_call_subroutine @ 0x000db1d2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Checks two global flags and conditionally calls FUN_000db218.
 * summary:
 *   The function first checks if bit 0 of DAT_0003c036 is clear. If so, it examines
 *   DAT_0003c493 and DAT_0003c492. If DAT_0003c493 is 0x08, or if it is 0x09 and
 *   DAT_0003c492 is one of {0x00, 0x01, 0x02, 0x03, 0x06}, it calls FUN_000db218. No other
 *   side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) afs_check_state_and_call_subroutine(void)

{
  if ((BITS8(0x3c036).b0 == 0)) {
    if (IO8(0x3c493) == '\b' ||
        ((IO8(0x3c493) == '\t') &&
         ((((IO8(0x3c492) == '\0' || (IO8(0x3c492) == '\x01')) || (IO8(0x3c492) == '\x02')) ||
          ((IO8(0x3c492) == '\x03' || (IO8(0x3c492) == '\x06'))))))) {
      afs_set_ram_flags_and_update_bits();
    }
  }
  return;
}


/* @k10d FUN_000db218 @ 0x000db218
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_set_ram_flags_and_update_bits(void)

{
  byte bVar1;
  
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 | 0xf;
  IO8(0x62) = 0;
  update_ram_byte_bits(0xb);
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0xf0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x10;
  afs_set_ram_flag_bits();
  return;
}


/* @k10d set_ram_flag_bits @ 0x000db25c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bits 2 and 6 of the bRam00000000 byte around a call to call_d5678_with_0x14.
 * summary:
 *   The function modifies the global byte bRam00000000 by clearing and setting specific
 *   bits: first it sets bit 2 (value 4) while preserving other bits, then calls the
 *   unverified function call_d5678_with_0x14, and finally sets bit 6 (value 0x40) while
 *   preserving other bits. The role of bRam00000000 and call_d5678_with_0x14 is not
 *   determinable from the provided information.
 * @end */
void __attribute__((noinline, noipa)) afs_set_ram_flag_bits(void)

{
  byte bVar1;
  
  BITS8(0x0).b6 = 0;
  BITS8(0x0).b2 = 1;
  cc_call_d5678_with_0x14();
  BITS8(0x0).b2 = 0;
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 | 0x40;
  return;
}


/* @k10d FUN_000db280 @ 0x000db280
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_configure_regs_and_transform_blocks(void)

{
  byte bVar1;
  
  afs_configure_seven_control_registers();
  cc_busy_wait_on_mode_flag(500);
  afs_load_and_copy_16_word_table();
  bVar1 = IO8(0x6);
  IO8(0x6) = bVar1 | 0x40;
  ae_quantize_four_sample_deltas((int)&DAT_0003c640,0x3c660,0x3c670);
  ae_transform_four_byte_blocks(0x3c660,0x3c6a0);
  return;
}


/* @k10d dispatch_command_by_index @ 0x000db2c6
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Dispatches to one of thirteen sub-functions based on the value of param_1.
 * summary:
 *   The function acts as a switch dispatcher, calling a specific callee for each case from
 *   0 to 12. For cases 1, 2, and 8, it masks the return value of the callee to 16 bits. For
 *   cases 3 and 4, it calls a function and then returns the value of a specific global data
 *   pointer. The other cases simply call their respective functions and return 0 or the
 *   callee's return value.
 * @end */
uint __attribute__((noinline, noipa)) afs_dispatch_command_by_index(uint32_t param_1)

{
  uint uVar1;
  
  uVar1 = 0;
  switch(param_1) {
  case 0:
    afs_write_masked_field_and_call();
    break;
  case 1:
    uVar1 = afs_clear_flag_and_set_status_bits();
    uVar1 = uVar1 & 0xffff;
    break;
  case 2:
    uVar1 = afs_update_state_flag_and_dispatch();
    uVar1 = uVar1 & 0xffff;
    break;
  case 3:
    afs_read_and_classify_two_samples();
    uVar1 = (uint)IO8(0x3c19a);
    break;
  case 4:
    afs_process_status_and_clear_flag();
    uVar1 = (uint)IO8(0x3c199);
    break;
  case 5:
    afs_set_flag_bit3_clear_counter();
    break;
  case 6:
    afs_toggle_bit7_and_check_state();
    break;
  case 7:
    afs_clear_flag_and_reset_state();
    break;
  case 8:
    uVar1 = afs_set_flag_and_call_helper();
    uVar1 = uVar1 & 0xffff;
    break;
  case 9:
    afs_repeat_two_byte_sequence_ten_times();
    break;
  case 10:
    afs_poll_average_and_transform_blocks();
    break;
  case 0xb:
    uVar1 = afs_poll_until_flag_or_timeout();
    break;
  case 0xc:
    cc_poll_flag_in_loop();
    break;
  default:
    break;
  }
  return uVar1;
}


/* @k10d FUN_000db338 @ 0x000db338
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_write_masked_field_and_call(void)

{
  write_masked_field_and_call_two_routines(0x1b,0x40);
  cc_wait_for_mode_flag_and_toggle(10);
  write_masked_field_and_call_two_routines(0x1b,0);
  return;
}

