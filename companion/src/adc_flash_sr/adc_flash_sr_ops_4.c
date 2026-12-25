/* adc_flash_sr_ops_4.c - Companion ADC/Flash/SR Part 4 (0xdb35a..0xdbca6)
 * Consolidated from 25 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (afs_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d update_state_flag_and_dispatch_000db35a @ 0x000db35a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a state byte based on multiple flag conditions and calls one of three handler
 *   functions.
 * summary:
 *   The function reads several global flag bytes (DAT_0003c036, DAT_0003c02f, DAT_0003c123,
 *   DAT_0003c395) and a state byte (DAT_0003c198). It modifies DAT_0003c193 by setting bit
 *   5 (0x20) under certain conditions. Depending on the combination of flags, it calls
 *   FUN_000db3cc, check_flag_and_call_helper_000db7e6, or FUN_000db802. It returns the
 *   value of bit 7 of DAT_0003c193.
 * @end */
byte __attribute__((noinline, noipa)) afs_update_state_flag_and_dispatch(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar2 = IO8(0x3c198);
  if ((BITS8(0x3c036).b0 == 0)) {
    bVar1 = IO8(0x3c193) | 0x20;
    if ((((BITS8(0x3c02f).b0 == 0)) && ((BITS8(0x3c123).b7 == 0))) && ((BITS8(0x3c395).b4 == 0)))
    {
      if ((IO8(0x3c198) & 0x40) == 0) {
        IO8(0x3c198) = 0x40;
        IO8(0x3c193) = bVar1;
        afs_dispatch_transition_and_clear_flag();
        bVar2 = IO8(0x3c198);
      }
      else if ((IO8(0x3c193) & 0x80) == 0) {
        IO8(0x3c193) = bVar1;
        if (((IO8(0x3c198) & 0x20) != 0) &&
           (bVar2 = IO8(0x3c198) & 0xdf, (IO8(0x3c198) & 0x10) == 0)) {
          IO8(0x3c198) = IO8(0x3c198) & 0xd0;
          afs_dispatch_transition_and_clear_flag();
          bVar2 = IO8(0x3c198);
        }
      }
      else {
        IO8(0x3c193) = bVar1;
        afs_dispatch_transition_and_clear_flag();
        bVar2 = IO8(0x3c198);
      }
    }
    else {
      IO8(0x3c193) = bVar1;
      afs_check_flag_and_call_helper();
      bVar2 = IO8(0x3c198);
    }
  }
  else if ((IO8(0x3c193) & 0x20) != 0) {
    afs_clear_flag_and_set_status_bits();
    bVar2 = IO8(0x3c198);
  }
  IO8(0x3c198) = bVar2;
  return IO8(0x3c193) >> 7;
}


/* @k10d FUN_000db3cc @ 0x000db3cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_transition_and_clear_flag(void)

{
  int iVar1;
  
  if ((BITS8(0x3c198).b2 == 0)) {
    if ((((BITS8(0x3c198).b3 == 0)) && ((BITS8(0x3c214).b0 == 0))) &&
       (((BITS8(0x3ce62).b1 == 0) || ((BITS8(0x3f50c).b7 != 0))))) {
      call_subroutine_with_arg_9();
      iVar1 = update_state_flags_and_dispatch();
      if (iVar1 == 1) {
        afs_clear_flag_and_set_status_bits();
        return;
      }
    }
    sm_reset_flags_and_process_transition();
    afs_dispatch_state_transition_2();
    if (((BITS8(0x3c198).b3 == 0)) || ((BITS8(0x3c198).b2 != 0))) {
      afs_set_flag_bit3_clear_counter();
      IO8(0x3ce62) = IO8(0x3ce62) & 0xfb;
    }
    else {
      afs_process_status_and_clear_flag();
    }
  }
  else {
    afs_clear_flag_and_reset_state();
  }
  return;
}


/* @k10d dispatch_state_transition_000db42a @ 0x000db42a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a state machine in DAT_0003c198 based on the return value of
 *   read_and_classify_two_samples.
 * summary:
 *   The function calls read_and_classify_two_samples to retrieve a state code (0-3 or
 *   other). It then modifies the lower bits of DAT_0003c198 (masking with 0xf8 or 0x78) and
 *   sets specific bits (1, 3, or 7) depending on the code and the state of DAT_0003ce62. It
 *   branches to either toggle_bit7_and_check_state or clear_flag_and_reset_state to handle
 *   the transition. The specific meaning of the state bits and the callees is unknown.
 * @end */
void __attribute__((noinline, noipa)) afs_dispatch_state_transition_2(void)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = afs_read_and_classify_two_samples();
  if (iVar2 == 0) {
    IO8(0x3c198) = IO8(0x3c198) & 0x78;
    afs_toggle_bit7_and_check_state();
  }
  else if (iVar2 == 4) {
    afs_toggle_bit7_and_check_state();
  }
  else if (iVar2 == 1) {
    bVar1 = IO8(0x3c198) & 0xf8 | 1;
    if (((IO8(0x3c198) & 0x80) == 0) || ((IO8(0x3ce62) & 2) != 0)) {
      IO8(0x3c198) = bVar1;
      afs_toggle_bit7_and_check_state();
    }
    else {
      IO8(0x3c198) = bVar1;
      afs_clear_flag_and_reset_state();
    }
  }
  else if (iVar2 == 2) {
    bVar1 = IO8(0x3c198) & 0xf8 | 3;
    if (((IO8(0x3c198) & 0x80) == 0) && ((IO8(0x3ce62) & 2) == 0)) {
      IO8(0x3c198) = bVar1;
      afs_toggle_bit7_and_check_state();
    }
    else {
      IO8(0x3ce62) = IO8(0x3ce62) & 0xfd;
      IO8(0x3c198) = bVar1;
      afs_clear_flag_and_reset_state();
    }
  }
  else if (iVar2 == 3) {
    IO8(0x3c198) = IO8(0x3c198) | 7;
    afs_clear_flag_and_reset_state();
  }
  else {
    afs_clear_flag_and_reset_state();
  }
  return;
}


/* @k10d read_and_classify_two_samples @ 0x000db4ac
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Reads two ae_values via average_four_reads, classifies each against three thresholds, and
 *   returns a status code.
 * summary:
 *   Toggles bit 6 of DAT_0003c193 and clears bit 7 if bit 7 was set. Calls
 *   toggle_bit7_and_check_state and a sequence of
 *   conditional_call_on_flag_bit2/FUN_000d5642 if bit 7 is clear. Reads a value into
 *   DAT_0003c19a, compares it to DAT_0003f508, DAT_0003f50b, and DAT_0003f509 to produce a
 *   1-3 classification. Repeats the read/classify after cc_busy_wait_on_mode_flag(0x14).
 *   Returns 4 if the two classifications differ, otherwise returns the classification
 *   value.
 * @end */
signed char __attribute__((noinline, noipa)) afs_read_and_classify_two_samples(void)

{
  uint uVar1;
  signed char cVar2;
  signed char cVar3;
  uint uVar4;
  
  if (((IO8(0x3c193) >> 7 ^ 0xff) & 1) == 0) {
    BITS8(0x3c193).b6 = 0;
  }
  else {
    BITS8(0x3c193).b6 = 1;
  }
  if ((BITS8(0x3c193).b7 == 0)) {
    afs_toggle_bit7_and_check_state();
    conditional_call_on_flag_bit2();
    cc_wait_for_mode_flag_and_toggle(1);
    conditional_call_on_flag_bit2();
    cc_wait_for_mode_flag_and_toggle(1);
    conditional_call_on_flag_bit2();
    cc_wait_for_mode_flag_and_toggle(1);
    conditional_call_on_flag_bit2();
    cc_wait_for_mode_flag_and_toggle(1);
  }
  write_masked_field_and_call_two_routines(0xf,2);
  conditional_call_on_flag_bit2();
  cc_wait_for_mode_flag_and_toggle(1);
  conditional_call_on_flag_bit2();
  IO8(0x3c19a) = afs_average_four_reads();
  uVar4 = (uint)IO8(0x3c19a);
  cVar2 = IO8(0x3f508) <= IO8(0x3c19a);
  if (IO8(0x3f50b) <= IO8(0x3c19a)) {
    cVar2 = '\x02';
  }
  if (IO8(0x3f509) <= IO8(0x3c19a)) {
    cVar2 = '\x03';
  }
  cc_busy_wait_on_mode_flag(0x14);
  IO8(0x3c19a) = afs_average_four_reads();
  uVar1 = (uint)IO8(0x3c19a);
  cVar3 = IO8(0x3f508) <= IO8(0x3c19a);
  if (IO8(0x3f50b) <= IO8(0x3c19a)) {
    cVar3 = '\x02';
  }
  if (IO8(0x3f509) <= IO8(0x3c19a)) {
    cVar3 = '\x03';
  }
  write_masked_field_and_call_two_routines(0xf,0);
  write_nibble_to_ram_region(4);
  if ((IO8(0x3c193) & 0x40) != 0) {
    afs_clear_flag_and_reset_state();
  }
  if (cVar2 != cVar3) {
    cVar2 = '\x04';
  }
  afs_map_byte_to_three_level_code();
  afs_select_entry_by_threshold((int)(uVar4 + uVar1) >> 1);
  return cVar2;
}


/* @k10d set_flag_bit3_clear_counter @ 0x000db5f4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears a byte at 0x3c199 and sets bit 3 of a byte at 0x3c198.
 * summary:
 *   The function performs two simple memory writes: it stores 0 into the global
 *   DAT_0003c199 and ORs the value 8 into DAT_0003c198. There are no callees, no MMIO
 *   operations, and no other side effects. The specific roles of these two adjacent bytes
 *   are not determinable from the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) afs_set_flag_bit3_clear_counter(void)

{
  IO8(0x3c199) = 0;
  BITS8(0x3c198).b3 = 1;
  return;
}


/* @k10d FUN_000db604 @ 0x000db604
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_process_status_and_clear_flag(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c000).b6 == 0)) {
    bVar1 = IO8(0x3f50a) << 4;
  }
  else {
    bVar1 = (IO8(0x3f50a) & 0xf) << 3;
  }
  if (((BITS8(0x3ce62).b1 == 0)) || ((IO8(0x3f50c) & 0xf) == 0)) {
    if (IO8(0x3c199) < (IO8(0x3f50a) & 0xf0)) {
      if ((bVar1 <= IO8(0x3c199)) && (((BITS8(0x3f50d).b1 != 0) || ((IO8(0x3c198) & 1) == 0)))) {
        BITS8(0x3c193).b4 = 1;
        BITS8(0x3c02f).b1 = 1;
      }
    }
    else {
      if ((IO8(0x3c198) & 1) == 0) {
        IO8(0x3c198) = IO8(0x3c198) | 0x10;
      }
      BITS8(0x3ce62).b1 = 0;
      afs_clear_flag_and_reset_state();
    }
  }
  else if ((byte)((IO8(0x3f50c) & 0xf) * '\x04') <= IO8(0x3c199)) {
    IO8(0x3ce62) = IO8(0x3ce62) & 0xfd | 4;
    if (((BITS8(0x3f50c).b6 != 0)) && ((BITS8(0x3c198).b1 == 0))) {
      BITS8(0x3c193).b4 = 1;
      BITS8(0x3c02f).b1 = 1;
    }
    afs_clear_flag_and_reset_state();
  }
  return;
}


/* @k10d average_four_reads @ 0x000db6a4
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Reads a value four times via write_two_byte_command_pair(2), sums them, and returns the
 *   8-bit average.
 * summary:
 *   The function calls write_two_byte_command_pair with argument 2 in a loop four times,
 *   accumulating the low 16 bits of each result. It then right-shifts the sum by 2
 *   (dividing by 4) and masks to 8 bits to return the average. The caller is
 *   read_and_classify_two_samples. The specific meaning of the argument 2 or the data
 *   source is not determinable from the provided pseudocode and unverified callee names.
 * @end */
uint __attribute__((noinline, noipa)) afs_average_four_reads(void)

{
  int iVar1;
  short sVar2;
  uint uVar3;
  
  uVar3 = 0;
  sVar2 = 0;
  do {
    iVar1 = write_two_byte_command_pair(2);
    uVar3 = uVar3 + iVar1 & 0xffff;
    sVar2 = sVar2 + 1;
  } while (sVar2 < 4);
  return (int)uVar3 >> 2 & 0xff;
}


/* @k10d clear_flag_and_reset_state @ 0x000db6cc
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Checks bit 7 of a global flag, clears it, resets several adjacent state bytes, and
 *   conditionally calls a handler.
 * summary:
 *   The function reads DAT_0003c193 and returns 1 if bit 7 is set, otherwise 0. It clears
 *   bit 7 of DAT_0003c193 and resets DAT_0000013a, DAT_0000013c, and DAT_0000013e to fixed
 *   ae_values. It masks DAT_0000000b with 0xfc and calls
 *   cc_check_flag_and_call_subroutine_b if the remaining value is negative. Finally, it
 *   clears DAT_0003c199 and calls pa_fn_0e7944.
 * @end */
uint32_t __attribute__((noinline, noipa)) afs_clear_flag_and_reset_state(void)

{
  byte bVar1;
  byte bVar2;
  undefined4 uVar3;
  bool bVar4;
  
  uVar3 = 1;
  if ((BITS8(0x3c193).b7 == 0)) {
    uVar3 = 0;
  }
  else {
    bVar1 = IO8(0x3c193) & 0x7f;
    BITS8(0xb).b0 = 0;
    BITS8(0xb).b1 = 0;
    IO16(0x13e) = 0x200;
    bVar2 = IO8(0x13e);
    IO8(0x13e) = bVar2 & 0x7f;
    IO16(0x13a) = 0x3c0;
    IO16(0x13c) = 0x2f;
    bVar4 = (signed char)IO8(0x3c193) < '\0';
    IO8(0x3c193) = bVar1;
    if (bVar4) {
      cc_check_flag_and_call_subroutine_b();
    }
  }
  bVar1 = IO8(0x3c193) & 0x7f;
  BITS8(0xb).b0 = 0;
  BITS8(0xb).b1 = 0;
  IO16(0x13e) = 0x200;
  bVar2 = IO8(0x13e);
  IO8(0x13e) = bVar2 & 0x7f;
  IO16(0x13a) = 0x3c0;
  IO16(0x13c) = 0x2f;
  bVar4 = (signed char)IO8(0x3c193) < '\0';
  IO8(0x3c193) = bVar1;
  if (bVar4) {
    cc_check_flag_and_call_subroutine_b();
  }
  IO8(0x3c199) = 0;
  pa_check_bit6_and_call_helper();
  return uVar3;
}


/* @k10d toggle_bit7_and_check_state @ 0x000db764
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Toggles bit 7 of DAT_0003c193, sets bit 1 of DAT_0000000b, and returns whether bit 7
 *   was previously clear.
 * summary:
 *   The function reads bit 7 of DAT_0003c193, calls call_e7714_with_arg_e, then sets bit 7
 *   in DAT_0003c193. It also sets bit 1 of DAT_0000000b and clears DAT_000013e. If the sign
 *   bit of DAT_0003c193 is set (negative), it calls cc_check_two_bit_condition. Returns true
 *   if bit 7 was originally 0.
 * @end */
bool __attribute__((noinline, noipa)) afs_toggle_bit7_and_check_state(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  bool bVar4;
  
  bVar2 = IO8(0x3c193) & 0x80;
  call_e7714_with_arg_e();
  bVar1 = IO8(0x3c193) | 0x80;
  BITS8(0xb).b0 = 0;
  bVar3 = IO8(0xb);
  IO8(0xb) = bVar3 | 2;
  IO16(0x13e) = 0xc000;
  bVar4 = -1 < (signed char)IO8(0x3c193);
  IO8(0x3c193) = bVar1;
  if (bVar4) {
    cc_check_two_bit_condition();
  }
  return bVar2 == 0;
}


/* @k10d set_flag_and_call_helper_000db7a8 @ 0x000db7a8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets bit 5 of DAT_0003c198 while clearing bits 2 and 6, then calls
 *   clear_flag_and_reset_state.
 * summary:
 *   The function performs a bitwise operation on the global DAT_0003c198, masking with 0x77
 *   and ORing with 0x20. It then invokes the single callee clear_flag_and_reset_state. The
 *   role of DAT_0003c198 is not determinable from the provided pseudocode or brief.
 * @end */
uint32_t __attribute__((noinline, noipa)) afs_set_flag_and_call_helper(void)

{
  undefined4 uVar1;
  
  IO8(0x3c198) = IO8(0x3c198) & 0x77 | 0x20;
  uVar1 = afs_clear_flag_and_reset_state();
  return uVar1;
}


/* @k10d set_flag_and_call_helper_000db7ba @ 0x000db7ba
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Conditionally sets bit 7 of DAT_0003c198, forces bit 5, clears bit 2, and calls
 *   clear_flag_and_reset_state.
 * summary:
 *   The function checks if bit 7 of DAT_0003c193 and bit 5 of DAT_0003c198 are clear. If
 *   so, it sets bit 7 of DAT_0003c198. It then unconditionally sets bit 5 and clears bit 2
 *   of DAT_0003c198. Finally, it calls clear_flag_and_reset_state. The specific roles of
 *   the data globals and the callee are not determinable from the provided context.
 * @end */
uint32_t __attribute__((noinline, noipa)) afs_set_flag_and_call_helper_1(void)

{
  undefined4 uVar1;
  
  if (((BITS8(0x3c193).b7 == 0)) && ((BITS8(0x3c198).b5 == 0))) {
    BITS8(0x3c198).b7 = 1;
  }
  IO8(0x3c198) = IO8(0x3c198) & 0xf7 | 0x20;
  uVar1 = afs_clear_flag_and_reset_state();
  return uVar1;
}


/* @k10d clear_bit7_and_call_helper @ 0x000db7d8
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 7 of DAT_0003c198 and then calls check_flag_and_call_helper_000db7e6.
 * summary:
 *   The function performs a bitwise AND with 0x7f on the global DAT_0003c198, effectively
 *   clearing its most significant bit (bit 7). It then unconditionally calls the adjacent
 *   function check_flag_and_call_helper_000db7e6. The role of DAT_0003c198 and
 *   check_flag_and_call_helper_000db7e6 is not determinable from the provided context.
 * @end */
uint32_t __attribute__((noinline, noipa)) afs_clear_bit7_and_call_helper(void)

{
  undefined4 uVar1;
  
  BITS8(0x3c198).b7 = 0;
  uVar1 = afs_check_flag_and_call_helper();
  return uVar1;
}


/* @k10d check_flag_and_call_helper_000db7e6 @ 0x000db7e6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns 0 if bit 7 of DAT_0003c193 is clear, otherwise sets bit 5 of DAT_0003c198 and
 *   returns the result of clear_flag_and_reset_state.
 * summary:
 *   The function tests bit 7 of the global byte at DAT_0003c193. If the bit is not set, it
 *   returns 0. If the bit is set, it modifies DAT_0003c198 by clearing bit 3 and setting
 *   bit 5 (mask 0xf7, OR 0x20), then calls clear_flag_and_reset_state and returns its
 *   result. The roles of the two global variables and the callee are not determinable from
 *   the provided information.
 * @end */
uint32_t __attribute__((noinline, noipa)) afs_check_flag_and_call_helper(void)

{
  undefined4 uVar1;
  
  if ((BITS8(0x3c193).b7 == 0)) {
    uVar1 = 0;
  }
  else {
    IO8(0x3c198) = IO8(0x3c198) & 0xf7 | 0x20;
    uVar1 = afs_clear_flag_and_reset_state();
  }
  return uVar1;
}


/* @k10d FUN_000db802 @ 0x000db802
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) afs_clear_flag_and_set_status_bits(void)

{
  undefined4 uVar1;
  
  IO8(0x3c198) = 0;
  IO8(0x3c193) = IO8(0x3c193) & 0xcf;
  uVar1 = afs_clear_flag_and_reset_state();
  return uVar1;
}


/* @k10d repeat_two_byte_sequence_ten_times @ 0x000db81a
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Loops ten times calling two helper functions with fixed arguments in a specific order.
 * summary:
 *   The function executes a do-while loop that iterates 10 times (bVar1 from 1 to 0xb). In
 *   each iteration it calls write_masked_field_and_call_two_routines with arguments 0x1b
 *   and 0x40, then busy_wait_on_mode_flag with argument 4, then
 *   write_masked_field_and_call_two_routines with arguments 0x1b and 0, and finally
 *   FUN_000d5642 with argument 2. The callees are not named, so the specific hardware or
 *   protocol operation is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) afs_repeat_two_byte_sequence_ten_times(void)

{
  byte bVar1;
  
  bVar1 = 1;
  do {
    write_masked_field_and_call_two_routines(0x1b,0x40);
    cc_busy_wait_on_mode_flag(4);
    write_masked_field_and_call_two_routines(0x1b,0);
    cc_wait_for_mode_flag_and_toggle(2);
    bVar1 = bVar1 + 1;
  } while (bVar1 < 0xb);
  return;
}


/* @k10d map_byte_to_three_level_code @ 0x000db852
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Selects a byte from two globals and writes a 0-2 level code to DAT_0003c19e.
 * summary:
 *   Checks bit 4 of DAT_0003c003; if clear, sets DAT_0003c19e to 0. Otherwise selects a
 *   byte from DAT_0003c062 or DAT_0003c063 (based on DAT_0003c060 == 3) and maps it to 2
 *   (<0x89), 1 (<0x9f), or 0. No callees; pure state update of DAT_0003c19e.
 * @end */
void __attribute__((noinline, noipa)) afs_map_byte_to_three_level_code(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c003).b4 == 0)) {
    IO8(0x3c19e) = 0;
  }
  else {
    bVar1 = IO8(0x3c062);
    if (IO8(0x3c060) == '\x03') {
      bVar1 = IO8(0x3c063);
    }
    if (bVar1 < 0x89) {
      IO8(0x3c19e) = 2;
    }
    else if (bVar1 < 0x9f) {
      IO8(0x3c19e) = 1;
    }
    else {
      IO8(0x3c19e) = 0;
    }
  }
  return;
}


/* @k10d select_entry_by_threshold_000db89a @ 0x000db89a
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Selects one of eight data pairs based on comparing a threshold against six byte ae_values.
 * summary:
 *   The function uses the value in DAT_0003c19e as an index into a series of byte arrays
 *   starting at 0x000fc347. It performs a nested series of comparisons between param_1 and
 *   these indexed bytes. Depending on which comparison fails first, it writes a specific
 *   16-bit value from an array at 0x000fc308 (indexed by DAT_0003c19e * 0xe) to
 *   DAT_0000013a and a byte from an array at 0x000fc332 (indexed by DAT_0003c19e * 7) to
 *   DAT_0000013c. The logic effectively selects one of eight possible pairs of ae_values based
 *   on the magnitude of param_1 relative to the indexed bytes.
 * @end */
void __attribute__((noinline, noipa)) afs_select_entry_by_threshold(int param_1)

{
  int iVar1;
  
  iVar1 = (uint)IO8(0x3c19e) * 6;
  if ((int)(uint)(byte)((uint8_t *)&DAT_000fc347)[iVar1] < param_1) {
    if ((int)(uint)(byte)((uint8_t *)&DAT_000fc348)[iVar1] < param_1) {
      if ((int)(uint)(byte)((uint8_t *)&DAT_000fc349)[iVar1] < param_1) {
        if ((int)(uint)(byte)((uint8_t *)&DAT_000fc34a)[iVar1] < param_1) {
          if ((int)(uint)(byte)((uint8_t *)&DAT_000fc34b)[iVar1] < param_1) {
            if ((int)(uint)(byte)((uint8_t *)&DAT_000fc34c)[iVar1] < param_1) {
              IO16(0x13a) = *(const ushort *)(0xfc314 + (uint)IO8(0x3c19e) * 0xe);
              IO16(0x13c) = (ushort)(byte)((volatile uint8_t *)&DAT_000fc338)[(uint)IO8(0x3c19e) * 7];
            }
            else {
              IO16(0x13a) = *(const ushort *)(0xfc312 + (uint)IO8(0x3c19e) * 0xe);
              IO16(0x13c) = (ushort)(byte)((volatile uint8_t *)&DAT_000fc337)[(uint)IO8(0x3c19e) * 7];
            }
          }
          else {
            IO16(0x13a) = *(const ushort *)(0xfc310 + (uint)IO8(0x3c19e) * 0xe);
            IO16(0x13c) = (ushort)(byte)((volatile uint8_t *)&DAT_000fc336)[(uint)IO8(0x3c19e) * 7];
          }
        }
        else {
          IO16(0x13a) = *(const ushort *)(0xfc30e + (uint)IO8(0x3c19e) * 0xe);
          IO16(0x13c) = (ushort)(byte)((volatile uint8_t *)&DAT_000fc335)[(uint)IO8(0x3c19e) * 7];
        }
      }
      else {
        IO16(0x13a) = *(const ushort *)(0xfc30c + (uint)IO8(0x3c19e) * 0xe);
        IO16(0x13c) = (ushort)(byte)((volatile uint8_t *)&DAT_000fc334)[(uint)IO8(0x3c19e) * 7];
      }
    }
    else {
      IO16(0x13a) = *(const ushort *)(0xfc30a + (uint)IO8(0x3c19e) * 0xe);
      IO16(0x13c) = (ushort)(byte)((volatile uint8_t *)&DAT_000fc333)[(uint)IO8(0x3c19e) * 7];
    }
  }
  else {
    IO16(0x13a) = *(const ushort *)(0xfc308 + (uint)IO8(0x3c19e) * 0xe);
    IO16(0x13c) = (ushort)(byte)((uint8_t *)&DAT_000fc332)[(uint)IO8(0x3c19e) * 7];
  }
  return;
}


/* @k10d FUN_000dba0a @ 0x000dba0a
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_poll_average_and_transform_blocks(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c036).b0 == 0)) {
    BITS8(0x1).b6 = 0;
    BITS8(0x401).b6 = 1;
    BITS8(0x6).b6 = 0;
    cc_wait_for_mode_flag_and_toggle(500);
    cc_poll_and_average_status_bytes();
    ae_quantize_four_sample_deltas(0x3c500,(int)&DAT_0003c520,0x3c530);
    ae_transform_four_byte_blocks((int)&DAT_0003c520,0x3c550);
    afs_poll_until_flag_or_timeout();
    cc_wait_for_mode_flag_and_toggle(3000);
    afs_configure_seven_control_registers();
    ae_quantize_four_sample_deltas((int)&DAT_0003c640,0x3c660,0x3c670);
    ae_transform_four_byte_blocks(0x3c660,0x3c6a0);
    bVar1 = IO8(0x6);
    IO8(0x6) = bVar1 | 0x40;
  }
  return;
}


/* @k10d poll_until_flag_or_timeout @ 0x000dba96
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Polls a status flag via a helper function up to 8000 times, returning success if the
 *   flag is set.
 * summary:
 *   Checks a bit in DAT_0003c036; if clear, initializes DAT_0003c198 and loops calling
 *   update_state_flag_and_dispatch_000db35a and cc_wait_for_mode_flag_and_toggle(1) up to 8000 times. Exits
 *   early if bit 2 of DAT_0003c198 is set, returning 0 (failure) in that case, or 1
 *   (success) if the loop completes. Also clears bits 0-1 of DAT_0000000b and sets specific
 *   ae_values in DAT_0000013a-c.
 * @end */
uint32_t __attribute__((noinline, noipa)) afs_poll_until_flag_or_timeout(void)

{
  byte bVar1;
  ushort uVar2;
  undefined4 uVar3;
  
  uVar3 = 1;
  uVar2 = 0;
  if ((BITS8(0x3c036).b0 == 0)) {
    IO8(0x3c198) = 0;
    do {
      afs_update_state_flag_and_dispatch();
      if ((BITS8(0x3c198).b2 != 0)) {
        uVar3 = 0;
        break;
      }
      cc_wait_for_mode_flag_and_toggle(1);
      uVar2 = uVar2 + 1;
    } while (uVar2 < 8000);
    BITS8(0xb).b0 = 0;
    BITS8(0xb).b1 = 0;
    IO16(0x13e) = 0x200;
    bVar1 = IO8(0x13e);
    IO8(0x13e) = bVar1 & 0x7f;
    IO16(0x13a) = 0x3c0;
    IO16(0x13c) = 0x2f;
  }
  return uVar3;
}


/* @k10d clear_state_block @ 0x000dbb00
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Zeroes a group of global variables and sets one to 1.
 * summary:
 *   The function writes zero to eight global variables (DAT_0003c820 through DAT_0003c888)
 *   and sets DAT_0003c884 to 1. It has no callees and no arguments. The specific role of
 *   these globals is not determinable from the pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) afs_clear_state_block(void)

{
  IO32(0x3c820) = 0;
  IO32(0x3c824) = 0;
  IO32(0x3c840) = 0;
  IO32(0x3c848) = 0;
  IO32(0x3c844) = 0;
  IO32(0x3c84c) = 0;
  IO16(0x3c80a) = 0;
  IO16(0x3c886) = 0;
  IO16(0x3c888) = 0;
  IO16(0x3c884) = 1;
  return;
}


/* @k10d clear_six_word_globals_000dbb52 @ 0x000dbb52
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets six 32-bit globals at 0x0003c850-0x0003c898 to zero.
 * summary:
 *   The function writes zero to six consecutive 32-bit data words: 0x0003c850, 0x0003c854,
 *   0x0003c858, 0x0003c85c, 0x0003c894, and 0x0003c898. It has no arguments, no return
 *   value, and no callees. The role of these globals is not determinable from the
 *   pseudocode alone.
 * @end */
void __attribute__((noinline, noipa)) afs_clear_six_word_globals(void)

{
  IO32(0x3c850) = 0;
  IO32(0x3c858) = 0;
  IO32(0x3c854) = 0;
  IO32(0x3c85c) = 0;
  IO32(0x3c894) = 0;
  IO32(0x3c898) = 0;
  return;
}


/* @k10d clear_tenth_global_words @ 0x000dbb84
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Sets ten specific global 32-bit words to zero.
 * summary:
 *   The function writes the value 0 to six consecutive globals starting at 0x0003c868 and
 *   three consecutive globals starting at 0x0003f570. It has no arguments, no return value,
 *   and no callees. The role of these specific globals is not determinable from the
 *   provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) afs_clear_tenth_global_words(void)

{
  IO32(0x3c868) = 0;
  IO32(0x3c86c) = 0;
  IO32(0x3c870) = 0;
  IO32(0x3c874) = 0;
  IO32(0x3c878) = 0;
  IO32(0x3c87c) = 0;
  IO32(0x3f570) = 0;
  IO32(0x3f574) = 0;
  IO32(0x3f578) = 0;
  return;
}


/* @k10d clear_seven_byte_block @ 0x000dbbce
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Masks the high byte of DAT_0003c805 and zeroes a contiguous 7-byte region at
 *   0x0003c88a.
 * summary:
 *   The function performs a bitwise AND of DAT_0003c805 with 0xc0, preserving only the top
 *   two bits. It then sets DAT_0003c88a through DAT_0003c892 to zero. No other memory
 *   locations are modified and no functions are called.
 * @end */
void __attribute__((noinline, noipa)) afs_clear_seven_byte_block(void)

{
  IO8(0x3c805) = IO8(0x3c805) & 0xc0;
  IO8(0x3c88a) = 0;
  IO8(0x3c88b) = 0;
  IO8(0x3c88c) = 0;
  IO8(0x3c88d) = 0;
  IO16(0x3c890) = 0;
  IO16(0x3c892) = 0;
  return;
}


/* @k10d FUN_000dbc14 @ 0x000dbc14
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) afs_update_pid_loops_and_store(void)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  
  sVar2 = IO16(0x3c812);
  sVar1 = IO16(0x3c810);
  if (1 < IO16(0x3c884)) {
    IO16(0x3c810) = (short)(((int)IO16(0x3c810) + (int)IO16(0x3c886)) / 2);
    IO16(0x3c812) = (short)(((int)IO16(0x3c812) + (int)IO16(0x3c888)) / 2);
    uVar3 = 1;
    if (1 < IO16(0x3c884)) {
      do {
        afs_update_two_axis_pid_loops();
        uVar3 = uVar3 + 1;
      } while (uVar3 < IO16(0x3c884));
    }
  }
  IO16(0x3c810) = sVar1;
  IO16(0x3c812) = sVar2;
  afs_update_two_axis_pid_loops();
  IO16(0x3c886) = IO16(0x3c810);
  IO16(0x3c888) = IO16(0x3c812);
  return;
}


/* @k10d update_two_axis_pid_loops @ 0x000dbca6
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Executes a two-axis PID control step, updating integrator states and output limits
 *   based on error inputs.
 * summary:
 *   The function manages a state machine (DAT_0003c80a) that initializes or steps through a
 *   control sequence. It processes two independent axes (DAT_0003c810 and DAT_0003c812),
 *   calculating error terms relative to targets (DAT_0003f5d8/da). It applies gain scaling
 *   (DAT_0003c838) and updates integrator accumulators (DAT_0003c844/4c) with clamping to
 *   the range [-0x200, 0x1ff]. The caller FUN_000dbc14 likely invokes this periodically for
 *   stabilization or positioning.
 * @end */
void __attribute__((noinline, noipa)) afs_update_two_axis_pid_loops(void)

{
  int iVar1;
  int iVar2;
  
  if (IO16(0x3c80a) < 2) {
    IO16(0x3c80a) = IO16(0x3c80a) + 1;
    IO8(0x3f594) = IO8(0x3f594) & 0xfc;
    IO16(0x3f554) = 0;
    IO16(0x3f556) = 0;
  }
  else {
    if (IO16(0x3c80a) <= IO16(0x3f394)) {
      if (IO16(0x3c80a) < IO16(0x3f390)) {
        IO32(0x3c838) = (int)IO16(0x3f396);
        IO32(0x3c83c) = (int)IO16(0x3f396);
      }
      if (IO16(0x3c80a) == IO16(0x3f390)) {
        IO32(0x3c838) = (int)IO16(0x3f398);
      }
      if (IO16(0x3c80a) == IO16(0x3f392)) {
        IO32(0x3c838) = (int)IO16(0x3f39a);
      }
      if (IO16(0x3c80a) == IO16(0x3f394)) {
        if (IO8(0x3c564) < 0x55) {
          IO32(0x3c838) = (int)IO16(0x3f39c) << 1;
        }
        else {
          IO32(0x3c838) = (int)IO16(0x3f39c);
        }
      }
      IO16(0x3c80a) = IO16(0x3c80a) + 1;
    }
    if ((((BITS8(0x3f594).b0 == 0)) && (IO16(0x3c810) < 0x200)) && (-0x201 < IO16(0x3c810))) {
      BITS8(0x3f594).b0 = 1;
    }
    if ((((BITS8(0x3f594).b1 == 0)) && (IO16(0x3c812) < 0x200)) && (-0x201 < IO16(0x3c812))) {
      BITS8(0x3f594).b1 = 1;
    }
    if ((IO8(0x3c80f) & 0x10) == 0) {
      if ((IO8(0x3c80f) & 0x20) == 0) {
        IO16(0x3f5d8) = IO16(0x3c810);
        IO16(0x3f5da) = IO16(0x3c812);
      }
      else {
        IO16(0x3c810) = divide_two_integers((int)IO16(0x3c810) - (int)IO16(0x3f5d8),4);
        IO16(0x3c812) = divide_two_integers((int)IO16(0x3c812) - (int)IO16(0x3f5da),4);
        IO16(0x3f560) = 1;
        if (IO8(0x3f562) < '\x01') {
          IO16(0x3f560) = 2;
        }
        IO16(0x3c810) = divide_two_integers((int)IO16(0x3c810),IO16(0x3f560));
        IO16(0x3c812) = divide_two_integers((int)IO16(0x3c812),(int)IO16(0x3f560));
        IO16(0x3c810) = IO16(0x3f5d8) + IO16(0x3c810);
        IO16(0x3c812) = IO16(0x3f5da) + IO16(0x3c812);
      }
    }
    else {
      iVar2 = (int)IO16(0x3c810);
      iVar1 = (int)IO16(0x3f5d8);
      IO16(0x3c810) = divide_two_integers(iVar2 - iVar1,4);
      IO16(0x3c810) = (short)((iVar2 - iVar1) / 2) + IO16(0x3c810);
      iVar2 = (int)IO16(0x3c812);
      iVar1 = (int)IO16(0x3f5da);
      IO16(0x3c812) = divide_two_integers(iVar2 - iVar1,4);
      IO16(0x3c812) = (short)((iVar2 - iVar1) / 2) + IO16(0x3c812);
      IO16(0x3f560) = 1;
      IO16(0x3c810) = divide_two_integers((int)IO16(0x3c810),1);
      IO16(0x3c812) = divide_two_integers((int)IO16(0x3c812),(int)IO16(0x3f560));
      IO16(0x3c810) = IO16(0x3f5d8) + IO16(0x3c810);
      IO16(0x3c812) = IO16(0x3f5da) + IO16(0x3c812);
    }
    if ((BITS8(0x3f594).b0 != 0)) {
      if (0x1ff < IO16(0x3c810)) {
        IO16(0x3c810) = 0x1ff;
      }
      if ((short)(short)IO16(0x3c810) < -512) {
        IO16(0x3c810) = -0x200;
      }
      if (((BITS8(0x3f362).b5 == 0)) || ((BITS8(0x3c804).b2 == 0))) {
        IO32(0x3c840) = divide_two_integers(IO32(0x3c844),IO32(0x3c838));
        IO32(0x3c820) = IO16(0x3c810) * 0x100 - IO32(0x3c840);
        IO32(0x3c844) = IO32(0x3c844) + IO32(0x3c820);
        IO16(0x3f554) = IO16(0x3c810);
      }
      else {
        IO16(0x3f554) = (short)(((int)IO16(0x3f554) + (int)IO16(0x3c810)) / 2);
        IO32(0x3c840) = divide_two_integers(IO32(0x3c844),IO32(0x3c838));
        IO32(0x3c820) = IO16(0x3f554) * 0x100 - IO32(0x3c840);
        IO32(0x3c844) = IO32(0x3c844) + IO32(0x3c820);
      }
    }
    if ((BITS8(0x3f594).b1 != 0)) {
      if (0x1ff < IO16(0x3c812)) {
        IO16(0x3c812) = 0x1ff;
      }
      if ((short)(short)IO16(0x3c812) < -512) {
        IO16(0x3c812) = -0x200;
      }
      if (((BITS8(0x3f362).b5 == 0)) || ((BITS8(0x3c804).b2 == 0))) {
        IO32(0x3c848) = divide_two_integers(IO32(0x3c84c),IO32(0x3c838));
        IO32(0x3c824) = IO16(0x3c812) * 0x100 - IO32(0x3c848);
        IO32(0x3c84c) = IO32(0x3c84c) + IO32(0x3c824);
        IO16(0x3f556) = IO16(0x3c812);
      }
      else {
        IO16(0x3f556) = (short)(((int)IO16(0x3f556) + (int)IO16(0x3c812)) / 2);
        IO32(0x3c848) = divide_two_integers(IO32(0x3c84c),IO32(0x3c838));
        IO32(0x3c824) = IO16(0x3f556) * 0x100 - IO32(0x3c848);
        IO32(0x3c84c) = IO32(0x3c84c) + IO32(0x3c824);
      }
    }
  }
  return;
}

