/* @k10d process_mode_transition_request @ 0x000e65e4
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Checks state flags and executes a sequence of cleanup and initialization routines if a
 *   transition condition is met.
 * summary:
 *   The function evaluates bits in DAT_0003c331 and DAT_0003c075 to determine if a state
 *   change is required. If the condition is met, it clears a flag in DAT_0003c331 and calls
 *   call_subroutine_with_arg_9 if DAT_0003c00f bit 6 is clear. It then performs a series of
 *   operations including calling set_flag_and_call_helper_000db7a8, call_d5642_with_100,
 *   clear_bit1_of_dat_0003ce01, set_flag_and_call_helper_000d014c, and
 *   call_subroutine_with_0x40, while setting and clearing various bits in DAT_0003c214,
 *   DAT_0003c066, DAT_0003c07e, and DAT_00000002. It also calls initialize_state_block with
 *   an argument of 1000, run_timed_polling_loop, run_five_iteration_state_loop,
 *   FUN_000d5642 with 0x14, wait_for_status_flag, clear_three_flag_bits, and FUN_000ddea0.
 *   Returns 1 if the transition logic was executed, 0 otherwise.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t process_mode_transition_request(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  
  uVar3 = 0;
  if (((IO8(0x3c331) & 0x40) != 0) || ((IO8(0x3c075) & 0xf) == 4)) {
    IO8(0x3c331) = IO8(0x3c331) & 0xbf;
    if ((IO8(0x3c00f) & 0x40) == 0) {
      call_subroutine_with_arg_9();
    }
    if (((IO8(0x3c02f) & 8) != 0) || ((IO8(0x3c003) & 0x10) == 0)) {
      if (((IO8(0x3c036) & 1) == 0) && (iVar2 = set_flag_and_call_helper_000db7a8(), iVar2 != 0)) {
        call_d5642_with_100();
      }
      if ((IO8(0x3ce01) & 1) != 0) {
        clear_bit1_of_dat_0003ce01();
      }
      set_flag_and_call_helper_000d014c();
      call_subroutine_with_0x40();
      IO8(0x3c214) = IO8(0x3c214) | 1;
      IO8(0x3c066) = IO8(0x3c066) | 0x40;
      IO8(0x3c07e) = IO8(0x3c07e) & 0xfd;
      initialize_state_block(1000);
      run_timed_polling_loop();
      bVar1 = IO8(0x2);
      IO8(0x2) = bVar1 & 0xfe;
      run_five_iteration_state_loop();
      bVar1 = IO8(0x2);
      IO8(0x2) = bVar1 & 0xfd;
      FUN_000d5642(0x14);
      wait_for_status_flag();
      clear_three_flag_bits();
      IO8(0x3c214) = IO8(0x3c214) & 0xfe;
      IO8(0x3c2ca) = 0;
      FUN_000ddea0();
      uVar3 = 1;
    }
  }
  return uVar3;
}
