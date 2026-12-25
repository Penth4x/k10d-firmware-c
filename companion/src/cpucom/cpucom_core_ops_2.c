/* cpucom_core_ops_2.c - Companion CPUCOM Core Part 2 (0xd581c..0xd5fbe)
 * Consolidated from 27 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (cc_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d call_subroutine_with_0x1e @ 0x000d581c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls store_scaled_value_and_flag with the constant argument 0x1e.
 * summary:
 *   This function is a one-line wrapper that invokes store_scaled_value_and_flag passing
 *   the immediate value 0x1e. It has no other logic, local variables, or side effects of
 *   its own. The role of store_scaled_value_and_flag is unknown, so the specific behavior
 *   of this wrapper cannot be determined.
 * @end */
void __attribute__((noinline, noipa)) cc_call_subroutine_with_0x1e(void)

{
  cc_store_scaled_value_and_flag(0x1e);
  return;
}


/* @k10d FUN_000d5820 @ 0x000d5820
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_store_scaled_value_and_flag_1(void)

{
  cc_store_scaled_value_and_flag(10);
  return;
}


/* @k10d set_two_byte_state_pair_000d5828 @ 0x000d5828
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a conditional byte to DAT_00000050 and a constant 0x13 to DAT_00000056.
 * summary:
 *   Checks if the lower two bits of DAT_00000484 equal 2. If true, sets DAT_00000050 to
 *   0xdb (0x24 - 1); otherwise sets it to 0x76 ('w' - 1). Always sets DAT_00000056 to 0x13.
 *   No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) cc_set_two_byte_state_pair(void)

{
  byte bVar1;
  undefined2 uVar2;
  short sVar3;
  
  bVar1 = IO8(0x484);
  if ((bVar1 & 3) == 2) {
    uVar2 = 0x813;
    sVar3 = 0x5dc;
  }
  else {
    uVar2 = 0x413;
    sVar3 = 0x177;
  }
  IO16(0x50) = sVar3 + -1;
  IO16(0x56) = 0;
  IO16(0x56) = uVar2;
  return;
}


/* @k10d store_scaled_value_and_flag @ 0x000d582a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Scales the input by a factor depending on a mode bit, stores the result minus one, and
 *   sets a fixed constant.
 * summary:
 *   Checks bits 0-1 of DAT_00000484. If the value is 2, multiplies param_1 by -12;
 *   otherwise multiplies by 0x7d (125). Stores the result minus 1 into DAT_00000050 and
 *   sets DAT_00000056 to 0x13. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) cc_store_scaled_value_and_flag(uint param_1)
{
  if ((IO8(0x484) & 3) == 2) {
    cc_start_timer(param_1 * 500, 0x813);
  }
  else {
    cc_start_timer(param_1 * 125, 0x413);
  }
}


/* @k10d set_char_and_length_globals @ 0x000d585e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes a character (derived from a mode flag) and a fixed length value to two global
 *   variables.
 * summary:
 *   Checks bits 0-1 of DAT_00000484; if equal to 2, sets DAT_00000050 to 0x27 (ASCII '('
 *   minus 1), otherwise sets it to 0x09 (newline minus 1). Always sets DAT_00000056 to
 *   0x13. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) cc_set_char_and_length_globals(void)
{
  cc_compute_index_from_mode(0x14);
}


/* @k10d compute_index_from_mode @ 0x000d5860
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Computes a small index value based on a mode flag and stores it in two global
 *   variables.
 * summary:
 *   The function checks bits 0-1 of DAT_00000484. If the value is 2, it doubles param_1;
 *   otherwise, it performs a right-shift by 1 after adding 1 (ceiling division by 2). The
 *   result is decremented by 1 and stored in DAT_00000050. DAT_00000056 is unconditionally
 *   set to 0x13. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) cc_compute_index_from_mode(int param_1)
{
  if ((IO8(0x484) & 3) == 2) {
    cc_start_timer((unsigned int)param_1 << 1, 0x413);
  }
  else {
    cc_start_timer((unsigned int)(param_1 + 1) >> 1, 0x13);
  }
}


/* @k10d start_timer_000d5886 @ 0x000d5886
 * name: descriptive (shared tail of the timer-start functions)
 * purpose:
 *   Starts timer 0x50/0x56: reload value v - 1, stop, then control word ctl.
 * summary:
 *   Stock's callers compute v (r4) and ctl (r0) and branch into this shared tail; it is a function
 *   of its own, called by each caller's C (before, every caller carried a private static copy).
 * @end */
void __attribute__((noinline, noipa)) cc_start_timer(unsigned int v, unsigned short ctl)
{
  IO16(0x50) = (unsigned short)(v - 1);
  IO16(0x56) = 0;
  IO16(0x56) = ctl;
}


/* @k10d clear_two_flag_bits_and_call @ 0x000d58fa
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   If a global flag is clear, clears bits 5 and 6 of a second global and calls two
 *   functions for each set bit.
 * summary:
 *   Checks DAT_0003c333 bit 0; if clear, tests DAT_0003c337 bits 5 (0x20) and 6 (0x40). For
 *   each set bit it clears that bit in DAT_0003c337 and calls call_d5afc_with_0xa5 or
 *   FUN_000d62a2 respectively. No other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) cc_clear_two_flag_bits_and_call(void)

{
  if ((BITS8(0x3c333).b0 == 0)) {
    if ((IO8(0x3c337) & 0x20) != 0) {
      IO8(0x3c337) = IO8(0x3c337) & 0xdf;
      cc_call_d5afc_with_0xa5();
    }
    if ((IO8(0x3c337) & 0x40) != 0) {
      IO8(0x3c337) = IO8(0x3c337) & 0xbf;
      cc_toggle_bit_and_dispatch_ag();
    }
  }
  return;
}


/* @k10d clear_bit_flags_in_dat_block @ 0x000d5936
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears and sets specific bits in a series of DAT_0000xxxx global variables.
 * summary:
 *   The function performs a sequence of bitwise AND and OR operations on multiple global
 *   variables (DAT_00000402, DAT_00000003, etc.) to modify their bit patterns. It also
 *   assigns specific constant ae_values to several other globals (e.g., DAT_00000423 = 0,
 *   DAT_000000c2 = 0x10). No callees are invoked, and the specific role of these globals is
 *   not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) cc_clear_bit_flags_in_dat_block(void)

{
  byte bVar1;
  
  BITS8(0x402).b7 = 0;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xfc;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 3;
  IO8(0x423) = 0;
  IO8(0xc2) = 0x10;
  IO8(0xc0) = 0;
  IO8(0xc3) = 0xb0;
  IO8(0xc7) = 0;
  IO8(0x451) = 0x1f;
  IO8(0x452) = 0x1f;
  BITS8(0xa).b6 = 0;
  BITS8(0x40a).b6 = 1;
  BITS8(0x42a).b6 = 0;
  BITS8(0x405).b0 = 0;
  BITS8(0xd1).b0 = 0;
  bVar1 = IO8(0xd3);
  IO8(0xd3) = bVar1 & 0xfc | 2;
  IO8(0x455) = 0x10;
  IO16(0x14e) = 0;
  return;
}


/* @k10d clear_and_set_flag_bits_000d59c4 @ 0x000d59c4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears and sets specific bits in multiple global byte variables and zeroes a small
 *   block of memory.
 * summary:
 *   The function performs a series of bitwise AND/OR operations on various DAT_ globals to
 *   clear or set individual bits. It also initializes a contiguous block of 8 bytes at
 *   0x0003c330 to zero. No callees are invoked, and the specific roles of the modified
 *   globals are not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) cc_clear_and_set_flag_bits(void)

{
  byte bVar1;
  
  BITS8(0x402).b7 = 0;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xfe | 2;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 3;
  IO8(0x423) = 0;
  IO8(0xc2) = 0x10;
  IO8(0xc0) = 0;
  IO8(0xc3) = 0xb2;
  IO8(0xc7) = 0;
  IO8(0x451) = 0x1f;
  IO8(0x452) = 0x1f;
  BITS8(0xa).b6 = 0;
  BITS8(0x40a).b6 = 1;
  BITS8(0x42a).b6 = 0;
  BITS8(0x405).b0 = 0;
  bVar1 = IO8(0xd3);
  IO8(0xd3) = bVar1 & 0xfc | 2;
  IO8(0x455) = 0x10;
  IO16(0x3c330) = 0;
  IO16(0x3c332) = 0;
  IO16(0x3c334) = 0;
  IO16(0x3c336) = 0;
  IO16(0x3c338) = 0;
  IO16(0x3c33a) = 0;
  IO16(0x3c33c) = 0;
  IO16(0x3c33e) = 0;
  IO8(0x3c321) = 0;
  BITS8(0xd0).b0 = 0;
  bVar1 = IO8(0xd1);
  IO8(0xd1) = bVar1 | 1;
  return;
}


/* @k10d clear_flag_bits_in_globals_000d5a9e @ 0x000d5a9e
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in several global byte variables and sets others to fixed ae_values.
 * summary:
 *   The function performs a series of bitwise AND and OR operations on global variables at
 *   low addresses (DAT_00000402, DAT_00000003, etc.). It clears bit 7 of DAT_00000402,
 *   clears the lower two bits of DAT_00000003, sets the lower two bits of DAT_00000403, and
 *   sets bit 6 of DAT_0000040a. It also zeroes DAT_00000423 and sets DAT_000000c2 to 0x10.
 *   No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) cc_clear_flag_bits_in_globals(void)

{
  byte bVar1;
  
  BITS8(0x402).b7 = 0;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xfc;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 3;
  IO8(0x423) = 0;
  IO8(0xc2) = 0x10;
  IO8(0xc0) = 0;
  IO8(0xc3) = 0xb0;
  IO8(0xc7) = 0;
  BITS8(0xa).b6 = 0;
  BITS8(0x40a).b6 = 1;
  BITS8(0x42a).b6 = 0;
  BITS8(0x405).b0 = 0;
  bVar1 = IO8(0xd1);
  IO8(0xd1) = bVar1 & 0xfe;
  return;
}


/* @k10d toggle_bit_and_call_two_routines @ 0x000d5afc
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Clears bit 0 of DAT_000000d1, sets bit 1 of DAT_0003c321, calls two routines, then
 *   reverses both bit changes and returns DAT_0003c319.
 * summary:
 *   The function performs a bracketed bit manipulation: it clears the LSB of DAT_000000d1
 *   and sets bit 1 of DAT_0003c321, then invokes FUN_000d5b38 and
 *   dispatch_state_handler_000d64ca. After the calls, it restores the original bit states
 *   by clearing bit 1 of DAT_0003c321 and setting the LSB of DAT_000000d1. Finally, it
 *   returns the value of DAT_0003c319. The roles of the two callees and the specific
 *   meaning of the bit flags are not determinable from the provided pseudocode.
 * @end */
uint8_t __attribute__((noinline, noipa)) cc_toggle_bit_and_call_two_routines(uint32_t param_x0)

{
  byte bVar1;
  
  BITS8(0xd1).b0 = 0;
  BITS8(0xd1).b0 = 0;
  BITS8(0xd1).b0 = 0;
  BITS8(0x3c321).b1 = 1;
  cc_init_globals_and_dispatch_event(param_x0);   /* stock: r4 = param_x0, unchanged */
  cc_dispatch_state_handler();
  IO8(0x3c321) = IO8(0x3c321) & 0xfd;
  bVar1 = IO8(0xd1);
  IO8(0xd1) = bVar1 | 1;
  return IO8(0x3c319);
}


/* @k10d FUN_000d5b38 @ 0x000d5b38
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint8_t __attribute__((noinline, noipa)) cc_init_globals_and_dispatch_event(uint32_t param_1)

{
  int iVar1;
  
  IO8(0x3c318) = 1;
  cc_clear_seven_zero_fields();
  cc_initialize_several_globals();
  cc_write_three_globals(0x30d3);
  iVar1 = cc_set_flag_and_dispatch(param_1);
  if (iVar1 == 0) {
    cc_write_three_globals(0x30d3);
    iVar1 = cc_process_buffer_state_flag();
    if ((iVar1 == 0) && (IO32(0x3c280) != 0)) {
      cc_dispatch_events_and_wait_flag();
    }
  }
  cc_initialize_seven_byte_globals();
  cc_dispatch_pending_event_1();
  cc_clear_dat_0000014e();
  IO8(0x3c318) = 0;
  return IO8(0x3c319);
}


/* @k10d initialize_several_globals @ 0x000d5b8a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets a small group of global variables to fixed initial ae_values.
 * summary:
 *   Writes the constant 2 to DAT_000000c7, 3 to DAT_0003c31a, 0 to DAT_000000c0, and 3 to
 *   DAT_00000423. It also modifies the upper bytes of the 32-bit value at DAT_000000c1 by
 *   setting them to 0x13b203 while preserving the low byte. No callees are invoked and no
 *   MMIO or memory-mapped I/O is performed.
 * @end */
void __attribute__((noinline, noipa)) cc_initialize_several_globals(void)

{
  byte bVar1;
  
  IO8(0xc7) = 0;
  IO16(0xc4) = 3;
  bVar1 = IO8(0xc7);
  IO8(0xc7) = bVar1 | 2;
  IO8(0x3c31a) = IO8(0xc1);
  IO8(0xc0) = 0;
  IO8(0xc3) = 0xb2;
  IO8(0xc2) = 0x13;
  IO8(0x423) = 3;
  return;
}


/* @k10d initialize_seven_byte_globals @ 0x000d5bc2
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets seven global byte variables to fixed initial ae_values and modifies two bit flags.
 * summary:
 *   The function writes specific constants to DAT_000000c2, DAT_000000c0, DAT_000000c3,
 *   DAT_000000c7, and DAT_00000423. It also sets bit 1 of DAT_00000003 and sets bits 0 and
 *   1 of DAT_00000403. No callees are invoked, and the role of these specific globals is
 *   not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) cc_initialize_seven_byte_globals(void)

{
  byte bVar1;
  
  IO8(0xc2) = 0x10;
  IO8(0xc0) = 0;
  IO8(0xc3) = 0xb2;
  IO8(0xc7) = 0;
  bVar1 = IO8(0x3);
  IO8(0x3) = bVar1 & 0xfe | 2;
  bVar1 = IO8(0x403);
  IO8(0x403) = bVar1 | 3;
  IO8(0x423) = 0;
  return;
}


/* @k10d clear_seven_zero_fields @ 0x000d5c00
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets seven adjacent 32-bit data fields to zero.
 * summary:
 *   The function writes the value 0 to seven distinct global data locations: DAT_0003c319,
 *   DAT_0003c318, DAT_0003c320, DAT_0003c31a, _DAT_0003c280, _DAT_0003c314, and
 *   _DAT_0003c310. It has no callees and performs no other operations. The specific roles
 *   of these data fields are not determinable from the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) cc_clear_seven_zero_fields(void)

{
  IO8(0x3c319) = 0;
  IO8(0x3c318) = 0;
  IO8(0x3c320) = 0;
  IO8(0x3c31a) = 0;
  IO32(0x3c280) = 0;
  IO32(0x3c314) = 0;
  IO32(0x3c310) = 0;
  return;
}


/* @k10d set_flag_and_dispatch @ 0x000d5c3a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets a bit in a global flag, stores an input byte, calls a dispatcher, and
 *   conditionally invokes further handlers based on a status byte.
 * summary:
 *   The function ORs 0x40 into DAT_0000000a and stores param_1 into DAT_0003c320. It calls
 *   dispatch_pending_event_000d5e64, then checks DAT_0003c319. If zero, it manipulates
 *   DAT_000000c1, clears the 0x40 bit, calls wait_flag_and_call_helper, clears a bit in
 *   DAT_000000d0, and potentially calls dispatch_pending_event_000d5ec0. If non-zero, it
 *   simply clears the 0x40 bit and a bit in DAT_000000d0. It returns the value of
 *   DAT_0003c319.
 * @end */
signed char __attribute__((noinline, noipa)) cc_set_flag_and_dispatch(uint8_t param_1)

{
  byte bVar1;
  
  BITS8(0xa).b6 = 1;
  IO8(0x3c320) = param_1;
  cc_dispatch_pending_event();
  if (IO8(0x3c319) == '\0') {
    IO8(0xc1) = param_1;
    BITS8(0xa).b6 = 0;
    cc_wait_flag_and_call_helper();
    bVar1 = IO8(0xd0);
    IO8(0xd0) = bVar1 & 0xfe;
    IO8(0x3c31a) = IO8(0xc1);
    if (IO8(0x3c319) == '\0') {
      cc_dispatch_pending_event_1();
    }
  }
  else {
    BITS8(0xd0).b0 = 0;
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0xbf;
  }
  return IO8(0x3c319);
}


/* @k10d process_buffer_state_flag @ 0x000d5c96
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a status byte and conditionally updates buffer pointers and control flags.
 * summary:
 *   The function calls compute_index_from_code and sets bit 6 of DAT_0000000a. It branches
 *   on DAT_0003c319; if zero, it manipulates DAT_0003c310 and DAT_0003c314, potentially
 *   calling dispatch_pending_event_000d5ec0. It clears bit 0 of DAT_000000d0 and bit 6 of
 *   DAT_0000000a in both branches. Returns the value of DAT_0003c319.
 * @end */
signed char __attribute__((noinline, noipa)) cc_process_buffer_state_flag(void)

{
  byte bVar1;
  
  cc_compute_index_from_code(IO8(0x3c320));
  BITS8(0xa).b6 = 1;
  cc_dispatch_pending_event();
  if (IO8(0x3c319) == '\0') {
    IO8(0xc1) = (signed char)IO32(0x3c314);
    BITS8(0xa).b6 = 0;
    cc_wait_flag_and_call_helper();
    BITS8(0xd0).b0 = 0;
    bVar1 = IO8(0xc1);
    IO32(0x3c310) = (uint)bVar1;
    if (0xfe < IO32(0x3c310)) {
      IO32(0x3c310) = 0;
    }
    if (IO8(0x3c319) == '\0') {
      IO32(0x3c280) = IO32(0x3c314);
      if (IO32(0x3c314) < IO32(0x3c310)) {
        IO32(0x3c280) = IO32(0x3c310);
      }
      if (IO32(0x3c280) != 0) {
        cc_dispatch_pending_event_1();
      }
    }
  }
  else {
    BITS8(0xd0).b0 = 0;
    bVar1 = IO8(0xa);
    IO8(0xa) = bVar1 & 0xbf;
  }
  return IO8(0x3c319);
}


/* @k10d compute_index_from_code @ 0x000d5d18
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calculates a value based on param_1 and stores it in two global variables.
 * summary:
 *   The function takes an integer parameter and computes a result using a switch-like
 *   logic. For specific ae_values (0x60, 0x62, 0x67), it performs arithmetic on _DAT_0003c328.
 *   For other ae_values, it uses param_1 as an index into a byte array at 0x000fb40c. The
 *   result is clamped to 0 if it exceeds 0xfe, then stored in _DAT_0003c314 and
 *   _DAT_0003c280.
 * @end */
void __attribute__((noinline, noipa)) cc_compute_index_from_code(int param_1)

{
  if (param_1 == 0x60) {
    IO32(0x3c314) = IO16(0x3c328) + 6;
  }
  else if (param_1 == 0x62) {
    IO32(0x3c314) = (uint)IO16(0x3c328) * 2 + 4;
  }
  else if (param_1 == 0x67) {
    IO32(0x3c314) = IO16(0x3c328) + 4;
  }
  else {
    IO32(0x3c314) = (uint)(byte)((uint8_t *)&DAT_000fb40c)[param_1];
  }
  if (0xfe < IO32(0x3c314)) {
    IO32(0x3c314) = 0;
  }
  IO32(0x3c280) = IO32(0x3c314);
  return;
}


/* @k10d FUN_000d5d6a @ 0x000d5d6a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
signed char __attribute__((noinline, noipa)) cc_dispatch_events_and_wait_flag(void)

{
  byte bVar1;
  uint uVar2;
  undefined1 uVar3;
  uint uVar4;
  
  uVar2 = IO32(0x3c280) - 1;
  (*(code *)TBL_000fb50c[IO8(0x3c320)])();
  uVar4 = 0;
  if (IO32(0x3c280) != 0) {
    do {
      BITS8(0xa).b6 = 1;
      if (uVar4 < IO32(0x3c314)) {
        uVar3 = (&DAT_0003c2ca)[uVar4];
      }
      else {
        uVar3 = 0;
      }
      cc_dispatch_pending_event();
      if (IO8(0x3c319) == '\0') {
        IO8(0xc1) = uVar3;
        BITS8(0xa).b6 = 0;
        cc_wait_flag_and_call_helper();
        bVar1 = IO8(0xd0);
        IO8(0xd0) = bVar1 & 0xfe;
        uVar3 = IO8(0xc1);
        if (IO8(0x3c319) != '\0') {
          return IO8(0x3c319);
        }
        if (uVar4 < IO32(0x3c310)) {
          (&DAT_0003c284)[uVar4] = uVar3;
        }
        if (uVar4 < uVar2) {
          cc_dispatch_pending_event_1();
        }
      }
      else {
        BITS8(0xd0).b0 = 0;
        bVar1 = IO8(0xa);
        IO8(0xa) = bVar1 & 0xbf;
      }
      if (IO8(0x3c319) != '\0') {
        return IO8(0x3c319);
      }
      uVar4 = uVar4 + 1;
    } while (uVar4 < IO32(0x3c280));
  }
  if (IO8(0x3c319) == '\0') {
    (*(code *)TBL_000fb90c[IO8(0x3c31a)])();
  }
  return IO8(0x3c319);
}


/* @k10d write_three_globals @ 0x000d5e2c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Stores the input byte and two fixed constants into three consecutive global variables.
 * summary:
 *   The function writes param_1 to DAT_0000014a, sets DAT_0000014c to 0, and sets
 *   _DAT_0000014e to 0xec04. It has no callees and performs no other operations. The roles
 *   of these global variables are not determinable from the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) cc_write_three_globals(uint16_t param_1)

{
  IO16(0x14e) = 0;
  IO16(0x14a) = param_1;
  IO16(0x14c) = 0;
  IO16(0x14e) = 0x2c04;
  IO16(0x14e) = 0xec04;
  return;
}


/* @k10d clear_dat_0000014e @ 0x000d5e4c
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets the global variable DAT_0000014e to zero.
 * summary:
 *   The function performs a single store operation, writing the value 0 to the global
 *   variable DAT_0000014e. It has no other side effects, no conditional logic, and no calls
 *   to other functions. The role of DAT_0000014e is not determinable from the provided
 *   pseudocode.
 * @end */
void __attribute__((noinline, noipa)) cc_clear_dat_0000014e(void)

{
  IO16(0x14e) = 0;
  return;
}


/* @k10d dispatch_pending_event_000d5e64 @ 0x000d5e64
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Loops checking a global flag and dispatches to one of three handlers based on a state
 *   byte.
 * summary:
 *   The function polls DAT_00000005 and DAT_0000014f in a loop. It branches on the value of
 *   DAT_0003c085 (1, 2, or 3) to call FUN_000cdeb8, cc_conditional_af_init, or
 *   cc_dispatch_delayed_action respectively. If the loop exits, it calls check_low_nibble_flag
 *   and sets DAT_0003c319 to 2 if the result is zero.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_pending_event(void)

{
  byte bVar1;
  int iVar2;
  
  bVar1 = IO8(0x5);
  while( true ) {
    if ((bVar1 & 1) != 0) {
      return;
    }
    bVar1 = IO8(0x14f);
    if ((bVar1 & 0x10) != 0) break;
    if (IO8(0x3c085) == '\x01') {
      sm_adjust_and_call_subroutine_wrapper();
    }
    else if (IO8(0x3c085) == '\x02') {
      cc_conditional_af_init();
    }
    else if (IO8(0x3c085) == '\x03') {
      cc_dispatch_delayed_action(0);
    }
    bVar1 = IO8(0x5);
  }
  iVar2 = cc_check_low_nibble_flag();
  if (iVar2 != 0) {
    return;
  }
  IO8(0x3c319) = 2;
  return;
}


/* @k10d dispatch_pending_event_000d5ec0 @ 0x000d5ec0
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks a global event code and calls one of three handlers, or a fallback handler if a
 *   flag is set.
 * summary:
 *   The function loops while a global flag (DAT_00000005) is set and another flag
 *   (DAT_0000014f) is not. It reads a byte from DAT_0003c085 and dispatches to
 *   FUN_000cdeb8, cc_conditional_af_init, or cc_dispatch_delayed_action based on ae_values 1, 2, or 3. If
 *   the loop exits due to the flag, it calls check_low_nibble_flag; if that returns 0, it
 *   sets DAT_0003c319 to 3.
 * @end */
void __attribute__((noinline, noipa)) cc_dispatch_pending_event_1(void)

{
  byte bVar1;
  int iVar2;
  
  bVar1 = IO8(0x5);
  while( true ) {
    if ((bVar1 & 1) == 0) {
      return;
    }
    bVar1 = IO8(0x14f);
    if ((bVar1 & 0x10) != 0) break;
    if (IO8(0x3c085) == '\x01') {
      sm_adjust_and_call_subroutine_wrapper();
    }
    else if (IO8(0x3c085) == '\x02') {
      cc_conditional_af_init();
    }
    else if (IO8(0x3c085) == '\x03') {
      cc_dispatch_delayed_action(0);
    }
    bVar1 = IO8(0x5);
  }
  iVar2 = cc_check_low_nibble_flag();
  if (iVar2 != 0) {
    return;
  }
  IO8(0x3c319) = 3;
  return;
}


/* @k10d wait_flag_and_call_helper @ 0x000d5f1c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Spins until a bit in DAT_0000014f is set, then calls check_low_nibble_flag and sets a
 *   flag if it returns zero.
 * summary:
 *   The function first checks if bit 4 of DAT_000000c0 is set, returning immediately if so.
 *   It then enters a loop waiting for bit 4 of DAT_0000014f to become set. Once the
 *   condition is met, it calls check_low_nibble_flag. If that call returns 0, it sets
 *   DAT_0003c319 to 1. The specific roles of the data globals and the callee are not
 *   determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) cc_wait_flag_and_call_helper(void)

{
  byte bVar1;
  int iVar2;
  
  bVar1 = IO8(0xc0);
  while( true ) {
    if ((bVar1 & 0x10) != 0) {
      return;
    }
    bVar1 = IO8(0x14f);
    if ((bVar1 & 0x10) != 0) break;
    bVar1 = IO8(0xc0);
  }
  iVar2 = cc_check_low_nibble_flag();
  if (iVar2 != 0) {
    return;
  }
  IO8(0x3c319) = 1;
  return;
}


/* @k10d check_low_nibble_flag @ 0x000d5f68
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns true if the low nibble of DAT_0003c319 is non-zero.
 * summary:
 *   Reads the global DAT_0003c319 and tests whether its lower 4 bits are set. No side
 *   effects or callees. The role of DAT_0003c319 is unknown.
 * @end */
bool __attribute__((noinline, noipa)) cc_check_low_nibble_flag(void)

{
  return (IO8(0x3c319) & 0xf) != 0;
}


/* @k10d FUN_000d5fbe @ 0x000d5fbe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) cc_toggle_bit_and_dispatch_a(void)

{
  cc_toggle_bit_and_call_two_routines(0x41);
  return;
}

