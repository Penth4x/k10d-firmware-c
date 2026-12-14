/* @k10d poll_keypad_until_release @ 0x000e962e
 * name: model (proposed by the local model from the decompile, confidence 0.60)
 * purpose:
 *   Polls a key state byte in a loop until a release code (0xfe) or a specific high-range
 *   code is detected.
 * summary:
 *   The function initializes several status flags and enters a polling loop that repeatedly
 *   calls clear_and_set_status_flags_000e9c42 and poll_status_bit_sequence to update a key
 *   state variable (DAT_0003c219). It handles specific key codes: 0xff triggers
 *   clear_two_flag_bits_and_call_helpers, 0xfe triggers call_subroutine_with_ten and
 *   returns, and codes in the range 0xf6-0xfd may trigger
 *   dispatch_state_transition_000e996a. Other codes trigger dispatch_by_state_range. The
 *   loop exits on release or a specific condition, returning 1 if the loop was entered.
 * @end */
#include "frv_intrinsics.h"
#include "globals.h"
#include "funcs.h"
#include "bits8.h"

uint32_t poll_keypad_until_release(void)

{
  byte bVar1;
  int iVar2;
  undefined4 uVar3;
  undefined4 uStack_18;
  
  uVar3 = 0;
  uStack_18 = companion_read_ps();
  __DI();
  bVar1 = IO8(0x400);
  IO8(0x400) = bVar1 & 0xfe;
  bVar1 = IO8(0xa);
  IO8(0xa) = bVar1 | 1;
  bVar1 = IO8(0x40a);
  IO8(0x40a) = bVar1 | 1;
  IO8(0x63) = 0xb2;
  IO8(0x62) = 0x10;
  call_d5678_with_0x14();
  iVar2 = poll_status_bit_and_loop();
  if (iVar2 == 0) {
    bVar1 = IO8(0x0);
    IO8(0x0) = bVar1 | 0x80;
    call_d5678_with_0x14();
    bVar1 = IO8(0x0);
    if ((bVar1 & 1) == 0) {
      clear_and_set_status_flags_000e9c42();
      call_subroutine_with_arg_9();
      set_flag_and_call_helper_000e9e08();
      set_global_to_eight_and_call_helper();
      uVar3 = 1;
      while( true ) {
        clear_and_set_status_flags_000e9c42();
        IO8(0x3c214) = IO8(0x3c214) | 1;
        poll_status_bit_sequence();
        IO8(0x3c219) = IO8(0x3c21f);
        if (IO8(0x3c21f) == 0xff) {
          clear_two_flag_bits_and_call_helpers();
          dispatch_on_flag_bits_000e7846();
          bVar1 = IO8(0x481);
          IO8(0x481) = bVar1 & 0xef;
        }
        if (IO8(0x3c219) == 0xfe) {
          call_subroutine_with_ten();
          clear_and_set_status_flags_000e9c42();
          IO8(0x3c214) = IO8(0x3c214) & 0xfe;
          goto LAB_000e9702;
        }
        if (((0xf6 < IO8(0x3c219)) && (IO8(0x3c219) < 0xfe)) && (iVar2 = dispatch_state_transition_000e996a(), iVar2 == 1)
           ) break;
        if ((IO8(0x3c219) == 0) || ((IO8(0x3c219) != 0 && (IO8(0x3c219) < 0xf4)))) {
          dispatch_by_state_range();
        }
      }
      clear_and_set_status_flags_000e9c42();
    }
    else {
      clear_and_set_status_flags_000e9c42();
    }
  }
LAB_000e9702:
  companion_write_ps(uStack_18);
  return uVar3;
}
