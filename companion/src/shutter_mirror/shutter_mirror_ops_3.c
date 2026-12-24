/* shutter_mirror_ops_3.c - Companion Shutter/Mirror Part 3 (0xcc9e2..0xcd7fe)
 * Consolidated from 27 single-function .c files in companion/src/999_unassigned/.
 * Factual/hardware-grounded names only (sm_ prefix). @k10d anchors keep original Ghidra symbol (provenance anchor per Rule 2).
 */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"
#include "mb91f362_io.h"

/* @k10d extract_shifted_nibble @ 0x000cc9e2
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Selects a 4-bit nibble from DAT_0003f2de based on a threshold check and left-shifts it
 *   by 7.
 * summary:
 *   The function checks if the global variable _DAT_0003ce24 is less than 0x200. If true,
 *   it extracts the lower nibble (bits 0-3) of DAT_0003f2de; otherwise, it extracts the
 *   upper nibble (bits 4-7). The selected 4-bit value is then left-shifted by 7 positions
 *   and returned. No other side effects or memory writes are observed.
 * @end */
int __attribute__((noinline, noipa)) sm_extract_shifted_nibble(void)

{
  uint uVar1;
  
  if (IO16(0x3ce24) < 0x200) {
    uVar1 = IO8(0x3f2de) & 0xf;
  }
  else {
    uVar1 = (uint)(IO8(0x3f2de) >> 4);
  }
  return uVar1 << 7;
}

/* @k10d compute_clamped_delta @ 0x000cca04
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Computes the difference between two 16-bit globals and clamps the result to a minimum
 *   of 1.
 * summary:
 *   Subtracts the 16-bit value at 0x000000d4 from the 16-bit value at 0x000000e4, storing
 *   the result in 0x0003ce2a. If the result is less than 1, it is forced to 1. No callees
 *   are invoked.
 * @end */
void __attribute__((noinline, noipa)) sm_compute_clamped_delta(void)

{
  short sVar1;
  
  IO16(0x3ce2a) = IO16(0xe4);
  sVar1 = IO16(0xd4);
  IO16(0x3ce2a) = IO16(0x3ce2a) - sVar1;
  if (IO16(0x3ce2a) < 1) {
    IO16(0x3ce2a) = 1;
  }
  return;
}

/* @k10d clear_status_flag_bits_000cca22 @ 0x000cca22
 * name: model (proposed by the local model from the decompile, confidence 0.90)
 * purpose:
 *   Sets a high bit in one global and clears specific low-order bits in several other
 *   global variables.
 * summary:
 *   The function writes 0x80 to DAT_0003ce24 and zeros DAT_0003ce03 and DAT_000000ee. It
 *   then performs bitwise AND operations with masks (0xf8, 0xf3, 0xfb, 0xdf) on
 *   DAT_0003ce04, DAT_0003ce06, DAT_0000005f, and DAT_000000d1 respectively, effectively
 *   clearing specific flag bits in these variables. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) sm_clear_status_flag_bits(void)

{
  byte bVar1;
  
  IO16(0x3ce24) = 0x80;
  IO8(0x3ce03) = 0;
  IO8(0x3ce04) = IO8(0x3ce04) & 0xf8;
  IO8(0x3ce06) = IO8(0x3ce06) & 0xf3;
  BITS8(0x5f).b2 = 0;
  bVar1 = IO8(0xd1);
  IO8(0xd1) = bVar1 & 0xdf;
  IO16(0xee) = 0;
  return;
}

/* @k10d advance_state_machine_counter @ 0x000cca54
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Increments a state counter and shifts a related register based on a comparison with a
 *   threshold table.
 * summary:
 *   The function reads a 2-bit state from DAT_0003ce03 and compares it against a value from
 *   a table at DAT_0003f2cd. If the state is less than the threshold, it increments
 *   DAT_0003ce03 and left-shifts DAT_0003ce24 by 1. It returns 7 in several
 *   success/transition cases and 0 in one failure case. No external functions are called.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_advance_state_machine_counter(void)

{
  short sVar1;
  ushort uVar2;
  uint uVar3;
  undefined4 uVar4;
  
  uVar4 = 0;
  uVar3 = IO8(0x3ce03) & 3;
  if ((uVar3 != (IO8(0x3ce04) & 3)) || (uVar3 == 3)) {
    if (uVar3 == 3) {
      sVar1 = IO16(0x5a);
      if (sVar1 == 1) {
        BITS8(0x3ce03).b4 = 1;
        uVar4 = 7;
      }
      else if ((BITS8(0x3ce08).b2 != 0)) {
        uVar4 = 7;
      }
    }
    else {
      if (uVar3 == 2) {
        if ((BITS8(0x3ce08).b2 != 0)) {
          return 7;
        }
      }
      else if (uVar3 != 1) {
        return 0;
      }
      uVar2 = IO16(0x5a);
      if (uVar2 < (byte)IO8(0x3f2cd + uVar3)) {
        IO8(0x3ce03) = IO8(0x3ce03) + 1;
        IO16(0x3ce24) = IO16(0x3ce24) << 1;
        uVar4 = 7;
      }
    }
  }
  return uVar4;
}

/* @k10d update_buffer_state_flags @ 0x000ccac6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a 16-bit state word based on buffer head/tail pointers and calls a handler if a
 *   condition is met.
 * summary:
 *   The function checks a flag in DAT_0003ce01 and compares two 16-bit values (DAT_0003ce24
 *   and DAT_0003ce28) that resemble buffer indices. It sets or clears specific bits in
 *   DAT_0003ce03 (a state/flags word) depending on the relationship between these values.
 *   If a specific condition involving the indices and flags is true, it sets bit 3 and
 *   calls compute_clamped_delta; otherwise, it calls clear_flag_if_check_zero and clears
 *   bit 3. Finally, it clears bit 2 or bit 4 based on whether the second index is less than
 *   the first.
 * @end */
void __attribute__((noinline, noipa)) sm_update_buffer_state_flags(void)

{
  byte bVar1;
  
  if ((BITS8(0x3ce01).b1 == 0)) {
    if ((((IO16(0x3ce24) < 0x500) && ((BITS8(0x3ce03).b5 == 0))) &&
        ((IO16(0x3ce24) >> 8 != 2 ||
          (((BITS8(0x3ce03).b5 == 0) && ((uint)IO16(0x3ce28) < (uint)IO16(0x3ce24) + 0x80U)))))) &&
        ((BITS8(0x3ce03).b3 == 0))) {
      BITS8(0x3ce03).b3 = 1;
      sm_compute_clamped_delta();
      return;
    }
    sm_clear_flag_if_check_zero();
    IO8(0x3ce03) = IO8(0x3ce03) & 0xdf;
  }
  bVar1 = IO8(0x3ce03) & 0xf7;
  if (IO16(0x3ce28) < IO16(0x3ce24)) {
    bVar1 = IO8(0x3ce03) & 0xd7;
  }
  IO8(0x3ce03) = bVar1;
  return;
}

/* @k10d FUN_000ccb24 @ 0x000ccb24
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_compute_index_with_offset(void)

{
  if ((((IO8(0x3f2c4) != '\0') && (IO16(0x3cc6a) != 0)) && ((BITS8(0x3ce01).b0 == 0))) &&
     ((((IO8(0x3ce02) & 3) != 0 || ((BITS8(0x3ce04).b3 != 0))) && ((BITS8(0x3ce01).b3 != 0))))) {
    BITS8(0x3ce03).b6 = 1;
    sm_compute_index_with_offset_1();
    sm_process_state_transition(IO16(0x3ce2c));
    IO8(0x3ce03) = IO8(0x3ce03) & 0xbf;
  }
  return;
}

/* @k10d compute_index_with_offset @ 0x000ccb70
 * name: model (proposed by the local model from the decompile, confidence 0.55)
 * purpose:
 *   Computes a value in _DAT_0003ce2c from _DAT_0003f2c4 and _DAT_0003c107, optionally
 *   passing it through scale_by_fixed_point.
 * summary:
 *   Gated by bit 6 of DAT_0003ce03, it stores the low 6 bits of _DAT_0003f2c4 into
 *   _DAT_0003ce2c. If bit 6 of _DAT_0003f2c4 is clear, it adds 4 times the low nibble of
 *   _DAT_0003c107 (stored in _DAT_0003cef4). If _DAT_0003f2c8 is non-zero, the result is
 *   passed to scale_by_fixed_point and the return value replaces _DAT_0003ce2c. No MMIO or
 *   known subsystem registers are touched.
 * @end */
void __attribute__((noinline, noipa)) sm_compute_index_with_offset_1(void)

{
  if ((BITS8(0x3ce03).b6 != 0)) {
    IO16(0x3ce2c) = IO8(0x3f2c4) & 0x3f;
    if ((IO8(0x3f2c4) & 0x40) == 0) {
      IO16(0x3cef4) = (IO8(0x3c107) & 0xf) * 4;
      IO16(0x3ce2c) = IO16(0x3ce2c) + IO16(0x3cef4);
    }
    if (IO16(0x3f2c8) != 0) {
      IO16(0x3ce2c) = sm_scale_by_fixed_point(IO16(0x3ce2c));
    }
  }
  return;
}

/* @k10d process_state_transition_000ccbc6 @ 0x000ccbc6
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates state flags and calls a sequence of handlers based on the value of DAT_0003c128
 *   and param_1.
 * summary:
 *   The function checks bit 6 of DAT_0003c128. If clear, it restores saved state from
 *   DAT_0003ce02/10, and if param_1 is non-zero, it modifies bits in DAT_0003ce02, stores
 *   param_1 to _DAT_0003ce32, and calls a series of functions (clear_bits_and_shift_global,
 *   update_state_flags_and_offset, FUN_000cc4cc, update_state_counters, FUN_000cc5a8,
 *   FUN_000cc938, clear_bit1_of_dat_0003ce01) while polling DAT_0003ce01 and DAT_0000005f.
 *   If bit 6 is set, it calls check_flag_and_call_subroutine and loops calling
 *   check_and_update_byte_flag and check_status_and_return_code until a condition is met,
 *   then clears bit 1 of DAT_0003ce01.
 * @end */
void __attribute__((noinline, noipa)) sm_process_state_transition(int param_1)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  int iVar4;
  
  uVar3 = IO8(0x3ce10);
  bVar2 = IO8(0x3ce02);
  if ((BITS8(0x3c128).b6 == 0)) {
    IO8(0x3ce02) = bVar2;
    IO8(0x3ce10) = uVar3;
    if (param_1 != 0) {
      IO8(0x3ce02) = (byte)((((IO8(0x3ce02) & 0x3f) >> 4 ^ 0xffffffff) & 3) << 2) |
                     IO8(0x3ce02) & 0xf3;
      sm_clear_bits_and_shift_global();
      IO16(0x3ce32) = (undefined2)param_1;
      sm_update_state_flags_and_offset(param_1);
      sm_update_counter_and_flags();
      iVar4 = sm_update_state_counters_1();
      if (iVar4 == 0) {
        sm_clear_flag_and_call_helpers();
      }
      sm_write_hw_ports_and_update_flags();
      if ((IO8(0x3ce01) & 1) != 0) {
        bVar1 = IO8(0x5f);
        while (((bVar1 & 4) == 0 && ((IO8(0x3ce01) & 1) != 0))) {
          bVar1 = IO8(0x5f);
        }
      }
      sm_clear_bit1_of_dat_0003ce01();
      IO16(0x3cc6a) = 0;
      if (((BITS8(0x3ce00).b6 != 0)) && (IO8(0x3ce10) = uVar3, (BITS8(0x3ce04).b3 != 0))) {
        IO8(0x3ce01) = IO8(0x3ce01) & 0xf7;
        IO8(0x3ce02) = bVar2;
      }
    }
  }
  else {
    check_flag_and_call_subroutine();
    do {
      if ((IO8(0x3c122) == '\b') || (IO8(0x3c122) == '\t')) break;
      check_and_update_byte_flag();
      iVar4 = check_status_and_return_code();
    } while (iVar4 != 7);
    IO8(0x3ce01) = IO8(0x3ce01) & 0xf7;
  }
  return;
}

/* @k10d compute_and_dispatch_adjusted_value @ 0x000ccc9c
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Calculates a 16-bit value from global state flags and passes it to a downstream
 *   handler.
 * summary:
 *   The function evaluates multiple global flags to determine if a value should be
 *   computed. If conditions are met, it derives a value from DAT_0003f2c6 and DAT_0003c107,
 *   optionally adjusts it via scale_by_fixed_point, and calls
 *   process_state_transition_000ccbc6 with the result. It also handles a specific
 *   initialization path involving update_state_counters and FUN_000cc5a8 when certain bit
 *   flags are set.
 * @end */
void __attribute__((noinline, noipa)) sm_compute_and_dispatch_adjusted_value(void)

{
  byte bVar1;
  int iVar2;
  
  if (((((IO8(0x3f2c6) == 0) || ((BITS8(0x3ce08).b0 != 0))) || ((BITS8(0x3ce01).b3 == 0))) ||
      (IO16(0x3cef4) != 0)) || (((BITS8(0x3c114).b3 == 0) && (-1 < (signed char)IO8(0x3f2c6))))) {
    if (((BITS8(0x3c114).b3 == 0)) && (-1 < (signed char)IO8(0x3f2c6))) {
      IO16(0x3cef4) = 0;
    }
  }
  else {
    if (((BITS8(0x3c128).b6 == 0)) && ((BITS8(0x3ce01).b0 != 0))) {
      if ((BITS8(0x3ce05).b0 == 0)) {
        if ((BITS8(0x3ce03).b2 == 0)) {
          IO16(0x3cc6a) = (ushort)IO8(0x3ce20);
          IO16(0x5e) = 0xc92;
          IO16(0x58) = (ushort)IO8(0x3ce20);
          bVar1 = IO8(0xd2);
          IO8(0xd2) = bVar1 | 0xc;
          bVar1 = IO8(0x5f);
          IO8(0x5f) = bVar1 | 1;
          IO16(0x58) = 0xffff;
          iVar2 = sm_update_state_counters_1();
          if (iVar2 == 0) {
            sm_clear_flag_and_call_helpers();
          }
          sm_write_hw_ports_and_update_flags();
        }
        if ((BITS8(0x3ce01).b0 != 0)) {
          bVar1 = IO8(0x5f);
          while (((bVar1 & 4) == 0 && ((BITS8(0x3ce01).b0 != 0)))) {
            bVar1 = IO8(0x5f);
          }
        }
      }
      sm_clear_bit1_of_dat_0003ce01();
    }
    IO16(0x3ce2c) = IO8(0x3f2c6) & 0x3f;
    IO16(0x3cef4) = IO16(0x3ce2c);
    if ((IO8(0x3f2c6) & 0x40) == 0) {
      IO16(0x3cef4) =
           (short)((int)((IO8(0x3c107) & 0xf) << 2) >> (IO8(0x3f2c7) & 0x1f)) +
           (ushort)(IO8(0x3c107) >> 6) * -4;
      if ((short)IO16(0x3cef4) < 0) {
        IO16(0x3cef4) = 0;
      }
      IO16(0x3ce2c) = IO16(0x3ce2c) + IO16(0x3cef4);
    }
    if (IO16(0x3f2c8) != 0) {
      IO16(0x3ce2c) = sm_scale_by_fixed_point(IO16(0x3ce2c));
    }
    sm_process_state_transition(IO16(0x3ce2c));
  }
  return;
}

/* @k10d update_state_flags_000ccdc8 @ 0x000ccdc8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Conditionally sets bit 7 of DAT_0003ce04 or updates DAT_0003ce0e based on param_1 and
 *   global state.
 * summary:
 *   The function branches on param_1. If 0, it checks a complex combination of bits in
 *   DAT_0003c128, DAT_0003ce04, DAT_0003c102, DAT_0003ce02, and values in DAT_0003f4a6/7
 *   and _DAT_0003cc6a to set bit 7 of DAT_0003ce04. If param_1 is 3, it updates
 *   DAT_0003ce0e to the value of DAT_0003ce0c if DAT_0003ce0c is non-zero and less than
 *   DAT_0003ce0e. No callees are invoked.
 * @end */
void __attribute__((noinline, noipa)) sm_update_state_flags(int param_1)

{
  ushort uVar1;
  
  if (param_1 == 0) {
    if (((((BITS8(0x3c128).b6 == 0)) && ((BITS8(0x3ce04).b7 == 0))) &&
        ((((IO8(0x3c102) & 7) == 7 && ((BITS8(0x3ce02).b4 != 0))) ||
         (((IO8(0x3c102) & 7) == 3 && ((BITS8(0x3ce02).b5 != 0))))))) &&
       ((uVar1 = IO16(0x5a), (ushort)IO8(0x3f4a6) < (uVar1 ^ 0xffff) &&
        ((IO16(0x3cc6a) < IO8(0x3f4a7) && (1 < IO16(0x3cc6a))))))) {
      BITS8(0x3ce04).b7 = 1;
    }
  }
  else if (((param_1 == 3) && (IO16(0x3ce0c) != 0)) && (IO16(0x3ce0c) < IO16(0x3ce0e))) {
    IO16(0x3ce0e) = IO16(0x3ce0c);
  }
  return;
}

/* @k10d FUN_000cce54 @ 0x000cce54
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_dispatch_on_status_byte(void)

{
  ushort uVar1;
  uint uVar2;
  
  if (((BITS8(0x3f283).b1 != 0)) && ((BITS8(0x3c101).b2 != 0))) {
    if ((BITS8(0x3ce03).b2 == 0)) {
      uVar2 = (uint)IO8(0x3f49f);
    }
    else {
      uVar2 = 0;
    }
    uVar1 = IO16(0x5a);
    if (((((BITS8(0x3ce02).b4 != 0)) &&
         (IO16(0x3ce5a) - uVar2 < (uint)IO16(0x3ce5c) + ((uint)IO16(0x3ce5e) - (uint)uVar1))) ||
        (((BITS8(0x3ce02).b5 != 0) &&
         ((int)((uint)IO16(0x3ce5c) - ((uint)IO16(0x3ce5e) - (uint)uVar1)) <
          (int)(IO16(0x3ce58) + uVar2))))) && ((BITS8(0x3ce03).b2 == 0))) {
      sm_write_hw_ports_and_update_flags();
    }
  }
  return;
}

/* @k10d compute_position_delta @ 0x000ccec2
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Calculates a clamped difference between a new position value and a stored previous
 *   position.
 * summary:
 *   The function compares param_1 against a stored value in _DAT_0003ce5e. If a state flag
 *   in DAT_0003ce01 indicates a specific mode, it calls clamp_shifted_value_to_16_bits with
 *   the difference and the current value from _DAT_0003ce0e, then right-shifts the result
 *   by a variable amount stored in DAT_0003cd56. It updates an accumulator in _DAT_0003ce5c
 *   based on the sign of the difference and a flag in DAT_0003ce02. Finally, it stores the
 *   new position in _DAT_0003ce5e and returns the clamped result (max 0x7fff).
 * @end */
uint __attribute__((noinline, noipa)) sm_compute_position_delta(uint param_1)

{
  short sVar1;
  uint uVar2;
  uint uVar3;
  
  uVar2 = 0;
  if (((BITS8(0x3ce01).b0 == 0)) || ((BITS8(0x3ce01).b4 != 0))) {
    IO16(0x3ce0e) = IO16(0x3c134);
    if (param_1 == IO16(0x3cc6a)) {
      IO8(0x3ce0b) = 0;
      IO16(0x3ce0c) = IO16(0x3c134);
      IO16(0x3ce1e) = (short)param_1;
    }
  }
  else {
    uVar3 = (uint)IO16(0x3ce5e);
    uVar2 = sm_clamp_shifted_value_to_16_bits(uVar3 - param_1);
    uVar2 = uVar2 >> (IO8(0x3cd56) & 0x1f);
    sVar1 = (short)(uVar3 - param_1);
    if ((BITS8(0x3ce02).b4 == 0)) {
      IO16(0x3ce5c) = IO16(0x3ce5c) - sVar1;
      if (IO16(0x3ce5c) < 0) {
        if (0 < IO16(0x3ce5a)) {
          IO16(0x3ce5a) = IO16(0x3ce5a) - IO16(0x3ce5c);
        }
        IO16(0x3ce5c) = 0;
      }
    }
    else {
      IO16(0x3ce5c) = IO16(0x3ce5c) + sVar1;
    }
  }
  IO16(0x3ce5e) = (short)param_1;
  if ((int)uVar2 < 0) {
    uVar2 = 0x7fff;
  }
  return uVar2;
}

/* @k10d scale_by_fixed_point @ 0x000ccf74
 * name: model (proposed by the local model from the decompile, confidence 0.95)
 * purpose:
 *   Multiplies an input by a 16.16 fixed-point constant and returns the 16-bit fractional
 *   result.
 * summary:
 *   The function takes param_1, multiplies it by the 32-bit constant at _DAT_0003f2c8,
 *   shifts the result right by 8 bits, and masks to 16 bits. This is a standard fixed-point
 *   scaling operation where the constant likely represents a ratio or coefficient. No
 *   callees are invoked, and the result is returned in r4.
 * @end */
uint __attribute__((noinline, noipa)) sm_scale_by_fixed_point(int param_1)

{
  return param_1 * (uint)IO16(0x3f2c8) >> 8 & 0xffff;
}

/* @k10d compute_clamped_level_and_scaled_byte @ 0x000ccf84
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Derives a clamped 0-5 level from a counter and stores a scaled byte using a lookup
 *   table and a selected multiplier.
 * summary:
 *   Gated by bit 2 of DAT_0003ce00, the function subtracts 0x44 from DAT_0003c576, clamps
 *   the result to 0-5, and forces it to 3 if either of the low two bits of DAT_0003c127 is
 *   set. It selects a multiplier from DAT_0003f2c2 or DAT_0003f1b1 based on bit 4 of
 *   DAT_0003ce07, defaults to 0x20 if zero, and stores the level in DAT_0003ce68 and
 *   DAT_0003cef2. The scaled result is stored in DAT_0003ce12 using a lookup table at
 *   offset 0xfae48.
 * @end */
void __attribute__((noinline, noipa)) sm_compute_clamped_level_and_scaled_byte(void)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  
  if ((BITS8(0x3ce00).b2 == 0)) {
    uVar2 = IO8(0x3c576) - 0x44;
    if ((int)uVar2 < 0) {
      uVar2 = 0;
    }
    uVar2 = uVar2 >> 3;
    if (5 < uVar2) {
      uVar2 = 5;
    }
    if (((BITS8(0x3c127).b1 != 0)) || ((BITS8(0x3c127).b0 != 0))) {
      uVar2 = 3;
    }
    IO8(0x3ce68) = (undefined1)uVar2;
    bVar1 = IO8(0x3f2c2);
    if ((BITS8(0x3ce07).b4 != 0)) {
      bVar1 = IO8(0x3f1b1);
    }
    uVar3 = (uint)bVar1;
    if (uVar3 == 0) {
      uVar3 = 0x20;
    }
    IO8(0x3ce12) = (undefined1)(*(byte *)(uVar2 + 0xfae48) * uVar3 >> 5);
    IO8(0x3cef2) = IO8(0x3ce68);
  }
  return;
}

/* @k10d check_buffer_overflow_and_update_flags @ 0x000ccff0
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks if a calculated value exceeds a limit and updates status flags in DAT_0003ce07.
 * summary:
 *   The function calls compute_adjusted_value_000cd0b8 with DAT_0003ce12 and compares the
 *   result plus DAT_0003ce13 against _DAT_0003cc30. If the sum is less than the limit, it
 *   returns 1 and conditionally clears or sets bit 3 of DAT_0003ce07 based on other flags.
 *   If the sum is greater or equal, it calls update_status_flags_000cd358, adjusts
 *   DAT_0003ce13, and clears bit 3 of DAT_0003ce07, returning 0.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_check_buffer_overflow_and_update_flags(void)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = sm_compute_adjusted_value(IO8(0x3ce12));
  uVar2 = 0;
  if (iVar1 + (uint)IO8(0x3ce13) < (uint)IO16(0x3cc30)) {
    uVar2 = 1;
    if (((((BITS8(0x3f280).b7 == 0)) || ((IO8(0x3ce07) & 8) != 0)) || ((IO8(0x3ce01) & 1) != 0))
       || ((IO8(0x3ce01) & 0x40) != 0)) {
      IO8(0x3ce07) = IO8(0x3ce07) & 0xf7;
    }
    else if (((((IO8(0x3ce07) & 4) == 0) && ((IO8(0x3cb80) & 8) == 0)) && (IO16(0x3cc30) < 0x100))
            || (iVar1 = sm_check_and_set_flag_bit6(), iVar1 != 0)) {
      IO8(0x3ce07) = IO8(0x3ce07) | 8;
    }
  }
  else {
    if (((IO8(0x3ce01) & 1) == 0) || ((BITS8(0x3ce05).b0 != 0))) {
      sm_update_status_flags(0);
      if (((IO8(0x3cb80) & 8) == 0) || ((IO8(0x3ce07) & 8) != 0)) {
        IO8(0x3ce13) = 0x21;
      }
      else {
        IO8(0x3ce13) = 0xf;
      }
      if (((BITS8(0x3ce00).b6 != 0)) && ((BITS8(0x3ce00).b5 == 0))) {
        if ((BITS8(0x3ce05).b0 == 0)) {
          IO8(0x3ce13) = IO8(0x3ce13) + (signed char)((uint)IO8(0x3f2c3) * (uint)IO8(0x3ce68) >> 3);
        }
        else {
          IO8(0x3ce13) = 0x33;
        }
      }
    }
    IO8(0x3ce07) = IO8(0x3ce07) & 0xf7;
  }
  return uVar2;
}

/* @k10d compute_adjusted_value_000cd0b8 @ 0x000cd0b8
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Calculates a modified value based on input and multiple global state flags.
 * summary:
 *   The function takes an input value and applies a series of conditional multiplications,
 *   shifts, and clamps based on numerous global variables (DAT_0003c021, DAT_0003cef2,
 *   etc.). It calls extract_and_pass_nibble once under specific conditions to check a state
 *   before modifying the result. The final result is returned in r4.
 * @end */
uint __attribute__((noinline, noipa)) sm_compute_adjusted_value(uint param_1)

{
  int iVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  
  uVar4 = param_1 << 1;
  uVar2 = param_1;
  if (((BITS8(0x3c021).b0 != 0)) && ((BITS8(0x3c127).b3 != 0))) {
    if ((IO8(0x3f2a6) != 0) &&
       (((1 < IO8(0x3cef2) && (2 < IO8(0x3cef3))) && ((BITS8(0x3cb80).b3 == 0))))) {
      param_1 = (IO8(0x3cef3) - 2) * (param_1 * IO8(0x3f2a6) >> 8) + param_1;
      if ((byte)(&DAT_000fae4e)[IO8(0x3cef2)] <= param_1) {
        param_1 = (uint)(byte)(&DAT_000fae4e)[IO8(0x3cef2)];
      }
      uVar4 = param_1 << 1;
    }
    if ((((BITS8(0x3ce01).b0 == 0)) && ((BITS8(0x3ce06).b1 != 0))) &&
       ((IO16(0x3cbf0) < 0 && ((IO8(0x3f1b0) != 0 && ((IO8(0x3cf0f) & 0xf) == 0)))))) {
      param_1 = param_1 * IO8(0x3f1b0) >> 5;
      uVar4 = param_1 << 1;
    }
    uVar2 = uVar4;
    if (((BITS8(0x3ce01).b0 == 0)) && (((BITS8(0x3c581).b5 != 0) || ((BITS8(0x3f281).b3 == 0))))) {
      uVar2 = param_1;
      if (((BITS8(0x3ce01).b5 == 0)) && ((BITS8(0x3ce62).b3 == 0))) {
        if ((((BITS8(0x3f283).b5 != 0)) && ((BITS8(0x3ce06).b1 != 0))) &&
           (((BITS8(0x3ce07).b5 == 0) && (iVar1 = sm_extract_and_pass_nibble(), iVar1 == 0)))) {
          BITS8(0x3ce07).b5 = 1;
          uVar2 = param_1 >> 1;
          uVar4 = param_1;
        }
      }
      else {
        uVar2 = uVar4;
        if ((((BITS8(0x3f281).b2 != 0)) && ((BITS8(0x3ce06).b1 != 0))) && ((BITS8(0x3ce07).b5 == 0))
           ) {
          BITS8(0x3ce07).b5 = 1;
          uVar2 = param_1;
          uVar4 = param_1;
        }
      }
    }
  }
  uVar3 = uVar2;
  if (((1 < (IO8(0x3cf0f) & 0xf)) && ((BITS8(0x3ce08).b5 == 0))) &&
     ((uVar3 = uVar4, (IO8(0x3f285) & 0xf) <= (IO8(0x3cf0f) & 0xf) && (-1 < IO16(0x3cbf0))))) {
    uVar3 = uVar2 + uVar4;
  }
  if ((BITS8(0x3ce01).b0 == 0)) {
    IO8(0x3cef3) = IO8(0x3cef3) + 1;
  }
  return uVar3;
}

/* @k10d FUN_000cd21e @ 0x000cd21e
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_compute_adjusted_offset(void)

{
  int iVar1;
  undefined4 uVar2;
  
  uVar2 = 0x10;
  if ((((BITS8(0x3cb80).b3 == 0)) || (((BITS8(0x3cb80).b3 != 0) && (31999 < IO16(0x3cf2e))))) &&
     (iVar1 = sm_compute_clamped_offset_value(), iVar1 != 0)) {
    IO8(0x3ce10) = 0;
    uVar2 = 0x12;
  }
  return uVar2;
}

/* @k10d compute_clamped_offset_value_000cd256 @ 0x000cd256
 * name: model (proposed by the local model from the decompile, confidence 0.72)
 * purpose:
 *   Computes a clamped 8-bit value from a base offset plus conditional increments, gated by
 *   a flag.
 * summary:
 *   Reads a flag bit from DAT_0003cb80; if set, takes DAT_0003f4b0 as a base, adds
 *   DAT_0003ce12 once or twice (second add gated by bit 4 of DAT_0003f2d8), then clamps the
 *   result to the range [_DAT_0003cc30, 0xff]. If the result is below the lower bound it
 *   returns 0; otherwise it stores the clamped value into DAT_0003ce13 and returns it. No
 *   callees are invoked.
 * @end */
ushort __attribute__((noinline, noipa)) sm_compute_clamped_offset_value(void)

{
  ushort uVar1;
  
  uVar1 = 0;
  if (((BITS8(0x3cb80).b0 != 0)) && (uVar1 = (ushort)IO8(0x3f4b0), IO8(0x3f4b0) != 0)) {
    uVar1 = uVar1 + IO8(0x3ce12);
    if ((BITS8(0x3f2d8).b4 != 0)) {
      uVar1 = uVar1 + IO8(0x3ce12);
    }
    if (uVar1 < IO16(0x3cc30)) {
      uVar1 = 0;
    }
    else {
      if (0xff < uVar1) {
        uVar1 = 0xff;
      }
      IO8(0x3ce13) = (undefined1)uVar1;
    }
  }
  return uVar1;
}

/* @k10d merge_mask_bits_and_notify @ 0x000cd29e
 * name: model (proposed by the local model from the decompile, confidence 0.75)
 * purpose:
 *   Computes a 16-bit value by merging bits from a lookup table based on a bitmask, and
 *   calls a handler if the result changes.
 * summary:
 *   Stores param_1 into DAT_0003ce6a. If conditions are met, it iterates through the 16
 *   bits of param_1, merging corresponding bytes from a lookup table at DAT_000fc5e0 into a
 *   16-bit value (uVar3). If the computed value differs from the stored value in
 *   DAT_0003ce74 (or specific flags are set), it calls handle_15bit_event_code with the new
 *   value ORed with 0x8000 and updates the stored value. The function manages a 16-bit
 *   state word derived from a bitmask.
 * @end */
void __attribute__((noinline, noipa)) sm_merge_mask_bits_and_notify(uint param_1,int param_2)

{
  bool bVar1;
  int iVar2;
  ushort uVar3;
  
  IO16(0x3ce6a) = (undefined2)param_1;
  if (((param_1 != 0) && ((BITS8(0x3ce09).b1 == 0))) && (param_2 != 0)) {
    if ((((IO8(0x3cf0e) & 0xf) == 0) && (param_2 == 1)) || (param_1 == DAT_000fb008)) {
      IO16(0x3ce74) = 0;
    }
    else {
      uVar3 = 0xf00;
      iVar2 = 2;
      do {
        if ((param_1 & 1) != 0) {
          uVar3 = uVar3 & *(const ushort *)(0xfc5e0 + iVar2) & 0xff00 |
                  (*(const ushort *)(0xfc5e0 + iVar2) | uVar3) & 0xff;
        }
        param_1 = param_1 >> 1;
        iVar2 = iVar2 + 2;
      } while (iVar2 < 0x17);
      if ((((param_2 == 2) && ((BITS8(0x3ce06).b5 == 0))) || (IO16(0x3ce74) != uVar3)) &&
         ((BITS8(0x3ce00).b5 == 0))) {
        bVar1 = false;
        if (((BITS8(0x3c394).b4 != 0)) && ((IO8(0x3c394) & 0xc) == 0)) {
          bVar1 = true;
        }
        if (!bVar1) {
          handle_15bit_event_code(uVar3 | 0x8000);
          IO16(0x3ce74) = uVar3;
        }
      }
    }
  }
  return;
}

/* @k10d update_status_flags_000cd358 @ 0x000cd358
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a set of byte-level status flags and calls helper functions based on the input
 *   parameter and current state.
 * summary:
 *   The function branches on param_1. If non-zero, it clears specific bits in DAT_0003ce06
 *   and DAT_0003ce07, potentially calling merge_mask_bits_and_notify and
 *   dispatch_mode_transition_000dfc72. If zero, it sets bit 0x20 in DAT_0003ce06 and may
 *   call build_status_word_from_flags or maybe_call_e3ae0 depending on other flags. It
 *   finally stores truncated values from DAT_0003cc30 and DAT_0003cf2e into DAT_0003ce8c
 *   and DAT_0003ce8d.
 * @end */
void __attribute__((noinline, noipa)) sm_update_status_flags(int param_1)

{
  byte bVar1;
  byte bVar2;
  bool bVar4;
  int iVar3;
  
  if (param_1 != 0) {
    if ((IO16(0x3ce74) == 0) || ((BITS8(0x3ce00).b7 != 0))) {
      sm_merge_mask_bits_and_notify(IO16(0x3ce6e),1);
    }
    IO16(0x3ce86) = 0;
    if ((IO8(0x3ce07) & 0x40) != 0) {
      dispatch_mode_transition_000dfc72(2,1);
      IO8(0x3ce07) = IO8(0x3ce07) & 0xbf;
    }
    bVar1 = IO8(0x3ce06) & 0x3f;
    bVar2 = IO8(0x3ce06) & 0x20;
    IO8(0x3ce06) = bVar1;
    if (bVar2 != 0) {
      if ((BITS8(0x3c021).b2 == 0)) {
        pa_write_3c021_2();
      }
      IO8(0x3ce06) = IO8(0x3ce06) & 0xdf;
    }
    goto LAB_000cd476;
  }
  if ((IO8(0x3ce00) & 0x20) == 0) {
    bVar4 = false;
    if (((IO8(0x3c394) & 0x10) != 0) && ((IO8(0x3c394) & 0xc) == 0)) {
      bVar4 = true;
    }
    if (bVar4) goto LAB_000cd432;
    if (((IO8(0x3ce07) & 0x40) == 0) && ((BITS8(0x3ce09).b1 == 0))) {
      dispatch_mode_transition_000dfc72(2,0);
      IO8(0x3ce07) = IO8(0x3ce07) | 0x40;
    }
    if ((((BITS8(0x3f287).b4 == 0)) || ((IO8(0x3cf0e) & 0xf) != 0)) && ((BITS8(0x3c4dd).b0 == 0)))
    {
      sm_merge_mask_bits_and_notify((&DAT_000fb008)[IO8(0x3cbef) & 0xf],2);
    }
    else {
      sm_merge_mask_bits_and_notify(*(const ushort *)(0xfae54 + (uint)IO8(0x3cc6e) * 2),2);
    }
    sm_build_status_word_from_flags();
  }
  else {
LAB_000cd432:
    if ((IO8(0x3ce07) & 0x40) != 0) {
      dispatch_mode_transition_000dfc72(2,1);
      IO8(0x3ce07) = IO8(0x3ce07) & 0xbf;
    }
  }
  if ((((IO8(0x3ce06) & 0x20) == 0) &&
      (IO8(0x3ce06) = IO8(0x3ce06) | 0x20, (IO8(0x3ce00) & 0x20) == 0)) &&
     ((IO8(0x3c3a6) == '\0' && (iVar3 = sm_check_two_flag_bits(), iVar3 == 1)))) {
    bVar4 = false;
    if (((IO8(0x3c394) & 0x10) != 0) && ((IO8(0x3c394) & 0xc) == 0)) {
      bVar4 = true;
    }
    if (!bVar4) {
      maybe_call_e3ae0();
    }
  }
LAB_000cd476:
  if (IO16(0x3cc30) < 0x100) {
    IO8(0x3ce8c) = (undefined1)IO16(0x3cc30);
  }
  else {
    IO8(0x3ce8c) = 0xff;
  }
  IO8(0x3ce8d) = (signed char)((ushort)IO16(0x3cf2e) >> 8);
  IO8(0x3ce06) = IO8(0x3ce06) & 0xef;
  return;
}

/* @k10d update_status_flags_and_dispatch_000cd4ac @ 0x000cd4ac
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Updates several bit flags in DAT_0003ce07 and DAT_0003ce09 based on conditions in
 *   DAT_0003c1eb and DAT_0003ce00, then calls merge_mask_bits_and_notify.
 * summary:
 *   The function manipulates bits in DAT_0003ce07 (bit 6) and DAT_0003ce09 (bit 1)
 *   depending on the state of DAT_0003c1eb, DAT_0003ce00, DAT_0003ce06, and DAT_0003c028.
 *   It also copies _DAT_0003ce6e to _DAT_0003ce6a under certain conditions. It calls
 *   dispatch_mode_transition_000dfc72 with a computed bit test on DAT_0003ce07, and finally
 *   calls merge_mask_bits_and_notify with _DAT_0003ce6a and a flag (0 or 1).
 * @end */
void __attribute__((noinline, noipa)) sm_update_status_flags_and_dispatch(void)

{
  undefined4 uVar1;
  
  uVar1 = 0;
  if ((BITS8(0x3c1eb).b1 == 0)) {
    if (((BITS8(0x3ce06).b4 == 0)) || ((BITS8(0x3ce00).b5 != 0))) {
      if ((IO8(0x3ce09) & 2) != 0) {
        dispatch_mode_transition_000dfc72(2,-1 < (int)((uint)IO8(0x3ce07) << 0x19));
      }
    }
    else {
      if ((IO8(0x3c028) & 1) == 0) {
        BITS8(0x3c4bf).b3 = 0;
      }
      else {
        BITS8(0x3c4bf).b3 = 1;
      }
      if ((IO8(0x3c028) & 1) == 0) {
        IO8(0x3ce07) = IO8(0x3ce07) & 0xbf;
      }
      else {
        IO8(0x3ce07) = IO8(0x3ce07) | 0x40;
      }
      IO16(0x3ce6a) = IO16(0x3ce6e);
    }
    IO8(0x3ce09) = IO8(0x3ce09) & 0xfd;
    if ((((BITS8(0x3ce00).b6 != 0)) && ((BITS8(0x3ce06).b5 == 0))) &&
       ((BITS8(0x3c022).b4 == 0))) {
      uVar1 = 1;
    }
  }
  else {
    dispatch_mode_transition_000dfc72(2,-1 < (int)((uint)IO8(0x3ce07) << 0x19));
    if ((BITS8(0x3c1eb).b5 == 0)) {
      IO8(0x3ce07) = IO8(0x3ce07) & 0xbf;
    }
    IO8(0x3ce09) = IO8(0x3ce09) & 0xfd;
    if (IO16(0x3ce6a) == 0) {
      IO16(0x3ce6a) = IO16(0x3ce6e);
    }
    IO16(0x3ce6c) = IO16(0x3ce6a);
  }
  sm_merge_mask_bits_and_notify(IO16(0x3ce6a),uVar1);
  return;
}

/* @k10d FUN_000cd58c @ 0x000cd58c
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_process_transition_flags(void)

{
  IO8(0x3ce13) = 0;
  sm_update_status_flags(1);
  return;
}

/* @k10d process_state_transition_flags @ 0x000cd59e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Evaluates a state machine based on DAT_0003ce00 and calls handlers to update
 *   DAT_0003ce07.
 * summary:
 *   The function checks the return value of check_two_flag_bits_000ce7a6 and calls
 *   clear_flag_bit_and_counter if it is 1. It then branches based on the lower 3 bits of
 *   DAT_0003ce00, calling either dispatch_state_machine_step or FUN_000cd86e with a shifted
 *   value from DAT_0003ce00. If the result is non-zero, it sets bit 7 of DAT_0003ce07. The
 *   specific roles of the DAT globals and callees are not verified.
 * @end */
void __attribute__((noinline, noipa)) sm_process_state_transition_flags(void)

{
  int iVar1;
  uint uVar2;
  
  iVar1 = sm_check_two_flag_bits();
  if (iVar1 == 1) {
    clear_flag_bit_and_counter();
  }
  uVar2 = (uint)(IO8(0x3ce00) >> 5);
  iVar1 = sm_evaluate_state_flag_condition();
  if (iVar1 < 0) {
    return;
  }
  if (iVar1 == 0) {
    if ((IO8(0x3ce00) & 7) == 1) {
      if ((BITS8(0x3c021).b0 != 0)) {
        uVar2 = sm_dispatch_state_machine_step(uVar2);
        goto LAB_000cd5f2;
      }
    }
    else if ((IO8(0x3ce00) & 7) != 2) {
      BITS8(0x3ce01).b3 = 0;
      goto LAB_000cd5f2;
    }
    uVar2 = sm_check_flag_and_dispatch_status(uVar2);
  }
LAB_000cd5f2:
  if (uVar2 != 0) {
    BITS8(0x3ce07).b7 = 1;
  }
  return;
}

/* @k10d evaluate_state_flag_condition @ 0x000cd602
 * name: model (proposed by the local model from the decompile, confidence 0.65)
 * purpose:
 *   Computes a boolean status flag based on multiple DAT global state bits and one callee
 *   result.
 * summary:
 *   The function reads numerous DAT_0003xxxx globals and calls
 *   pa_fn_0e6c7e to determine a return value of 0, 1, or -1. It sets
 *   bit 7 (0x80) of DAT_0003ce06 under specific conditions involving DAT_0003f283,
 *   DAT_0003c041, and DAT_0003c394. The logic combines bitwise tests on various state
 *   registers without any MMIO writes or complex data processing.
 * @end */
int __attribute__((noinline, noipa)) sm_evaluate_state_flag_condition(void)

{
  byte bVar1;
  int iVar2;
  
  if (((((BITS8(0x3c021).b1 == 0)) && (((BITS8(0x3c391).b2 != 0) || ((BITS8(0x3c000).b3 != 0))))) &&
      (((iVar2 = pa_check_flag_bits_3c395(), iVar2 == 0 &&
        ((((IO8(0x3c390) == '\x01' && (IO8(0x3c392) != '\x01')) && (IO8(0x3c392) != '\x04')) ||
         (IO8(0x3c390) == '\x02')))) ||
       (((IO8(0x3c390) == '\0' && (bVar1 = IO8(0x5), (bVar1 & 4) == 0)) ||
        ((BITS8(0x3cbef).b5 != 0))))))) || ((BITS8(0x3c4dd).b0 != 0))) {
    iVar2 = 0;
  }
  else {
    iVar2 = 1;
  }
  if ((iVar2 == 1) && ((IO8(0x3ce06) & 0x40) != 0)) {
    iVar2 = 0;
  }
  if (((BITS8(0x3f283).b0 == 0)) && (IO8(0x3c041) != '\0')) {
    IO8(0x3ce06) = IO8(0x3ce06) | 0x80;
    iVar2 = -1;
  }
  if ((IO8(0x3c394) & 0xf) >> 2 == 2) {
    IO8(0x3ce06) = IO8(0x3ce06) | 0x80;
  }
  if ((BITS8(0x3f284).b3 != 0)) {
    iVar2 = 1;
  }
  if (((IO8(0x3c122) == '\b') || (IO8(0x3c122) == '\t')) ||
     (((BITS8(0x3c143).b6 != 0) &&
      ((bVar1 = IO8(0x8), (bVar1 & 2) != 0 && ((BITS8(0x3c128).b6 == 0))))))) {
    iVar2 = 1;
  }
  return iVar2;
}

/* @k10d compute_and_dispatch_flag @ 0x000cd6de
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Computes a flag value based on several global state bits and passes it to a callee if
 *   non-zero.
 * summary:
 *   The function retrieves an initial value from check_and_update_flag_bits and modifies it
 *   based on the state of DAT_0003c330, DAT_0003c3c2, and DAT_0003c3b3. If specific bits in
 *   DAT_0003f283 and DAT_0003c12d are set, the value is forced to zero. If the final value
 *   is non-zero, it calls sm_check_two_flag_bits(setting bit 7 of DAT_0003ce06 if
 *   that returns 0) and then calls update_status_flags_000ce11e with the computed value,
 *   returning the result of that call.
 * @end */
uint32_t __attribute__((noinline, noipa)) sm_compute_and_dispatch_flag(void)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  undefined4 uVar4;
  
  uVar2 = sm_check_and_update_flag_bits();
  if (((IO8(0x3c330) & 1) == 0) && ((IO8(0x3c330) & 4) == 0)) {
    if (IO8(0x3c3c2) == '\0') {
      bVar1 = IO8(0x1);
      uVar2 = uVar2 & ((bVar1 & 0xf) >> 3 | (uint)(IO8(0x3c3b3) != '\0'));
    }
    else {
      bVar1 = IO8(0x1);
      uVar2 = (bVar1 & 0xf) >> 3 | (uint)(IO8(0x3c3b3) != '\0');
    }
  }
  if (((BITS8(0x3f283).b3 != 0)) && ((BITS8(0x3c12d).b3 != 0))) {
    uVar2 = 0;
  }
  uVar4 = 0;
  if (uVar2 != 0) {
    iVar3 = sm_check_two_flag_bits();
    if (iVar3 == 0) {
      BITS8(0x3ce06).b7 = 1;
    }
    uVar4 = sm_update_status_flags_1(uVar2);
  }
  return uVar4;
}

/* @k10d dispatch_state_machine_step @ 0x000cd772
 * name: model (proposed by the local model from the decompile, confidence 0.85)
 * purpose:
 *   Evaluates a multi-bit state flag and branches to one of four handler functions based on
 *   the current state.
 * summary:
 *   The function checks bit 7 of DAT_0003ce00 and, if clear, calls
 *   compute_and_dispatch_flag. Depending on the return value and other bits in
 *   DAT_0003ce00, DAT_0003c128, and DAT_0003f281, it either clears/sets state bits and
 *   calls check_flag_and_clear_bit or FUN_000cd7fe, or calls decrement_if_positive. It
 *   returns 0 in most paths, indicating a successful state transition or no action
 *   required.
 * @end */
int __attribute__((noinline, noipa)) sm_dispatch_state_machine_step(int param_1)

{
  int iVar1;
  undefined4 uVar2;
  
  if ((BITS8(0x3ce00).b7 == 0)) {
    iVar1 = sm_compute_and_dispatch_flag();
    if (iVar1 == 0) {
      param_1 = 0;
      if ((IO8(0x3ce00) & 0x20) != 0) {
        IO8(0x3ce00) = IO8(0x3ce00) & 0xdf;
        param_1 = sm_check_flag_and_clear_bit(0xffffffff);
      }
      if (param_1 == 0) {
        sm_process_final_state_step();
      }
    }
    else if (((IO8(0x3ce00) & 0x40) == 0) || ((IO8(0x3ce00) & 0x20) != 0)) {
      param_1 = 0;
      if (((BITS8(0x3c128).b7 != 0)) && ((BITS8(0x3f281).b0 != 0))) {
        if ((BITS8(0x3c12f).b7 == 0)) {
          uVar2 = 0;
          if ((((IO8(0x3ce07) & 0x10) != 0) && ((BITS8(0x3f281).b1 != 0))) &&
             ((BITS8(0x3ce01).b0 == 0))) {
            uVar2 = 1;
          }
          param_1 = sm_check_flag_and_clear_bit(uVar2);
        }
        else {
          IO8(0x3ce00) = IO8(0x3ce00) | 0x20;
          IO8(0x3ce07) = IO8(0x3ce07) | 0x10;
          sm_process_final_state_step();
        }
      }
    }
    else {
      iVar1 = sm_decrement_if_positive();
      if (-1 < iVar1) {
        param_1 = 0;
      }
    }
  }
  return param_1;
}

/* @k10d FUN_000cd7fe @ 0x000cd7fe
 * name: unnamed (no name assigned (model abstained or not yet seen))
 * @end */
void __attribute__((noinline, noipa)) sm_process_final_state_step(void)

{
  undefined4 uVar1;
  
  BITS8(0x3ce00).b6 = 1;
  if ((BITS8(0x3ce01).b0 != 0)) {
    BITS8(0x3ce01).b3 = 1;
  }
  sm_decrement_if_positive();
  uVar1 = 0;
  if (((IO8(0x3ce08) & 8) == 0) && ((IO8(0x3ce08) & 0x10) == 0)) {
    uVar1 = 1;
  }
  sm_update_ce06_status_flags(uVar1);
  return;
}
