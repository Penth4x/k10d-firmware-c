/* @k10d update_state_flags_and_status_byte @ 0x000ddf86
 * name: model (proposed by the local model from the decompile, confidence 0.70)
 * purpose:
 *   Updates a global flag word and a status byte based on input parameters and other global
 *   conditions.
 * summary:
 *   The function modifies the global flag word at DAT_0003c804 by setting or clearing bits
 *   0, 3, and 4 depending on the state of other globals like DAT_0003c8c8 and DAT_0003f5d4.
 *   It calculates a value for DAT_0003c800 (a status byte) using logic involving
 *   DAT_0003f55e, DAT_0003c394, and DAT_0003c07e, and calls several subroutines
 *   (clear_state_block, dispatch_state_machine_000de49c, etc.) to propagate these state
 *   changes.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void update_state_flags_and_status_byte(int param_1)

{
  byte bVar1;
  uint uVar2;
  
  if ((IO8(0x3c804) & 0x10) == 0) {
    IO16(0x3c884) = IO16(0x3f54c);
    IO8(0x3c804) = IO8(0x3c804) | 0x10;
  }
  else {
    IO16(0x3c884) = unsigned_divide(param_1 + 500,1000);
  }
  increment_capped_counter();
  toggle_bit6_based_on_counter();
  if ((IO8(0x3c804) & 8) == 0) {
    IO16(0x3c884) = 1;
    IO8(0x3c804) = IO8(0x3c804) | 8;
    IO8(0x3f5d4) = '\0';
    clear_state_block();
    clear_six_word_globals_000dbb52();
    clear_tenth_global_words();
    IO8(0x3c800) = 0;
    IO8(0x3c801) = 0;
    IO8(0x3c804) = IO8(0x3c804) & 0xfb;
    IO16(0x3c806) = 0;
  }
  if (IO8(0x3c8c8) == '\x01') {
    if (IO8(0x3f5d4) == '\0') {
      IO8(0x3c804) = IO8(0x3c804) | 1;
      IO8(0x3c80e) = 0;
      IO8(0x3f5d4) = '\x01';
      clear_state_block();
      clear_six_word_globals_000dbb52();
      clear_tenth_global_words();
      IO8(0x3c800) = 0;
      dispatch_state_machine_000de49c();
    }
    else {
      update_status_flags_and_counters_000de274(param_1);
    }
  }
  else {
    IO8(0x3f5d4) = '\0';
    toggle_bit0_from_bit1();
    if ((((IO8(0x3c030) & 1) == 0) || (IO8(0x3c8c8) == '\x02')) || ((IO8(0x3c330) & 0x40) != 0)) {
      uVar2 = (uint)IO16(0x3c806) + (uint)IO16(0x3c884);
      if (0xffff < uVar2) {
        uVar2 = 0xffff;
      }
      IO16(0x3c806) = (ushort)uVar2;
      if ((IO8(0x3f55e) & 0x10) == 0) {
        IO8(0x3c800) = 2;
      }
      else if (((IO8(0x3c394) & 1) == 0) && ((IO8(0x3c07e) & 0x40) == 0)) {
        IO8(0x3c800) = 0x22;
      }
      else {
        IO8(0x3c800) = 0x82;
      }
    }
    else {
      IO16(0x3c806) = 0;
      if ((IO8(0x3f55e) & 0x10) == 0) {
        IO8(0x3c800) = 1;
      }
      else if (((IO8(0x3c394) & 1) == 0) && ((IO8(0x3c07e) & 0x40) == 0)) {
        IO8(0x3c800) = 0x21;
      }
      else {
        IO8(0x3c800) = 0x81;
      }
    }
    if ((IO8(0x3c804) & 0x20) == 0) {
      IO8(0x3c800) = IO8(0x3c800) & 0xfd | 1;
    }
    dispatch_state_machine_000de49c();
    if (((((IO8(0x3ce01) & 1) == 0) && ((IO8(0x3ce01) & 4) == 0)) && ((IO8(0x3ce01) & 2) == 0)) &&
       (bVar1 = IO8(0x1), (bVar1 & 2) != 0)) {
      update_range_overflow_flags();
    }
    IO8(0x3f562) = IO8(0x3ce88);
  }
  return;
}
