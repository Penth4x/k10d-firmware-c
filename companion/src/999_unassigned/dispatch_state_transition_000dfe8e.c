/* @k10d dispatch_state_transition_000dfe8e @ 0x000dfe8e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Updates a state variable and branches to different handler sequences based on flag bits
 *   in DAT_0003c022 and DAT_0003c126.
 * summary:
 *   The function saves the current value of DAT_00000420, sets it to 6, and then executes
 *   one of two main branches depending on bit 0 of DAT_0003c022. Each branch clears
 *   specific bits in DAT_0003c023 and calls various subroutines (e.g.,
 *   update_status_flags_000e0010, read_bytes_if_enabled, dispatch_key_event) based on the
 *   state of DAT_0003c126 and other flags. It restores DAT_00000420 from the saved value
 *   before returning.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void dispatch_state_transition_000dfe8e(void)

{
  byte bVar1;
  int iVar2;
  
  IO8(0x3c042) = IO8(0x420);
  IO8(0x420) = 6;
  if ((BITS8(0x3c022).b0 == 0)) {
    BITS8(0x3c023).b4 = 0;
    iVar2 = update_status_flags_000e0010();
    if (((iVar2 != 0) || (IO16(0x3c126) == 4)) ||
       ((IO16(0x3c126) == 2 || ((IO16(0x3c126) == 0 || ((IO8(0x3c123) & 7) != 0)))))) {
      if (((BITS8(0x3f505).b6 != 0)) && (bVar1 = IO8(0x484), (bVar1 & 3) != 2)) {
        if ((BITS8(0x3c021).b7 != 0)) {
          bVar1 = IO8(0xd);
          IO8(0xd) = bVar1 | 1;
        }
        busy_wait_on_mode_flag(0x14);
        infinite_loop_000e79ec();
        IO8(0x3c023) = IO8(0x3c023) | 0x10;
      }
      update_state_machine_flags();
    }
    if ((IO16(0x3c126) & 0x80) == 0) {
      if (((IO16(0x3c126) & 0x20) == 0) || ((BITS8(0x3c128).b7 == 0))) {
        if (((IO16(0x3c126) & 0x2000) != 0) && ((BITS8(0x3c143).b6 != 0))) {
          clear_flag_and_set_bit_on_condition();
          FUN_000e06f6();
        }
      }
      else {
        read_bytes_if_enabled(0x61,(volatile void *)&DAT_0003c12c,1);
        check_and_set_state_flag_000e01b0();
        check_two_flag_conditions_000e06a0();
      }
    }
    else {
      dispatch_key_event(0x71,(uint32_t)&DAT_0003c12d);
      check_two_state_flags_and_act();
      FUN_000e074e();
      update_status_flag_bits_000e0776();
    }
    if (((IO8(0x3c023) & 0x20) != 0) || ((BITS8(0x3c07e).b5 == 0))) {
      clear_flags_when_condition_met();
    }
    if ((IO8(0x3c023) & 0x10) != 0) {
      if (((BITS8(0x3c021).b7 != 0)) && ((BITS8(0x3f50e).b1 != 0))) {
        bVar1 = IO8(0xd);
        IO8(0xd) = bVar1 & 0xfe;
      }
      IO8(0x484) = 0x78;
    }
  }
  else {
    IO8(0x3c023) = IO8(0x3c023) & 0xcf;
    if ((((BITS8(0x3ce01).b0 == 0)) || ((BITS8(0x3ce05).b0 != 0))) && ((BITS8(0x3ce06).b0 == 0))) {
      dispatch_status_branch();
    }
    if ((IO16(0x3c126) & 0x80) == 0) {
      if (((IO16(0x3c126) & 0x2000) == 0) || ((BITS8(0x3c143).b6 == 0))) {
        if ((IO16(0x3c126) & 0x20) != 0) {
          read_bytes_if_enabled(0x60,(volatile void *)&DAT_0003c12c,1);
          check_and_set_state_flag_000e01b0();
          check_two_flag_conditions_000e06a0();
        }
      }
      else {
        clear_flag_and_set_bit_on_condition();
        FUN_000e06f6();
      }
    }
    else {
      dispatch_key_event(0x70,(uint32_t)&DAT_0003c12d);
      update_status_byte_and_send_000e1b62();
      check_two_state_flags_and_act();
      FUN_000e074e();
      update_status_flag_bits_000e0776();
    }
  }
  IO8(0x420) = IO8(0x3c042);
  return;
}
