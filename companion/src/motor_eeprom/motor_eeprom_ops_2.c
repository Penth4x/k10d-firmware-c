/* motor_eeprom_ops_2.c - Companion Motor/EEPROM Operations Part 2 (0xe9ce4..0xea21a)
 * Consolidated from 23 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only. @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 * Naming: 'motor'/'eeprom' only in module prefix, functions by concrete action.
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d wait_and_copy_byte @ 0x000e9ce4
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Waits for two flags in DAT_00000060 to be set, copying a byte from DAT_00000062 into
 *   DAT_0003c215 and DAT_0003c217.
 * summary:
 *   The function performs two sequential busy-wait loops, polling bits 3 and 4 of the
 *   global DAT_00000060. Between the waits, it constructs a 32-bit value in DAT_00000061 by
 *   combining DAT_0003c217 and DAT_00000062. It stores the byte from DAT_00000062 into
 *   DAT_0003c215 at the start and into DAT_0003c217 after the second wait. No callees are
 *   invoked.
 * @end */
void wait_and_copy_byte(void)

{
  byte bVar1;
  
  IO8(0x3c215) = IO8(0x61);
  bVar1 = IO8(0x60);
  while ((bVar1 & 8) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x61) = IO8(0x3c217);
  bVar1 = IO8(0x60);
  while ((bVar1 & 0x10) == 0) {
    bVar1 = IO8(0x60);
  }
  IO8(0x3c217) = IO8(0x61);
  return;
}

/* @k10d poll_status_bit_sequence @ 0x000e9d20
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls DAT_0003c218 bits 1 and 0 in a specific sequence, calling helper functions
 *   between checks.
 * summary:
 *   The function executes a fixed sequence of polling loops on the global variable
 *   DAT_0003c218. It first waits for bit 1 to clear, then bit 0 to clear, calls
 *   toggle_ram_flag_and_call_sequence and set_flag_and_call_helper_000e9e18, and finally
 *   waits for bit 1 to set before calling set_flag_and_call_helper_000e9e08. The helper
 *   set_global_to_eight_and_call_helper is called repeatedly during each wait loop, likely
 *   to perform a delay or status refresh. The specific hardware or protocol context is not
 *   identifiable from the provided pseudocode and callees.
 * @end */
void __attribute__((noipa)) poll_status_bit_sequence(void)

{
  do {
    set_global_to_eight_and_call_helper();
  } while ((IO8(0x3c218) & 2) != 0);
  do {
    set_global_to_eight_and_call_helper();
  } while ((IO8(0x3c218) & 1) != 0);
  toggle_ram_flag_and_call_sequence();
  me_write_3c217_2();
  do {
    set_global_to_eight_and_call_helper();
  } while ((IO8(0x3c218) & 2) == 0);
  me_write_3c217_1();
  return;
}

/* @k10d me_read_3c218 @ 0x000e9d46
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noipa)) me_read_3c218(void)

{
  do {
    set_global_to_eight_and_call_helper();
  } while ((IO8(0x3c218) & 2) != 0);
  do {
    set_global_to_eight_and_call_helper();
  } while ((IO8(0x3c218) & 1) == 0);
  me_set_0_b7_2();
  me_write_3c217_2();
  do {
    set_global_to_eight_and_call_helper();
  } while ((IO8(0x3c218) & 2) == 0);
  me_write_3c217_1();
  return;
}

/* @k10d toggle_ram_flag_and_call_sequence @ 0x000e9d6c
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Sets bit 7 of bRam00000000, calls FUN_000e9c7a three times with DAT_0003c217=8, then
 *   clears bit 7.
 * summary:
 *   The function sets bit 7 of the global bRam00000000, calls wait_if_flag_is_two, sets
 *   DAT_0003c217 to 8, then calls FUN_000e9c7a three times (copying DAT_0003c217 to
 *   DAT_0003c21f and DAT_0003c21e between calls). It finishes by clearing bit 7 of
 *   bRam00000000 and calling wait_if_flag_is_two again. The callees wait_if_flag_is_two and
 *   FUN_000e9c7a have no verified names, so the higher-level purpose is not determinable.
 * @end */
void toggle_ram_flag_and_call_sequence(void)

{
  byte bVar1;
  
  BITS8(0x0).b7 = 1;
  cc_wait_if_flag_is_two();
  IO8(0x3c217) = 8;
  me_set_40a_b0();
  me_set_40a_b0();
  IO8(0x3c21f) = IO8(0x3c217);
  me_set_40a_b0();
  IO8(0x3c21e) = IO8(0x3c217);
  cc_wait_if_flag_is_two();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0x7f;
  cc_wait_if_flag_is_two();
  return;
}

/* @k10d me_set_0_b7_2 @ 0x000e9db2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_0_b7_2(void)

{
  byte bVar1;
  
  BITS8(0x0).b7 = 1;
  cc_wait_if_flag_is_two();
  IO8(0x3c217) = 10;
  me_set_40a_b0();
  IO8(0x3c217) = IO8(0x3c21f);
  me_set_40a_b0();
  IO8(0x3c217) = IO8(0x3c21e);
  me_set_40a_b0();
  cc_wait_if_flag_is_two();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0x7f;
  cc_wait_if_flag_is_two();
  return;
}

/* @k10d set_global_to_eight_and_call_helper @ 0x000e9df8
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Writes the constant 8 to DAT_0003c217 and then calls FUN_000e9e28.
 * summary:
 *   The function sets the global variable DAT_0003c217 to the value 8. It then invokes the
 *   callee FUN_000e9e28. No other side effects or arguments are visible in the pseudocode.
 * @end */
void set_global_to_eight_and_call_helper(void)

{
  IO8(0x3c217) = 8;
  me_set_0_b7_3();
  return;
}

/* @k10d me_write_3c217_1 @ 0x000e9e08
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes 0xd to DAT_0003c217 and then calls FUN_000e9e28.
 * summary:
 *   The function sets the global DAT_0003c217 to the value 0xd and immediately invokes
 *   FUN_000e9e28. No other operations, MMIO accesses, or kernel primitives are visible in
 *   the pseudocode. The role of DAT_0003c217 and FUN_000e9e28 is not determinable from the
 *   given information.
 * @end */
void me_write_3c217_1(void)

{
  IO8(0x3c217) = 0xd;
  me_set_0_b7_3();
  return;
}

/* @k10d me_write_3c217_2 @ 0x000e9e18
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Writes 0xc to DAT_0003c217 and then calls FUN_000e9e28.
 * summary:
 *   The function sets the global DAT_0003c217 to the value 0xc and immediately invokes
 *   FUN_000e9e28. No other operations, branches, or side effects are visible in the
 *   pseudocode. The role of DAT_0003c217 and FUN_000e9e28 is not determinable from the
 *   provided information.
 * @end */
void me_write_3c217_2(void)

{
  IO8(0x3c217) = 0xc;
  me_set_0_b7_3();
  return;
}

/* @k10d me_set_0_b7_3 @ 0x000e9e28
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_set_0_b7_3(void)

{
  byte bVar1;
  
  BITS8(0x0).b7 = 1;
  cc_wait_if_flag_is_two();
  me_set_40a_b0();
  cc_wait_if_flag_is_two();
  bVar1 = IO8(0x0);
  IO8(0x0) = bVar1 & 0x7f;
  cc_wait_if_flag_is_two();
  IO8(0x3c218) = IO8(0x3c217);
  return;
}

/* @k10d initialize_buffer_pair @ 0x000e9e8a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Initializes a buffer and conditionally initializes a second buffer based on a status
 *   check.
 * summary:
 *   Calls advance_seven_state_counter, then initializes a buffer at SUB_0003ec00 with size
 *   0x400 via copy_words_via_callback. Checks a status via toggle_bit7_based_on_flag; if
 *   non-zero, initializes a second buffer at DAT_0003f580 using parameters from
 *   DAT_0003f512 and DAT_0003f515. Finally calls count_short_sentinel_values and
 *   compute_sixteen_byte_table.
 * @end */
void initialize_buffer_pair(void)

{
  int iVar1;
  
  advance_seven_state_counter();
  copy_words_via_callback(0,(void *)&SUB_0003ec00,0x400);
  iVar1 = toggle_bit7_based_on_flag();
  if (iVar1 == 0) {
    IO16(0x3f514) = 0;
  }
  else {
    copy_words_via_callback(IO16(0x3f512),(volatile void *)&DAT_0003f580,IO8(0x3f515));
  }
  count_short_sentinel_values(0,(void *)&SUB_0003ec00,0x400);
  compute_sixteen_byte_table();
  return;
}

/* @k10d advance_seven_state_counter @ 0x000e9eda
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Reads a value, subtracts 6, and advances a 0-6 counter if a helper call succeeds.
 * summary:
 *   Calls clear_bits_in_ram_byte and stores the result minus 6 into DAT_0003c018. If the
 *   value is less than 7, it writes two shifted constants (0x20 and 0x30) to DAT_0003c01a
 *   and DAT_0003c01c, then calls verify_two_byte_checksum with a masked shift of 0xfff. If
 *   verify_two_byte_checksum returns non-zero, the counter is incremented; otherwise it
 *   remains. If the initial value is 7 or greater, the counter resets to 0. Returns the
 *   final counter value.
 * @end */
byte advance_seven_state_counter(void)

{
  signed char cVar2;
  int iVar1;
  
  cVar2 = clear_bits_in_ram_byte();
  IO8(0x3c018) = cVar2 - 6;
  if (IO8(0x3c018) < 7) {
    IO16(0x3c01a) = (undefined2)(0x20 << (IO8(0x3c018) & 0xf));
    IO16(0x3c01c) = (undefined2)(0x30 << (IO8(0x3c018) & 0xf));
    iVar1 = verify_two_byte_checksum(0xfffU >> (6 - IO8(0x3c018) & 0x1f) & 0xffff);
    if (iVar1 != 0) {
      IO8(0x3c018) = IO8(0x3c018) + 1;
    }
  }
  else {
    IO8(0x3c018) = 0;
  }
  return IO8(0x3c018);
}

/* @k10d verify_two_byte_checksum @ 0x000e9f3c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks if a 16-bit value matches the sum of its two bytes, returning 1 on mismatch.
 * summary:
 *   The function splits the 16-bit input into high and low bytes using FUN_000e9fd2. It
 *   iterates twice, calling check_and_run_two_routines with alternating 0x5aa5 and 0xffff
 *   values, and compares the result of FUN_000e9fd2 against the expected byte. If a
 *   mismatch is found, it returns 1; otherwise, it returns 0. The final call to
 *   check_and_run_two_routines restores the original high byte value.
 * @end */
uint32_t verify_two_byte_checksum(int param_1)

{
  undefined2 uVar2;
  uint uVar1;
  uint uVar3;
  short sVar4;
  undefined4 uVar5;
  
  uVar5 = 0;
  uVar2 = me_clear_flags_update_status_reverse_bits(param_1);
  uVar3 = 0x5aa5;
  sVar4 = 2;
  do {
    check_and_run_two_routines(param_1,uVar3);
    uVar1 = me_clear_flags_update_status_reverse_bits(param_1 >> 1 & 0xffff);
    if (uVar1 != uVar3) {
      uVar5 = 1;
      break;
    }
    uVar3 = (uVar3 ^ 0xffffffff) & 0xffff;
    sVar4 = sVar4 + -1;
  } while (sVar4 != 0);
  check_and_run_two_routines(param_1,uVar2);
  return uVar5;
}

/* @k10d toggle_bit7_based_on_flag @ 0x000e9f88
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets or clears bit 7 of DAT_0003c018 based on whether DAT_0003f3f0 equals 0xffffa55a.
 * summary:
 *   The function checks if the global _DAT_0003f3f0 is equal to -0x5aa6 (0xffffa55a). If it
 *   is, bit 7 of DAT_0003c018 is cleared; otherwise, bit 7 is set. It returns true if the
 *   condition was met (i.e., bit 7 was cleared). No other side effects or callees are
 *   present.
 * @end */
bool toggle_bit7_based_on_flag(void)

{
  if (IO16(0x3f3f0) != 0xa55a) {
    IO8(0x3c018) = IO8(0x3c018) | 0x80;
  }
  else {
    BITS8(0x3c018).b7 = 0;
  }
  return IO16(0x3f3f0) == 0xa55a;
}

/* @k10d copy_words_via_callback @ 0x000e9fa6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Copies param_3 16-bit words from a source pointer into a destination array, fetching
 *   each word through a helper function.
 * summary:
 *   Loops param_3 times, calling FUN_000e9fd2 with the current source pointer (param_1) to
 *   obtain a 16-bit value, stores it into the destination (param_2), and increments both
 *   pointers. The source pointer is masked to 16 bits each iteration, suggesting a
 *   64K-bounded address space. No other side effects are visible.
 * @end */
void copy_words_via_callback(uint param_1,volatile uint16_t *param_2,uint param_3)

{
  undefined2 uVar1;
  
  for (; param_3 != 0; param_3 = param_3 - 1 & 0xffff) {
    uVar1 = me_clear_flags_update_status_reverse_bits(param_1);
    *param_2 = uVar1;
    param_1 = param_1 + 1 & 0xffff;
    param_2 = param_2 + 1;
  }
  return;
}

/* @k10d me_clear_flags_update_status_reverse_bits @ 0x000e9fd2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noipa)) me_clear_flags_update_status_reverse_bits(uint32_t param_1)

{
  undefined4 uVar1;
  
  clear_interrupt_flags_and_update_counters();
  update_bitmask_status_byte(6,param_1);
  if ((BITS8(0x3c023).b6 == 0)) {
    uVar1 = reverse_bits_in_word(0);
  }
  else {
    uVar1 = 0;
  }
  clear_bit_and_set_flags();
  return uVar1;
}

/* @k10d check_and_run_two_routines @ 0x000ea000
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calls a check function and, if it returns non-zero, invokes two additional routines
 *   before returning the check result.
 * summary:
 *   The function calls compare_and_adjust_value_000ea04e and stores its return value. If
 *   that value is non-zero, it calls wait_for_ram_flag_bit0 and FUN_000ea14a in sequence.
 *   It returns a boolean indicating whether the initial check was non-zero. No memory
 *   writes or MMIO operations are visible in this function itself.
 * @end */
bool __attribute__((noipa)) check_and_run_two_routines(uint32_t param_x0, uint32_t param_x1)

{
  int iVar1;
  
  iVar1 = me_check_value_match_or_compute(param_x0, param_x1);
  if (iVar1 != 0) {
    wait_for_ram_flag_bit0();
    me_clear_flags_update_bitmask_4();
  }
  return iVar1 != 0;
}

/* @k10d me_check_value_match_or_compute @ 0x000ea04e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks if a value from param_1 matches param_2, returning 0 if equal or calling a
 *   helper to compute a result if different.
 * summary:
 *   The function calls FUN_000e9fd2 with param_1 to retrieve a value. If this value equals
 *   param_2, it returns 0. Otherwise, it calls FUN_000ea0d2 with both parameters and
 *   returns the result. The specific roles of the callees are unknown, so the exact domain
 *   (e.g., settings, hardware) cannot be determined.
 * @end */
uint32_t __attribute__((noipa)) me_check_value_match_or_compute(uint32_t param_1,int param_2)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = me_clear_flags_update_status_reverse_bits(param_1);
  if (iVar1 == param_2) {
    uVar2 = 0;
  }
  else {
    uVar2 = me_read_status_update_bitmask_reverse(param_1,param_2);
  }
  return uVar2;
}

/* @k10d me_read_status_update_bitmask_reverse @ 0x000ea0d2
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noipa)) me_read_status_update_bitmask_reverse(uint32_t param_1,uint32_t param_2)

{
  me_read_3c01c();
  clear_interrupt_flags_and_update_counters();
  update_bitmask_status_byte(5,param_1);
  if ((BITS8(0x3c023).b6 == 0)) {
    reverse_bits_in_word(param_2);
  }
  clear_bit_and_set_flags();
  return 1;
}

/* @k10d wait_for_ram_flag_bit0 @ 0x000ea11c
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Calls an init routine, spins until bit 0 of bRam00000000 is set, then calls a follow-up
 *   routine.
 * summary:
 *   The function invokes clear_interrupt_flags_and_update_counters, then busy-waits in a
 *   do-while loop until the low bit of the global bRam00000000 becomes 1. After the flag is
 *   observed set, it calls clear_bit_and_set_flags and returns. No other side effects or
 *   MMIO accesses are visible in the pseudocode.
 * @end */
void __attribute__((noipa)) wait_for_ram_flag_bit0(void)

{
  byte bVar1;
  
  clear_interrupt_flags_and_update_counters();
  bVar1 = IO8(0x0);
  while ((bVar1 & 1) == 0) {
    bVar1 = IO8(0x0);
  }
  clear_bit_and_set_flags();
  return;
}

/* @k10d me_read_3c01c @ 0x000ea136
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void me_read_3c01c(void)

{
  clear_interrupt_flags_and_update_counters();
  update_bitmask_status_byte(4,IO16(0x3c01c));
  clear_bit_and_set_flags();
  return;
}

/* @k10d me_clear_flags_update_bitmask_4 @ 0x000ea14a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noipa)) me_clear_flags_update_bitmask_4(void)

{
  clear_interrupt_flags_and_update_counters();
  update_bitmask_status_byte(4,0);
  clear_bit_and_set_flags();
  return;
}

/* @k10d update_bitmask_status_byte @ 0x000ea1ac
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates a global status byte by setting or clearing bit 1 based on the presence of bits
 *   in two input masks.
 * summary:
 *   The function calls wait_if_flag_is_two, then iterates through the lower 8 bits of
 *   param_1 and the bits defined by _DAT_0003c01a in param_2. For each bit, it sets bit 1
 *   of bRam00000000 if the input bit is set, or clears it if the input bit is clear. It
 *   calls wait_if_flag_is_two again before returning. The role of wait_if_flag_is_two and
 *   the specific meaning of bRam00000000 are unknown.
 * @end */
void update_bitmask_status_byte(uint param_1,uint param_2)

{
  byte bVar1;
  uint uVar2;
  
  cc_wait_if_flag_is_two();
  uVar2 = 8;
  do {
    if ((param_1 & 0xffff & uVar2) == 0) {
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 & 0xfd;
    }
    else {
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 | 2;
    }
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 4;
    uVar2 = uVar2 >> 1;
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 & 0xfb;
  } while (uVar2 != 0);
  uVar2 = (uint)IO16(0x3c01a);
  if (IO16(0x3c01a) != 0) {
    do {
      if ((param_2 & uVar2) == 0) {
        bVar1 = IO8(0x0);
        IO8(0x0) = bVar1 & 0xfd;
      }
      else {
        bVar1 = IO8(0x0);
        IO8(0x0) = bVar1 | 2;
      }
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 | 4;
      uVar2 = uVar2 >> 1;
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 & 0xfb;
    } while (uVar2 != 0);
  }
  cc_wait_if_flag_is_two();
  return;
}

/* @k10d reverse_bits_in_word @ 0x000ea21a
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Reverses the bit order of a 15-bit value stored in the lower bits of param_1.
 * summary:
 *   Iterates 15 times, shifting a mask down from bit 14 to bit 0. For each bit, it sets or
 *   clears bit 1 of the global bRam00000000, then reads bit 0 of that global into the
 *   result accumulator uVar2. The function returns the 15-bit reversed value in uVar2. No
 *   callees are invoked.
 * @end */
uint reverse_bits_in_word(uint param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  uVar3 = 0x8000;
  do {
    if ((param_1 & uVar3) == 0) {
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 & 0xfd;
    }
    else {
      bVar1 = IO8(0x0);
      IO8(0x0) = bVar1 | 2;
    }
    BITS8(0x0).b2 = 1;
    uVar3 = uVar3 >> 1;
    uVar2 = (uVar2 & 0x7fff) << 1;
    BITS8(0x0).b2 = 0;
    bVar1 = IO8(0x0);
    if ((bVar1 & 1) != 0) {
      uVar2 = uVar2 | 1;
    }
  } while (uVar3 != 0);
  return uVar2;
}
