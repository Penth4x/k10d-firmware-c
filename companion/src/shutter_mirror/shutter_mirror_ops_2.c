/* shutter_mirror_ops_2.c - Companion Shutter/Mirror Part 2 (0xcbf3e..0xcc996)
 * Consolidated from 25 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (sm_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d poll_four_word_sequence @ 0x000cbf3e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Writes four 16-bit values to an unknown global and polls a status flag in a nested
 *   loop.
 * summary:
 *   The function checks bit 1 of DAT_0003c391 and bit 3 of DAT_0003c33b to gate its
 *   behavior. If active, it sets bit 1 of DAT_0003ce80 and iterates over four 16-bit
 *   constants (0xb80, 0xf0, 0x2880, 0x72ee), writing each to _DAT_0003c404 and calling
 *   dispatch_pending_event_flags_000d71a6, or calling call_subroutine_with_mode_delay up to
 *   50 times per word if the flag clears. It then toggles bit 1 of DAT_0003ce80 around a
 *   final call to call_subroutine_with_mode_delay. The specific hardware or protocol role
 *   is not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) sm_poll_four_word_sequence(void)

{
  int iVar1;
  int iVar2;
  undefined4 local_28 [4];
  
  if ((BITS8(0x3c391).b1 == 0)) {
    IO8(0x3ce80) = IO8(0x3ce80) & 0xfd;
  }
  else {
    if ((IO8(0x3c33b) & 8) != 0) {
      BITS8(0x3ce80).b1 = 1;
      local_28[0] = 0xb80;
      local_28[1] = 0xf0;
      local_28[2] = 0x2880;
      local_28[3] = 0x72ee;
      iVar2 = 0;
      do {
        iVar1 = 0;
        do {
          if ((IO8(0x3c33b) & 8) != 0) {
            IO16(0x3c404) = (undefined2)*(undefined4 *)((int)local_28 + iVar2);
            dispatch_pending_event_flags_000d71a6();
            break;
          }
          cc_call_subroutine_with_mode_delay();
          iVar1 = iVar1 + 1;
        } while (iVar1 < 0x32);
        iVar2 = iVar2 + 4;
      } while (iVar2 < 0x10);
    }
    if ((IO8(0x3ce80) & 2) != 0) {
      IO8(0x3ce80) = IO8(0x3ce80) & 0xfd;
      cc_call_subroutine_with_mode_delay();
      BITS8(0x3ce80).b1 = 1;
    }
  }
  return;
}

/* @k10d update_state_flags_and_offset @ 0x000cc2a0
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Updates a set of global state flags and a computed offset value based on bit tests of
 *   control registers.
 * summary:
 *   The function checks bit 6 of DAT_0003c128. If clear, it sets DAT_0000005e to 0x92, sets
 *   bits 2 and 3 of DAT_000000d2, and sets bit 0 of DAT_0000005f. It also clears bit 3 of
 *   DAT_000000d0 and sets bit 2 of DAT_0003ce08. Under specific conditions involving
 *   DAT_0003ce06, DAT_0003ce04, and DAT_0003f280, it calculates a value using
 *   unsigned_divide and updates DAT_0003ce20. Finally, it sets _DAT_00000058 to 0xffff.
 * @end */
void __attribute__((noinline, noipa)) sm_update_state_flags_and_offset(uint16_t param_1)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  signed char cVar4;
  
  if ((BITS8(0x3c128).b6 == 0)) {
    IO16(0x5e) = 0xc92;
    IO16(0x58) = param_1;
    bVar1 = IO8(0xd2);
    IO8(0xd2) = bVar1 | 0xc;
    if ((BITS8(0x3ce06).b2 == 0)) {
      if ((BITS8(0x3ce04).b2 == 0)) {
        IO16(0x3ce22) = 0;
        IO8(0x3ce20) = IO8(0x3f2cd);
        if ((((BITS8(0x3f280).b2 != 0)) &&
            (uVar2 = (IO8(0x3f2ca) & 0xf0) * 2, IO16(0x3cc6a) <= uVar2 && uVar2 - IO16(0x3cc6a) != 0
            )) && (iVar3 = uVar2 - ((uint)IO16(0x3cc6a) + (uint)IO16(0x3ce2c)), -1 < iVar3)) {
          cVar4 = unsigned_divide(iVar3,IO8(0x3f2ca) & 0xf);
          IO8(0x3ce20) = IO8(0x3f2cd) - cVar4;
        }
      }
      bVar1 = IO8(0xd0);
      IO8(0xd0) = bVar1 & 0xdf;
      BITS8(0x3ce08).b2 = 1;
    }
    bVar1 = IO8(0x5f);
    IO8(0x5f) = bVar1 | 1;
    IO16(0x58) = 0xffff;
  }
  return;
}

/* @k10d update_state_counters @ 0x000cc346
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Increments internal counters and shifts a state byte based on flags in a local data
 *   block.
 * summary:
 *   The function iterates up to three times, reading a byte from an array at 0x0003f2ce. It
 *   checks a flag at 0x0003ce01 and increments a counter at 0x0003ce04 if set. It also
 *   increments a counter at 0x0003ce03 and left-shifts a byte at 0x0003ce24 if specific
 *   conditions are met. No external calls are made.
 * @end */
int __attribute__((noinline, noipa)) sm_update_state_counters_1(void)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = 0;
  bVar1 = IO8(0x3ce20);
  while( true ) {
    if (bVar1 <= IO16(0x3ce32)) {
      return iVar2;
    }
    if ((BITS8(0x3ce01).b4 != 0)) {
      IO8(0x3ce04) = IO8(0x3ce04) + 1;
    }
    if ((((BITS8(0x3ce04).b1 == 0)) || (IO16(0x3ce2c) < bVar1)) &&
       (IO8(0x3ce03) = IO8(0x3ce03) + 1, (BITS8(0x3ce03).b1 != 0))) {
      IO16(0x3ce24) = IO16(0x3ce24) << 1;
    }
    if (iVar2 + 1 == 3) break;
    bVar1 = ((volatile uint8_t *)&DAT_0003f2ce)[iVar2];
    iVar2 = iVar2 + 1;
  }
  return 3;
}

/* @k10d check_condition_flag @ 0x000cc3aa
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Returns 1 if a specific combination of bit flags in DAT_0003ce01 and DAT_0003ce05 is
 *   met, otherwise 0.
 * summary:
 *   The function evaluates a complex boolean condition involving bits 0 and 4 of
 *   DAT_0003ce01, bit 0 of DAT_0003ce05, and the value of _DAT_0003ce38. If the initial
 *   condition is true, it checks bit 6 of DAT_0003c128. If that bit is clear, it compares
 *   the sum of DAT_0003ce20 and _DAT_0003f47c against _DAT_0000005a. If bit 6 is set, it
 *   calls check_byte_flag_condition(0). The result is returned in r4.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_check_condition_flag(void)

{
  ushort uVar1;
  undefined4 uVar2;
  
  uVar2 = 0;
  if ((((BITS8(0x3ce01).b0 != 0)) && ((BITS8(0x3ce01).b4 == 0))) &&
     (((BITS8(0x3ce05).b0 == 0) || (IO16(0x3ce38) == 0)))) {
    if ((BITS8(0x3c128).b6 == 0)) {
      uVar1 = IO16(0x5a);
      if ((uint)IO8(0x3ce20) + (uint)IO16(0x3f47c) <= (uint)uVar1) {
        uVar2 = 1;
      }
    }
    else {
      uVar2 = check_byte_flag_condition(0);
    }
  }
  return uVar2;
}

/* @k10d FUN_000cc3f8 @ 0x000cc3f8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_check_condition_and_dispatch(void)

{
  ushort uVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if ((BITS8(0x3c128).b6 == 0)) {
    uVar1 = IO16(0x5a);
    if ((uVar1 < IO8(0x3ce20)) || ((IO8(0x3ce01) & 0x10) != 0)) {
      if ((BITS8(0x3ce03).b2 == 0)) {
        iVar2 = sm_update_state_counters_1();
        if (iVar2 == 0) {
          if ((IO8(0x3ce01) & 0x10) != 0) {
            return 7;
          }
          sm_clear_flag_and_call_helpers();
        }
        sm_write_hw_ports_and_update_flags();
      }
      if ((((IO8(0x3ce06) & 4) == 0) || ((BITS8(0x3f280).b4 == 0))) ||
         (uVar1 = IO16(0x5a), uVar1 < IO8(0x3f2d0))) {
        uVar3 = 7;
      }
      else if ((BITS8(0x3ce03).b7 == 0)) {
        uVar3 = 6;
      }
    }
    else if (((IO8(0x3ce06) & 4) == 0) && ((IO8(0x3ce06) & 8) == 0)) {
      sm_dispatch_on_status_byte();
      uVar3 = 6;
    }
    else {
      uVar1 = IO16(0x5a);
      if (uVar1 < (ushort)((ushort)IO8(0x3ce20) + (ushort)IO8(0x3f47b))) {
        uVar3 = 6;
      }
      else {
        sm_dispatch_on_status_byte();
      }
    }
  }
  else {
    uVar3 = check_status_and_return_code();
  }
  return uVar3;
}

/* @k10d reset_two_word_state @ 0x000cc4a2
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Clears two 16-bit state words to 0xffff and one byte to 0, then calls two helper
 *   functions.
 * summary:
 *   The function writes 0 to _DAT_0003cef4, sets _DAT_0003ce32 and _DAT_0003cc6a to 0xffff,
 *   then calls update_state_flags_and_offset with argument 0xffff and FUN_000cc4cc. The
 *   roles of the DAT globals and the two callees are not established, so the broader
 *   subsystem context is unknown.
 * @end */
void __attribute__((noinline, noipa)) sm_reset_two_word_state(void)

{
  IO16(0x3cef4) = 0;
  IO16(0x3ce32) = 0xffff;
  IO16(0x3cc6a) = 0xffff;
  sm_update_state_flags_and_offset(0xffff);
  sm_update_counter_and_flags();
  return;
}

/* @k10d FUN_000cc4cc @ 0x000cc4cc
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_update_counter_and_flags(void)

{
  sm_compute_position_delta(IO16(0x3cc6a));
  sm_clear_bits_and_shift_global();
  IO8(0x3ce02) = IO8(0x3ce02) & 0x8f;
  if ((BITS8(0x3cb80).b0 != 0)) {
    IO8(0x3ce02) = IO8(0x3ce02) | 0x40;
  }
  sm_set_status_flag_and_notify(IO8(0x3ce02) & 0xc ^ 4);
  return;
}

/* @k10d call_with_shifted_dat_bit @ 0x000cc500
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Extracts bits 5-6 of DAT_0003ce02 and passes the result to set_status_flag_and_notify.
 * summary:
 *   The function reads the global DAT_0003ce02, masks out the lower 5 bits, and shifts
 *   right by 5 to isolate a 2-bit field. This value is passed as the sole argument to
 *   set_status_flag_and_notify. No other side effects or memory writes are visible in this
 *   function.
 * @end */
void __attribute__((noinline, noipa)) sm_call_with_shifted_dat_bit(void)

{
  sm_set_status_flag_and_notify((IO8(0x3ce02) & 0x3f) >> 5);
  return;
}

/* @k10d set_status_flag_and_notify @ 0x000cc512
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Sets a bit in a status word based on the input parameter and calls a notification
 *   routine.
 * summary:
 *   The function checks if param_1 is zero. If zero, it sets bit 4 (0x10) in DAT_0003ce02;
 *   otherwise, it sets bit 5 (0x20). It then calls update_flag_bits_based_on_param and
 *   modifies DAT_0003ce01 by clearing the lower 3 bits and setting bit 0. The specific
 *   roles of the data globals and the callee are not determinable from the provided
 *   context.
 * @end */
void __attribute__((noinline, noipa)) sm_set_status_flag_and_notify(int param_1)

{
  if (param_1 == 0) {
    BITS8(0x3ce02).b4 = 1;
  }
  else {
    BITS8(0x3ce02).b5 = 1;
  }
  sm_update_flag_bits_based_on_param(__frv_reg_unset(4));
  IO8(0x3ce01) = IO8(0x3ce01) & 0xf8 | 1;
  return;
}

/* @k10d update_flag_bits_based_on_param @ 0x000cc53e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally sets or clears specific bits in two global byte variables based on
 *   param_1 and a status flag.
 * summary:
 *   The function first calls process_status_update with a bit from DAT_0003cb80. If the
 *   result is zero, it checks bit 6 (0x40) of DAT_0003c101 against param_1. If they match
 *   (both 0 or both non-zero), it clears bits 3 and 4 of DAT_0000000f and sets bit 3 (value
 *   8) in DAT_00000005. Otherwise, it clears the same bits in DAT_0000000f and sets bit 4
 *   (value 0x10) in DAT_00000005. The role of the global variables is not determinable from
 *   the pseudocode.
 * @end */
void __attribute__((noinline, noipa)) sm_update_flag_bits_based_on_param(int param_1)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = process_status_update(IO8(0x3cb80) & 1);
  if (iVar2 == 0) {
    bVar1 = IO8(0x5);
    IO8(0x5) = bVar1 | 0x18;
    if (((param_1 == 0) && ((IO8(0x3c101) & 0x40) != 0)) ||
       ((param_1 != 0 && ((IO8(0x3c101) & 0x40) == 0)))) {
      bVar1 = IO8(0xf);
      IO8(0xf) = bVar1 & 0xf7;
      bVar1 = IO8(0xf);
      IO8(0xf) = bVar1 & 0xef;
      bVar1 = IO8(0x5);
      IO8(0x5) = bVar1 & 0xe7 | 8;
    }
    else {
      bVar1 = IO8(0xf);
      IO8(0xf) = bVar1 & 0xf7;
      bVar1 = IO8(0xf);
      IO8(0xf) = bVar1 & 0xef;
      bVar1 = IO8(0x5);
      IO8(0x5) = bVar1 & 0xe7 | 0x10;
    }
  }
  return;
}

/* @k10d FUN_000cc5a8 @ 0x000cc5a8
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_clear_flag_and_call_helpers(void)

{
  int iVar1;
  
  IO8(0x3ce03) = IO8(0x3ce03) & 0xfd | 1;
  if (((BITS8(0x3f280).b0 == 0)) || (iVar1 = sm_compute_and_store_adjusted_value(), iVar1 == 0)) {
    sm_clear_flag_if_check_zero();
  }
  return;
}

/* @k10d FUN_000cc5c6 @ 0x000cc5c6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_check_flags_and_dispatch(void)

{
  int iVar1;
  
  if (((BITS8(0x3c128).b6 == 0)) &&
     (((BITS8(0x3f280).b1 == 0) || (iVar1 = sm_compute_and_store_adjusted_value(), iVar1 == 0)))) {
    sm_clear_flag_if_check_zero();
  }
  return;
}

/* @k10d compute_and_store_adjusted_value @ 0x000cc5e4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Calculates a value based on flags and data, stores it, and calls a helper if non-zero.
 * summary:
 *   The function reads several global variables (DAT_0003f2d2, DAT_0003f2d3, DAT_0003ce03,
 *   DAT_0003ce01) to compute a result in uVar1. It applies conditional additions and
 *   subtractions based on bit flags in DAT_0003ce03 and DAT_0003ce01. If the result is non-
 *   zero, it stores it to _DAT_0003ce2a, calls update_flag_bits_based_on_param with a value
 *   derived from DAT_0003ce02, and sets bits 0-2 of DAT_0003ce01. It returns bits 2-4 of
 *   DAT_0003ce01.
 * @end */
uint __attribute__((noinline, noipa)) sm_compute_and_store_adjusted_value(void)

{
  uint uVar1;
  uint uVar2;
  
  uVar1 = (uint)IO8(0x3f2d2);
  uVar2 = (IO8(0x3f2d3) & 0xf0) >> 1;
  if ((BITS8(0x3ce03).b1 != 0)) {
    uVar1 = uVar1 + uVar2;
    if ((BITS8(0x3ce03).b0 != 0)) {
      uVar1 = uVar1 + uVar2;
    }
    if ((((BITS8(0x3ce03).b4 == 0)) && ((BITS8(0x3ce03).b3 == 0))) && ((BITS8(0x3ce03).b5 == 0)))
    {
      uVar2 = (uint)IO16(0x3ce28);
      if ((BITS8(0x3ce01).b1 == 0)) {
        uVar2 = IO16(0x3ce24) - uVar2;
      }
      if ((((BITS8(0x3ce01).b1 != 0)) || (-1 < (int)uVar2)) &&
         (uVar1 = uVar1 - (uVar2 * (IO8(0x3f2d3) & 0xf) >> 5), (int)uVar1 < 0)) {
        uVar1 = 0;
      }
    }
    else if ((BITS8(0x3ce03).b4 != 0)) {
      uVar1 = (uint)IO8(0x3f2cc);
    }
  }
  if (uVar1 != 0) {
    IO16(0x3ce2a) = (undefined2)uVar1;
    sm_update_flag_bits_based_on_param((IO8(0x3ce02) & 0x1f) >> 4);
    IO8(0x3ce01) = IO8(0x3ce01) | 7;
  }
  return (IO8(0x3ce01) & 7) >> 2;
}

/* @k10d clear_bit1_of_dat_0003ce01 @ 0x000cc67c
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Calls three helper functions and clears bit 1 of the global DAT_0003ce01.
 * summary:
 *   Invokes clear_status_flag_bits_000cca22, clear_flag_if_check_zero, and
 *   adjust_clamped_value (with argument _DAT_0000005a). Then performs a bitwise AND with
 *   0xfe on DAT_0003ce01, which clears bit 1 (value 0x02) while preserving all other bits.
 *   The roles of the callees and the specific meaning of DAT_0003ce01 are not determinable
 *   from the provided information.
 * @end */
void __attribute__((noinline, noipa)) sm_clear_bit1_of_dat_0003ce01(void)

{
  undefined2 uVar1;
  
  sm_clear_status_flag_bits();
  sm_clear_flag_if_check_zero();
  uVar1 = IO16(0x5a);
  adjust_clamped_value(uVar1);
  BITS8(0x3ce01).b0 = 0;
  return;
}

/* @k10d clear_flag_if_check_zero @ 0x000cc696
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in four global byte variables and sets a bit in a fifth if a
 *   callee returns zero.
 * summary:
 *   Calls read_and_clear_flag_pair and, if the result is 0, performs bitwise AND/OR
 *   operations on DAT_000000ef, DAT_0000000f, DAT_00000005, and DAT_0003ce01, while setting
 *   DAT_0003ce21 to 100. The specific roles of these global variables are not determinable
 *   from the provided pseudocode.
 * @end */
void __attribute__((noinline, noipa)) sm_clear_flag_if_check_zero(void)

{
  byte bVar1;
  int iVar2;
  
  iVar2 = read_and_clear_flag_pair();
  if (iVar2 == 0) {
    bVar1 = IO8(0x5);
    IO8(0x5) = bVar1 | 0x18;
    BITS8(0xef).b1 = 0;
    IO8(0x3ce21) = 100;
    bVar1 = IO8(0xf);
    IO8(0xf) = bVar1 & 0xf7;
    bVar1 = IO8(0xf);
    IO8(0xf) = bVar1 & 0xef;
    bVar1 = IO8(0x5);
    IO8(0x5) = bVar1 & 0xe7;
    IO8(0x3ce01) = IO8(0x3ce01) & 0xfb | 2;
  }
  return;
}

/* @k10d FUN_000cc6d6 @ 0x000cc6d6
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_update_state_counters(void)

{
  byte bVar1;
  
  poll_keypad_and_return_status();
  bVar1 = IO8(0x5);
  IO8(0x5) = bVar1 | 0x18;
  IO8(0x3ce01) = IO8(0x3ce01) & 0xf8;
  return;
}

/* @k10d check_two_flag_conditions_000cc6f0 @ 0x000cc6f0
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Tests two byte flags and calls a handler if both conditions are met.
 * summary:
 *   Reads DAT_0003ce03 and DAT_0003ce01. If bit 7 of the first byte is set, its low 2 bits
 *   are non-zero, and the low 3 bits of the second byte are either 1 or 7, it calls
 *   clear_flag_if_check_zero. No other side effects are visible.
 * @end */
void __attribute__((noinline, noipa)) sm_check_two_flag_conditions(void)

{
  if ((((BITS8(0x3ce03).b7 != 0)) && ((IO8(0x3ce03) & 3) != 0)) &&
     (((IO8(0x3ce01) & 7) == 1 || ((IO8(0x3ce01) & 7) == 7)))) {
    sm_clear_flag_if_check_zero();
  }
  return;
}

/* @k10d run_gated_polling_loop @ 0x000cc722
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Executes a do-while loop of subroutines gated by multiple flag bits, with periodic
 *   maintenance every 128 iterations.
 * summary:
 *   Checks DAT_0003c021 bit 0; if set, sets bit 3 of DAT_0003ce02 and enters a loop calling
 *   wait_for_bit2_of_dat_00000057 and incrementing a counter. Every 128 iterations (counter
 *   & 0x7f == 0), it calls lens_read_bytes_if_enabled and conditionally invokes three more
 *   functions based on DAT_0003c128 bit 6. The loop continues while four specific flag
 *   conditions hold. No verified callee names are available to identify the subsystem.
 * @end */
void __attribute__((noinline, noipa)) sm_run_gated_polling_loop(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c021).b0 != 0)) {
    BITS8(0x3ce02).b3 = 1;
    check_and_update_byte_flag();
    sm_clear_status_flag_bits();
    sm_reset_two_word_state();
    do {
      cc_wait_for_bit2_of_dat_00000057();
      IO16(0x3ce22) = IO16(0x3ce22) + 1;
      if ((IO16(0x3ce22) & 0x7f) == 0) {
        lens_read_bytes_if_enabled(0x60,(volatile void *)&DAT_0003c12c,1);
        if ((BITS8(0x3c128).b6 != 0)) {
          check_flag_and_call_helper_2();
          check_and_update_byte_flag();
          check_status_and_return_code();
        }
        lens_dispatch_status_branch();
        configure_timer_channels();
        update_status_flag_bit0();
        update_scroll_position_state();
      }
      sm_update_state_flags_and_counters();
      sm_dispatch_on_status_byte();
    } while (((((BITS8(0x3c127).b3 != 0)) && ((BITS8(0x3c021).b0 != 0))) &&
             (bVar1 = IO8(0x5f), (bVar1 & 4) == 0)) && ((BITS8(0x3ce01).b0 != 0)));
    sm_reset_state_flags_and_call_initializers();
  }
  return;
}

/* @k10d clear_bits_and_shift_global @ 0x000cc7c6
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears specific bits in a global variable and shifts another global into a ushort
 *   field.
 * summary:
 *   The function performs two simple memory operations: it masks DAT_0003ce04 with 0x9f
 *   (clearing bits 5 and 6) and assigns the upper byte of DAT_0003f4a3 to _DAT_0003ce26. No
 *   other side effects or callees are present.
 * @end */
void __attribute__((noinline, noipa)) sm_clear_bits_and_shift_global(void)

{
  IO8(0x3ce04) = IO8(0x3ce04) & 0x9f;
  IO16(0x3ce26) = (ushort)IO8(0x3f4a3) << 8;
  return;
}

/* @k10d clear_bit_and_toggle_flag @ 0x000cc7de
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Clears bit 3 of a global flag and conditionally calls a helper or sets bit 6 of another
 *   global.
 * summary:
 *   The function clears bit 3 (0x08) of DAT_000000d0. It then checks bits 5 and 6 of
 *   DAT_0003ce04; if bit 5 is clear or bit 6 is already set, it calls
 *   clear_bits_and_shift_global. Otherwise, it sets bit 6 of DAT_0003ce04. The roles of the
 *   global variables and the callee are not determinable from the provided context.
 * @end */
void __attribute__((noinline, noipa)) sm_clear_bit_and_toggle_flag(void)

{
  byte bVar1;
  
  bVar1 = IO8(0xd0);
  IO8(0xd0) = bVar1 & 0xdf;
  if (((BITS8(0x3ce04).b5 == 0)) || ((BITS8(0x3ce04).b6 != 0))) {
    sm_clear_bits_and_shift_global();
  }
  else {
    BITS8(0x3ce04).b6 = 1;
  }
  return;
}

/* @k10d update_state_flags_and_counters_000cc7fc @ 0x000cc7fc
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Modifies byte flags at 0x3ce04 and 0x3ce08 and decrements a counter at 0x3ce26 based on
 *   conditional checks.
 * summary:
 *   The function checks several bit flags in global variables (0x3c128, 0x3ce01, 0x3ce03,
 *   0x00d0). Depending on these conditions, it clears or sets specific bits in 0x3ce04 and
 *   0x3ce08. It also decrements the value at 0x3ce26 by either 0x100 or the value at
 *   0x3ce24. If the counter remains positive, it sets bit 5 of 0x3ce04. If bit 7 was
 *   previously set, it calls clear_bit1_of_dat_0003ce01. Finally, it calls
 *   clear_bits_and_shift_global if the initial conditions were not met or after processing.
 * @end */
void __attribute__((noinline, noipa)) sm_update_state_flags_and_counters(void)

{
  byte bVar1;
  byte bVar2;
  
  if (((BITS8(0x3c128).b6 == 0)) && ((BITS8(0x3ce01).b0 != 0))) {
    if ((BITS8(0x3ce03).b2 == 0)) {
      bVar1 = IO8(0xd0);
      if ((bVar1 & 0x20) == 0) {
        BITS8(0x3ce04).b6 = 0;
      }
      else {
        BITS8(0x3ce08).b2 = 0;
        sm_clear_bit_and_toggle_flag();
        if ((IO8(0x3ce04) & 0x40) == 0) {
          return;
        }
      }
    }
    bVar1 = IO8(0x3ce04) | 0x20;
    if ((BITS8(0x3ce03).b2 == 0)) {
      IO16(0x3ce26) = IO16(0x3ce26) + -0x100;
    }
    else {
      IO16(0x3ce26) = IO16(0x3ce26) - IO16(0x3ce24);
    }
    if (0 < IO16(0x3ce26)) {
      IO8(0x3ce04) = bVar1;
      return;
    }
    bVar2 = IO8(0x3ce04) & 0x80;
    IO8(0x3ce04) = bVar1;
    if (bVar2 != 0) {
      sm_clear_bit1_of_dat_0003ce01();
    }
    IO8(0x3ce04) = IO8(0x3ce04) | 0x80;
  }
  sm_clear_bits_and_shift_global();
  return;
}

/* @k10d process_state_flags_and_dispatch_000cc870 @ 0x000cc870
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks a set of global flag bytes and conditionally calls helper functions while
 *   updating state bits.
 * summary:
 *   The function reads several global variables (DAT_0003ce01 through DAT_0003ce05) to
 *   determine control flow. If specific bit conditions are met, it calls
 *   af_safox_set_3cf09_b3, af_safox_write_3cd50, and
 *   clear_state_flags_and_call_initializers. It then modifies bits in DAT_0003ce02 and
 *   DAT_0003ce04 based on the current state, returning an integer code (0, 1, 8, or 0xb)
 *   indicating the outcome.
 * @end */
int __attribute__((noinline, noipa)) sm_process_state_flags_and_dispatch_1(void)

{
  int iVar1;
  
  iVar1 = 0;
  if ((BITS8(0x3ce04).b7 != 0)) {
    if ((BITS8(0x3ce05).b0 == 0)) {
      iVar1 = af_safox_set_3cf09_b3();
    }
    if ((iVar1 == 0) && ((BITS8(0x3ce01).b0 == 0))) {
      af_safox_write_3cd50();
      clear_state_flags_and_call_initializers();
      if ((IO8(0x3ce02) & 0x40) == 0) {
        IO8(0x3ce04) = IO8(0x3ce04) | 8;
        iVar1 = 1;
      }
      else {
        iVar1 = 0xb;
        if ((IO8(0x3ce02) & 0x20) == 0) {
          if ((IO8(0x3ce02) & 0x10) == 0) {
            iVar1 = 8;
          }
          else {
            IO8(0x3ce02) = IO8(0x3ce02) | 1;
          }
        }
        else {
          IO8(0x3ce02) = IO8(0x3ce02) | 2;
        }
      }
    }
  }
  return iVar1;
}

/* @k10d update_state_flags_and_return_code @ 0x000cc8cc
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Modifies byte flags at 0x0003ce01-04 based on bit conditions and returns a status code
 *   (4, 5, or 10).
 * summary:
 *   The function reads and updates several byte-sized global variables (DAT_0003ce01,
 *   DAT_0003ce02, DAT_0003ce04) using bitwise operations. It conditionally increments a
 *   counter at 0x0003ce76 and calls shift_and_store_value under specific flag combinations.
 *   The return value is one of three constants: 4, 5, or 10, depending on the initial state
 *   of the flags.
 * @end */
int __attribute__((noinline, noipa)) sm_update_state_flags_and_return_code(void)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  
  iVar3 = 4;
  bVar1 = IO8(0x3ce04) & 0xf7;
  if ((BITS8(0x3ce04).b4 == 0)) {
    IO8(0x3ce04) = bVar1;
    if ((BITS8(0x3c4dd).b1 == 0)) {
      IO8(0x3ce04) = bVar1 | 0x10;
    }
    bVar1 = IO8(0x3ce02) & 0xf3;
    if ((BITS8(0x3ce02).b5 == 0)) {
      if ((BITS8(0x3ce02).b4 == 0)) {
        iVar3 = 10;
        IO8(0x3ce02) = bVar1;
      }
      else {
        IO8(0x3ce02) = bVar1 | 8;
      }
    }
    else {
      IO16(0x3ce76) = IO16(0x3ce76) + 1;
      IO8(0x3ce02) = bVar1 | 4;
    }
    bVar2 = IO8(0x3ce02);
    if (((iVar3 == 4) && (bVar2 = IO8(0x3ce02) & 0xfc, (BITS8(0x3ce01).b6 != 0))) &&
       ((BITS8(0x3ce02).b2 != 0))) {
      IO8(0x3ce02) = bVar2;
      shift_and_store_value();
      iVar3 = 5;
      bVar2 = IO8(0x3ce02);
    }
  }
  else {
    iVar3 = 10;
    if ((BITS8(0x3ce02).b5 == 0)) {
      bVar2 = IO8(0x3ce02) | 1;
      IO8(0x3ce04) = bVar1;
    }
    else {
      bVar2 = IO8(0x3ce02) | 2;
      IO8(0x3ce04) = bVar1;
    }
  }
  IO8(0x3ce02) = bVar2;
  return iVar3;
}

/* @k10d FUN_000cc938 @ 0x000cc938
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_write_hw_ports_and_update_flags(void)

{
  byte bVar1;
  
  if ((BITS8(0x3c128).b6 == 0)) {
    IO8(0xd7) = 0x17;
    IO16(0xee) = 0x31;
    if (((BITS8(0x3ce05).b0 != 0)) && (IO16(0x3ce24) = IO16(0x3ce30), (BITS8(0x3ce05).b4 != 0))) {
      IO16(0x3ce24) = IO16(0x3ce30) >> 2;
    }
    if ((BITS8(0x3ce01).b2 == 0)) {
      IO16(0x3ce2a) = sm_extract_shifted_nibble();
    }
    sm_update_byte_flags_and_counters(0);
    BITS8(0xd0).b5 = 0;
    bVar1 = IO8(0xd1);
    IO8(0xd1) = bVar1 | 0x20;
    BITS8(0x3ce03).b2 = 1;
  }
  return;
}

/* @k10d update_byte_flags_and_counters @ 0x000cc996
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Updates several byte-sized global variables by clamping a counter and manipulating
 *   specific bit flags.
 * summary:
 *   The function clamps the global _DAT_0003ce24 to a minimum of 0xf. It stores param_1
 *   into _DAT_000000d4 and computes a sum into DAT_000000e6. It then performs a series of
 *   bitwise operations on DAT_000000ef and DAT_000000d7, clearing and setting specific bits
 *   based on the state of _DAT_0003ce01. No external functions are called.
 * @end */
void __attribute__((noinline, noipa)) sm_update_byte_flags_and_counters(uint16_t param_1)

{
  short sVar1;
  byte bVar2;
  
  if (IO16(0x3ce24) < 0xf) {
    IO16(0x3ce24) = 0xf;
  }
  BITS8(0xd7).b4 = 1;
  IO16(0xd4) = param_1;
  sVar1 = IO16(0xd4);
  IO16(0xe6) = sVar1 + IO16(0x3ce24);
  IO16(0xe4) = IO16(0x3ce2a);
  BITS8(0xef).b6 = 0;
  if (((BITS8(0x3ce01).b1 == 0)) ||
     (bVar2 = IO8(0xef), IO8(0xef) = bVar2 & 0x7f, (BITS8(0x3ce01).b2 != 0))) {
    BITS8(0xef).b1 = 1;
    bVar2 = IO8(0xd7);
    IO8(0xd7) = bVar2 & 0xef;
  }
  else {
    bVar2 = IO8(0xd7);
    IO8(0xd7) = bVar2 & 0xef;
  }
  return;
}
