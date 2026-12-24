/* @k10d process_status_flags_and_dispatch @ 0x000cf10a
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks multiple global status flags and conditionally calls a series of handler
 *   functions based on their state.
 * summary:
 *   The function evaluates bits in DAT_0003ce09, DAT_0003c18d, and other globals to
 *   determine which subsystems need updating. It calls check_condition_flag and
 *   poll_event_and_dispatch_000cbe84 first, then branches into several other functions
 *   (clear_high_bits_in_buffer, update_status_flags_and_counters_000cdcf4, etc.) depending
 *   on specific flag combinations. It also manages the state of DAT_0003cfc7 based on
 *   conditions involving DAT_0003f485 and DAT_0003cb80.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

uint32_t process_status_flags_and_dispatch(void)

{
  undefined4 uVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if ((BITS8(0x3ce09).b7 == 0)) {
    uVar1 = sm_check_condition_flag();
    iVar2 = sm_poll_event_and_dispatch(0xc,uVar1);
    if (iVar2 == 0) {
      clear_high_bits_in_buffer();
      if ((IO8(0x3ce09) & 0x40) == 0) {
        update_status_flags_and_counters_000cdcf4();
        compute_clamped_parameter_value();
        copy_two_record_blocks();
        clamp_dat_0003ce30_non_negative();
      }
      if ((BITS8(0x3c18d).b6 != 0)) {
        af_safox_set_3c180_b3(0);
      }
      af_safox_set_3ce06_b1();
      poll_status_and_clear_flags(0x12);
    }
  }
  if ((IO8(0x3ce09) & 0x20) == 0) {
    sm_clear_flag_and_call_helpers_1();
  }
  if (((IO8(0x3f485) != 0) && ((BITS8(0x3ce01).b0 == 0))) && ((BITS8(0x3ce02).b7 == 0))) {
    if (((IO8(0x3cb80) & 1) == 0) || ((BITS8(0x3ce01).b6 != 0))) {
      IO8(0x3cfc7) = 0;
    }
    else {
      if (IO8(0x3cfc7) == 0) {
        if (((BITS8(0x3cb9b).b7 != 0)) && (IO16(0x3cc30) < 0x100)) {
          IO8(0x3cfc7) = IO8(0x3f485);
          uVar3 = sm_dispatch_state_change_request(1);
        }
      }
      else if ((((signed char)IO8(0x3cfc7) < '\0') && ((BITS8(0x3cbef).b6 != 0))) ||
              ((IO8(0x3cb80) & 8) == 0)) {
        IO8(0x3cfc7) = 0;
      }
      else {
        IO8(0x3cfc7) = IO8(0x3cfc7) | 0x80;
      }
    }
  }
  return uVar3;
}
